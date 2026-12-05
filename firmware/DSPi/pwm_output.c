#include "pwm_output.h"
#include "audio_input.h"
#include "config.h"
#include "dspi_log.h"
#include "hardware/clocks.h"
#include "hardware/dma.h"
#include "hardware/gpio.h"
#include "hardware/irq.h"
#include "hardware/pwm.h"
#include "hardware/structs/systick.h"
#include "hardware/sync.h"
#include "hardware/timer.h"
#include "pico/audio_spdif.h"
#include "pico/multicore.h"
#include "pico/time.h"
#include "pwm_output/pwm_dyn_load.h"
#include "usb_audio.h"
#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const int pwm_using_int = 0;
static const int pwm_test_int = 0;

static const uint32_t default_pwm_buf_size = 0x4000;

public_pwm_output_instance_t pwm_output_instance_storage[NUM_SPDIF_INSTANCES] = {{.inst_num = 0}, {.inst_num = 1}, {.inst_num = 2}, {.inst_num = 3}};
public_pwm_output_instance_t *public_pwm_output_instance_ptrs[NUM_SPDIF_INSTANCES] = {&pwm_output_instance_storage[0], &pwm_output_instance_storage[1], &pwm_output_instance_storage[2], &pwm_output_instance_storage[3]};

typedef struct pwm_buffer pwm_buffer_t;
typedef struct pwm_params pwm_params_t;

typedef struct pwm_buffer {
    uint64_t dma_read_addr_time; // time dma_read_addr was captured
    uint32_t *buf;
    uint32_t size; // in os samples  (uint32_t)  2 * 16bits
    uint32_t ring_bits;
    uint32_t used;        // in os samples
    uint32_t write_index; // in os samples
    uint32_t write_index_mask;
    uint32_t dma_read_addr; // sample being output at dma_read_addr_time
    uint32_t dma_channel;
} pwm_buffer_t;

typedef struct pwm_params {
    uint32_t wrap;
    uint32_t center;
    uint32_t min;
    uint32_t max;
    uint32_t range;
    uint32_t slice_num;
    uint32_t os_ratio;
} pwm_params_t;

typedef struct pwm_output_instance {
    uint8_t instance_num;
    uint8_t dma_channel;
    uint8_t dma_reload_channel;
    uint8_t audio_pin_base; // Left Channel, Right + 1
    bool enabled;
    bool dma_running;

    struct pwm_params *pwm_params;
    struct pwm_buffer *pwm_buffer;

    union {
        struct {
            float_loop_filter_state_t *float_loop_filter_state;
            f_sigma_delta_func_t f_sigma_delta_func;
        };
        struct {
            int_loop_filter_state_t *int_loop_filter_state;
            i_sigma_delta_func_t i_sigma_delta_func;
        };
    };

    const struct pwm_dyn_load_func *sd_func; // not the actual function but some metadata
    uint8_t sd_func_type;                    // sub / mono / rank (quality)

    void *input_ring_buf;
    uint32_t input_ring_size;
    uint32_t input_ring_in;
    uint32_t input_ring_out;

    float pre_emphasis_freq;
    int32_t freq;
    uint64_t reset_time;
    uint64_t dma_start_time;
    uint64_t rx_count;
} pwm_output_instance_t;

typedef struct pwm_output_data {
    pwm_output_instance_t inst;
    pwm_params_t pwm_params;
    pwm_buffer_t pwm_buffer;
    union {
        float_loop_filter_state_t float_loop_filter_state;
        int_loop_filter_state_t int_loop_filter_state;
    };
} pwm_output_data_t;

static pwm_output_data_t *pwm_data[PICO_AUDIO_PWM_MAX_INSTANCES] = {};

static pwm_buffer_t pwm_buffers[PICO_AUDIO_PWM_MAX_INSTANCES];

static void pwm_setup_pwm(pwm_output_instance_t *inst);
static void pwm_unsetup_pwm(pwm_output_instance_t *inst);

static void pwm_setup_dma(pwm_output_instance_t *inst);
static void pwm_unsetup_dma(pwm_output_instance_t *inst);

static void pwm_change_dma(pwm_output_instance_t *inst);

static void pwm_set_pins(pwm_output_instance_t *inst);
static void pwm_unset_pins(pwm_output_instance_t *inst);

static void pre_emphasis_filter_init(pwm_output_instance_t *inst);

static inline void pwm_dma_run(pwm_output_instance_t *inst);
static void pwm_dma_stop(pwm_output_instance_t *inst);
static void pwm_dma_stop_and_reset(pwm_output_instance_t *inst);

static void pwm_update_frequency(pwm_output_instance_t *inst);
static int pwm_output_load_sd_func(pwm_output_instance_t *inst, uint8_t type);

static void pwm_output_do_sigma_delta(pwm_output_instance_t *inst);
static inline void update_pwm_buffer_state(pwm_output_instance_t *inst, int32_t in_interrupt);

int pwm_is_setup = 0;
static bool pwm_dma_all_running = false;

static const uint64_t correction_44_num = 512000LL;
static const uint64_t correction_44_den = 512001LL;

uint32_t __not_in_flash_func(pwm_output_get_consumed_samples)(public_pwm_output_instance_t *p_inst) {
    if (!p_inst)
        return 0;
    pwm_output_instance_t *inst = &pwm_data[p_inst->inst_num]->inst;
    static uint64_t now = 0;
    static uint64_t elapsed = 0;
    static uint64_t consumed = 0;
    now = time_us_64();
    elapsed = now - inst->dma_start_time;
    consumed = elapsed * (inst->freq / 100LL);
    consumed /= 10000LL;
    if (inst->freq == 44100) {
        consumed = elapsed * correction_44_num / correction_44_den * 441LL / 10000LL;
    }
    return consumed & 0xffffffff;
}

uint32_t __not_in_flash_func(pwm_output_get_queued_samples)(public_pwm_output_instance_t *p_inst, bool in_isr) {
    if (!p_inst)
        return 0;
    pwm_output_instance_t *inst = &pwm_data[p_inst->inst_num]->inst;
    uint32_t input_ring_used = (inst->input_ring_in - inst->input_ring_out) & (inst->input_ring_size - 1);
    update_pwm_buffer_state(inst, in_isr);
    pwm_buffer_t *b = inst->pwm_buffer;
    uint32_t pwm_used = b->used / inst->sd_func->os;
    uint32_t queued = pwm_used + input_ring_used;
    // dspi_log("Q%d:%u=%u+%u\n", get_core_num(), queued, input_ring_used, pwm_used);
    return queued;
}

uint32_t __not_in_flash_func(pwm_output_get_max_take_samples)(public_pwm_output_instance_t *p_inst) {
    if (!p_inst)
        return 0;
    pwm_output_instance_t *inst = &pwm_data[p_inst->inst_num]->inst;
    uint32_t input_ring_used = (inst->input_ring_in - inst->input_ring_out) & (inst->input_ring_size - 1);
    int32_t free = inst->input_ring_size - input_ring_used;
    free -= 1;
    // dspi_log("F %d\n", free);
    return free > 0 ? free : 0;
}

uint32_t __not_in_flash_func(pwm_output_get_rx_samples)(public_pwm_output_instance_t *p_inst) {
    if (!p_inst)
        return 0;
    pwm_output_instance_t *inst = &pwm_data[p_inst->inst_num]->inst;
    return inst->rx_count & 0xffffffff;
}

uint32_t __not_in_flash_func(pwm_output_get_running)(public_pwm_output_instance_t *p_inst) {
    if (!p_inst)
        return 0;
    pwm_output_instance_t *inst = &pwm_data[p_inst->inst_num]->inst;
    return inst->dma_running;
}

void pwm_outputs_reset_and_mute() {
    // dspi_log_now("RM\n");
    for (int i = 0; i < PICO_AUDIO_PWM_MAX_INSTANCES; i++) {
        pwm_output_data_t *d = pwm_data[i];
        uint64_t now = time_us_64();
        if (d) {
            pwm_output_instance_t *inst = &d->inst;
            if (!inst->enabled)
                continue;
            if (inst->freq != audio_state.freq) {
                inst->freq = audio_state.freq;
                pwm_update_frequency(inst);
            }
            inst->input_ring_in = 0;
            inst->input_ring_out = 0;
            pwm_dma_stop_and_reset(inst);
            inst->reset_time = now;
            inst->rx_count = 0;
        }
    }
}

void pwm_usb_mute() {
    extern volatile uint8_t active_input_source;
    if (active_input_source == INPUT_SOURCE_USB) {
        pwm_outputs_reset_and_mute();
    }
}

void __not_in_flash_func(pwm_dma_run_all()) {
    if (pwm_dma_all_running) {
        return;
    }
    // dspi_log("R_A\n");
    uint32_t channel_mask = 0;
    bool started_channels[PICO_AUDIO_PWM_MAX_INSTANCES] = {};
    for (int i = 0; i < PICO_AUDIO_PWM_MAX_INSTANCES; i++) {
        pwm_output_data_t *d = pwm_data[i];
        if (d) {
            pwm_output_instance_t *inst = &d->inst;
            if (!inst->enabled)
                continue;
            if (inst->dma_running)
                continue;
            update_pwm_buffer_state(inst, 0);
            pwm_buffer_t *b = inst->pwm_buffer;
            int32_t out_fill = b->used / inst->sd_func->os;
            if (out_fill < 100) {
                return;
            }
            channel_mask |= 1 << inst->dma_channel;
            if (pwm_using_int) {
                channel_mask |= 1 << inst->dma_reload_channel;
            }
            started_channels[i] = true;
        }
    }
    uint64_t now = time_us_64();
    dma_start_channel_mask(channel_mask);
    for (int i = 0; i < PICO_AUDIO_PWM_MAX_INSTANCES; i++) {
        if (started_channels[i]) {
            pwm_output_data_t *d = pwm_data[i];
            pwm_output_instance_t *inst = &d->inst;
            inst->dma_running = 1;
            inst->dma_start_time = time_us_64();
            // dspi_log("DMA R %d\n", i);
        }
    }
}

void __not_in_flash_func(pwm_outputs_do_work()) {
    // dspi_log_now("PODW %u\n", get_core_num());
    for (int i = 0; i < PICO_AUDIO_PWM_MAX_INSTANCES; i++) {
        pwm_output_data_t *d = pwm_data[i];
        if (d) {
            pwm_output_instance_t *inst = &d->inst;
            if (!inst->enabled)
                continue;
            pwm_output_do_sigma_delta(inst);
        }
    }
    pwm_dma_run_all();
}

static inline void pwm_memcpy(void *dst, void *src, uint32_t size) {
    if (!pwm_test_int) {
        memcpy(dst, src, size);
    } else {
        for (int i = 0; i < size / 4; i++) {
            ((int32_t *)dst)[i] = __vcvta_s32_f32((float)(1 << 28) * ((float *)src)[i]);
        }
    }
}

// In RAM, Dyn function candidate
void __not_in_flash_func(pwm_output_take_input)(public_pwm_output_instance_t *p_inst, void *left, void *right, uint32_t count) {
    if (!p_inst)
        return;
    pwm_output_instance_t *inst = &pwm_data[p_inst->inst_num]->inst;

    uint32_t used = (inst->input_ring_in - inst->input_ring_out) & (inst->input_ring_size - 1);
    uint32_t free = inst->input_ring_size - used;
    free -= 1;
    count = count < free ? count : free;

    // dspi_log("IN %d: c %u f %u\n", p_inst->inst_num, count, free);

    float *left_ring = (float *)inst->input_ring_buf;
    float *right_ring = &left_ring[inst->input_ring_size];

    uint32_t first_write_count = count;
    uint32_t second_write_count = 0;
    uint32_t max_first_write_count = inst->input_ring_size - inst->input_ring_in;

    if (first_write_count > max_first_write_count) {
        first_write_count = max_first_write_count;
        second_write_count = count - first_write_count;
    }
    // memcpy(&left_ring[inst->input_ring_in], left, first_write_count * sizeof(float));
    pwm_memcpy(&left_ring[inst->input_ring_in], left, first_write_count * sizeof(float));
    if (!inst->sd_func->is_mono) {
        // memcpy(&right_ring[inst->input_ring_in], right, first_write_count * sizeof(float));
        pwm_memcpy(&right_ring[inst->input_ring_in], right, first_write_count * sizeof(float));
    }
    inst->input_ring_in += first_write_count;
    inst->input_ring_in &= inst->input_ring_size - 1;

    if (second_write_count) {
        left += first_write_count * sizeof(float);
        right += first_write_count * sizeof(float);
        // memcpy(&left_ring[0], left, second_write_count * sizeof(float));
        pwm_memcpy(&left_ring[0], left, second_write_count * sizeof(float));
        if (!inst->sd_func->is_mono) {
            // memcpy(&right_ring[0], right, second_write_count * sizeof(float));
            pwm_memcpy(&right_ring[0], right, second_write_count * sizeof(float));
        }
        inst->input_ring_in += second_write_count;
    }
    inst->rx_count += count;
}
// DECLARE_FUNCSIZE(pwm_output_take_input);

void __not_in_flash_func(pwm_output_insert_silence)(public_pwm_output_instance_t *p_inst, uint32_t count) {
    if (!p_inst)
        return;
    pwm_output_instance_t *inst = &pwm_data[p_inst->inst_num]->inst;
    // dspi_log("is: %d\n", count);
    uint32_t used = (inst->input_ring_in - inst->input_ring_out) & (inst->input_ring_size - 1);
    uint32_t free = inst->input_ring_size - used;
    free -= 1;
    count = count < free ? count : free;
    float *left_ring = (float *)inst->input_ring_buf;
    float *right_ring = &left_ring[inst->input_ring_size];
    uint32_t first_write_count = count;
    uint32_t second_write_count = 0;
    uint32_t max_first_write_count = inst->input_ring_size - inst->input_ring_in;
    if (first_write_count > max_first_write_count) {
        first_write_count = max_first_write_count;
        second_write_count = count - first_write_count;
    }
    memset(&left_ring[inst->input_ring_in], 0, first_write_count * sizeof(float));
    if (!inst->sd_func->is_mono) {
        memset(&right_ring[inst->input_ring_in], 0, first_write_count * sizeof(float));
    }
    inst->input_ring_in += first_write_count;
    inst->input_ring_in &= inst->input_ring_size - 1;
    if (second_write_count) {
        memset(&left_ring[0], 0, second_write_count * sizeof(float));
        if (!inst->sd_func->is_mono) {
            memset(&right_ring[0], 0, second_write_count * sizeof(float));
        }
        inst->input_ring_in += second_write_count;
    }
    if (audio_state.mute && inst->dma_running) {
        pwm_dma_stop_and_reset(inst);
    }
}
// DECLARE_FUNCSIZE(pwm_output_insert_silence);

static inline void update_pwm_buffer_state(pwm_output_instance_t *inst, int32_t in_interrupt) {
    pwm_buffer_t *b = inst->pwm_buffer;
    if (!pwm_using_int) {
        float_loop_filter_state_t *s = inst->float_loop_filter_state;
        b->write_index = s->buf_index;
    } else {
        int_loop_filter_state_t *s = inst->int_loop_filter_state;
        b->write_index = s->buf_index;
    }
    uint32_t status;
    if (!in_interrupt)
        status = save_and_disable_interrupts();
    b->dma_read_addr = (uint32_t)dma_hw->ch[b->dma_channel].read_addr;
    b->dma_read_addr_time = time_us_64();
    if (!in_interrupt)
        restore_interrupts(status);
    b->used = (b->write_index - (b->dma_read_addr >> 2)) & b->write_index_mask;
    // if(get_core_num()) {
    //	dspi_log("PWM %d r %u  w %u u %u\n", get_core_num(), (b->dma_read_addr >> 2) & b->write_index_mask,   b->write_index, b->used);
    // }
}

// void __not_in_flash_func(pwm_output_do_sigma_delta)(pwm_output_instance_t *inst) {
void pwm_output_do_sigma_delta(pwm_output_instance_t *inst) {
    uint32_t in_avaliable = (inst->input_ring_in - inst->input_ring_out) & (inst->input_ring_size - 1);
    if (!in_avaliable) {
        // dspi_log("sd ia 0\n");
        return;
    }
    if (inst->f_sigma_delta_func == 0)
        return;
    f_sigma_delta_func_t func = inst->f_sigma_delta_func;
    if (!func) {
        return;
    }
    pwm_buffer_t *b = inst->pwm_buffer;
    update_pwm_buffer_state(inst, 0);
    int32_t out_free = b->size - b->used;
    out_free /= inst->sd_func->os;
    out_free -= 1;
    // dspi_log_now("sd ia %d of %d %llu\n", in_avaliable, out_free, time_us_64());
    int32_t count = in_avaliable > out_free ? out_free : in_avaliable;
    uint32_t first_sd_count = count;
    uint32_t second_sd_count = 0;
    uint32_t max_first_sd_count = inst->input_ring_size - inst->input_ring_out;
    if (first_sd_count > max_first_sd_count) {
        first_sd_count = max_first_sd_count;
        second_sd_count = count - first_sd_count;
    }

    float *left_ring = (float *)inst->input_ring_buf;
    float *right_ring = &left_ring[inst->input_ring_size];

    if (!pwm_using_int) {
        inst->f_sigma_delta_func(inst->float_loop_filter_state, &left_ring[inst->input_ring_out], &right_ring[inst->input_ring_out], first_sd_count);
    } else {
        inst->i_sigma_delta_func(inst->int_loop_filter_state, &((int32_t *)left_ring)[inst->input_ring_out], &((int32_t *)right_ring)[inst->input_ring_out], first_sd_count);
    }
    inst->input_ring_out += first_sd_count;
    inst->input_ring_out &= inst->input_ring_size - 1;
    if (second_sd_count) {
        if (!pwm_using_int) {
            inst->f_sigma_delta_func(inst->float_loop_filter_state, &left_ring[inst->input_ring_out], &right_ring[inst->input_ring_out], second_sd_count);
        } else {
            inst->i_sigma_delta_func(inst->int_loop_filter_state, &((int32_t *)left_ring)[inst->input_ring_out], &((int32_t *)right_ring)[inst->input_ring_out], second_sd_count);
        }
        inst->input_ring_out += second_sd_count;
        inst->input_ring_out &= inst->input_ring_size - 1;
    }
}
// DECLARE_FUNCSIZE(pwm_output_do_sigma_delta);

static void pre_emphasis_filter_init(pwm_output_instance_t *inst) {
    float freq = inst->pre_emphasis_freq;
    uint32_t sample_rate = inst->freq;
    float_loop_filter_state_t *flfs = inst->float_loop_filter_state;
    int_loop_filter_state_t *ilfs = inst->int_loop_filter_state;
    // High Pass Filter with Low Frequency Shelf
    // https://freeverb3-vst.sourceforge.io/doc/AN11.pdf
    double fn = freq / 2.0;
    double b0 = 1.0; // is negative, positive here inversion is in filter
    double a0 = 1.0;
    double a1 = -0.12;
    double b1 = exp((-M_PI * (double)freq) / fn);
    double norm = (1 - a1) / fabs(b0 + b1);

    // dspi_log_now("b0 %f b1 %f a1 %f norm %f\n", b0, b1, a1, norm);

    b0 *= norm;
    b1 *= norm;
    if (!pwm_using_int) {
        flfs->pre_emp_b0 = b0;
        flfs->pre_emp_b1 = b1;

        flfs->pre_emp_in_z1_l = 0.0;
        flfs->pre_emp_in_z1_r = 0.0;
        flfs->pre_emp_out_z1_l = 0.0;
        flfs->pre_emp_out_z1_r = 0.0;
    } else {
        ilfs->pre_emp_b0 = b0 * 0x1000;
        ilfs->pre_emp_b1 = b1 * 0x1000;

        ilfs->pre_emp_in_z1_l = 0;
        ilfs->pre_emp_in_z1_r = 0;
        ilfs->pre_emp_out_z1_l = 0;
        ilfs->pre_emp_out_z1_r = 0;
    }
}

// capacitance c in nF, resistors in kOhm
static void pre_emphasis_filter_init_rc(pwm_output_instance_t *inst, float r_series, float r_load, float c) {
    float r = 1 / (1 / r_series + 1 / r_load);
    float freq = 1000000.0f / (2.0f * M_PI * r * c);
    inst->pre_emphasis_freq = freq;
    pre_emphasis_filter_init(inst);
}

static void pwm_update_frequency(pwm_output_instance_t *inst) {
    pwm_output_load_sd_func(inst, inst->sd_func_type);
    pwm_setup_pwm(inst);
    pre_emphasis_filter_init(inst);
}

static int pwm_output_load_sd_func(pwm_output_instance_t *inst, uint8_t type) {
    if (!pwm_using_int && inst->f_sigma_delta_func) {
        give_sigma_delta_func_ptr(inst->f_sigma_delta_func);
    }
    if (pwm_using_int && inst->i_sigma_delta_func) {
        give_sigma_delta_func_ptr(inst->i_sigma_delta_func);
    }
    int8_t sd_func_id;
    const struct pwm_dyn_load_func *func;
    uint8_t rank;
    if (type & (PWM_TYPE_SUB | PWM_TYPE_MONO)) {
        rank = 1;
    } else {
        rank = type & ~(PWM_TYPE_SUB | PWM_TYPE_MONO);
    }
    if (rank == 2 && inst->freq == 44100)
        rank = 3;
    if (!pwm_using_int) {
        sd_func_id = f_get_func_id_by_prop(inst->freq, rank, type & PWM_TYPE_SUB ? 1 : 0, type & PWM_TYPE_MONO ? 1 : 0);
        if (sd_func_id < 0) {
            dspi_log_now("f_get_func_id_by_prop failed\n");
            while (1) {
                tight_loop_contents();
            }
        }
        inst->f_sigma_delta_func = (f_sigma_delta_func_t)get_sigma_delta_func_ptr_by_id(sd_func_id, 0, &func);
        if (!inst->f_sigma_delta_func) {
            dspi_log_now("get_sigma_delta_func_ptr_by_id failed\n");
            while (1) {
                tight_loop_contents();
            }
        }
    } else {
        sd_func_id = i_get_func_id_by_prop(inst->freq, rank, type & PWM_TYPE_SUB ? 1 : 0, type & PWM_TYPE_MONO ? 1 : 0);
        if (sd_func_id < 0) {
            dspi_log_now("i_get_func_id_by_prop failed\n");
            while (1) {
                tight_loop_contents();
            }
        }
        inst->i_sigma_delta_func = (i_sigma_delta_func_t)get_sigma_delta_func_ptr_by_id(sd_func_id, 1, &func);
        if (!inst->i_sigma_delta_func) {
            dspi_log_now("get_sigma_delta_func_ptr_by_id failed\n");
            while (1) {
                tight_loop_contents();
            }
        }
    }
    inst->sd_func = func;
    inst->sd_func_type = type;
    dspi_log_now("load_sd_func: %p id %d name %s\n", inst->f_sigma_delta_func, sd_func_id, func->name);
}

int pwm_output_setup(public_pwm_output_instance_t *p_inst, uint32_t output_rate_hz, const pwm_output_config_t *config) {
    // dspi_log_now("POS: %d %d %d\n", config->instance_num, config->audio_pin_base, config->dma_channel);
    if (!pwm_data[p_inst->inst_num]) {
        pwm_data[p_inst->inst_num] = calloc(sizeof(pwm_output_data_t), 1);
        if (!pwm_data[p_inst->inst_num]) {
            dspi_log_now("pwm_output_setup calloc failed\n");
            while (1) {
                tight_loop_contents();
            }
        }
    }
    pwm_output_instance_t *inst = &pwm_data[p_inst->inst_num]->inst;
    inst->pwm_params = &pwm_data[p_inst->inst_num]->pwm_params;
    inst->pwm_buffer = &pwm_data[p_inst->inst_num]->pwm_buffer;
    inst->float_loop_filter_state = &pwm_data[p_inst->inst_num]->float_loop_filter_state;
    inst->int_loop_filter_state = &pwm_data[p_inst->inst_num]->int_loop_filter_state;

    inst->instance_num = config->instance_num;
    inst->audio_pin_base = config->audio_pin_base;
    p_inst->audio_pin_base = config->audio_pin_base;
    inst->dma_channel = config->dma_channel;
    inst->dma_reload_channel = config->dma_reload_channel;
    inst->freq = output_rate_hz;

    pwm_buffer_t *b = inst->pwm_buffer;
    b->buf = config->ring_base;
    b->size = PICO_AUDIO_SPDIF_RING_BYTES / 4;

    // pwm out buf 5mS for 16x
    // + 12mS Input 96×8×12 = 9216 // use 8192, 16384 for test
    uint32_t input_ring_size = 8192;
    if (pwm_using_int) {
        input_ring_size = 4096;
    }
    inst->input_ring_buf = aligned_alloc(4, input_ring_size);
    if (!inst->input_ring_buf) {
        dspi_log_now("pwm_output_setup malloc failed\n");
        while (1) {
            tight_loop_contents();
        }
    }
    inst->input_ring_size = input_ring_size / 8;
    inst->input_ring_in = 0;
    inst->input_ring_out = 0;

    pwm_output_load_sd_func(inst, config->type);

    if (!pwm_using_int) {
        float_loop_filter_state_t *flfs = inst->float_loop_filter_state;
        bzero(flfs, sizeof(float_loop_filter_state_t));
    } else {
        int_loop_filter_state_t *ilfs = inst->int_loop_filter_state;
        bzero(ilfs, sizeof(int_loop_filter_state_t));
    }
    pwm_set_pins(inst);
    pwm_setup_pwm(inst);
    pwm_setup_dma(inst);
    inst->pre_emphasis_freq = config->pre_emp_freq;
    pre_emphasis_filter_init(inst);
    if (!pwm_using_int) {
        float_loop_filter_state_t *flfs = inst->float_loop_filter_state;
        flfs->buf = b->buf;
    } else {
        int_loop_filter_state_t *ilfs = inst->int_loop_filter_state;
        ilfs->buf = b->buf;
    }
    inst->enabled = true;
    return 0;
}

void pwm_output_teardown(public_pwm_output_instance_t *p_inst) {
    if (!p_inst)
        return;
    if (!pwm_data[p_inst->inst_num])
        return;
    pwm_output_instance_t *inst = &pwm_data[p_inst->inst_num]->inst;
    if (!inst) {
        return;
    }
    inst->enabled = false;
    pwm_unsetup_dma(inst);
    pwm_unsetup_pwm(inst);
    pwm_unset_pins(inst);
    free(inst->input_ring_buf);
    inst->input_ring_buf = NULL;
    if (!pwm_using_int && inst->f_sigma_delta_func) {
        give_sigma_delta_func_ptr(inst->f_sigma_delta_func);
    }
    if (pwm_using_int && inst->i_sigma_delta_func) {
        give_sigma_delta_func_ptr(inst->i_sigma_delta_func);
    }
    pwm_dyn_load_free_unused();
    free(pwm_data[p_inst->inst_num]);
    pwm_data[p_inst->inst_num] = NULL;
}

void pwm_output_change_pin(public_pwm_output_instance_t *p_inst, int pin) {
    pwm_output_instance_t *inst = &pwm_data[p_inst->inst_num]->inst;
    if (!inst) {
        return;
    }
    dspi_log_now("pwm_output_change_pin: %d\n", pin);
    pwm_unset_pins(inst);
    pwm_unsetup_pwm(inst);
    inst->audio_pin_base = pin;
    p_inst->audio_pin_base = pin;
    pwm_setup_pwm(inst);
    pwm_change_dma(inst);
    pwm_set_pins(inst);
}

void pwm_output_set_enabled(pwm_output_instance_t *inst, bool enabled) {
    inst->enabled = enabled;
    // dspi_log_now("pwm_output_set_enabled: %d\n", enabled);
}

void pwm_set_pin(uint8_t pin) {
    gpio_set_function(pin, GPIO_FUNC_PWM);
    gpio_set_drive_strength(pin, GPIO_DRIVE_STRENGTH_12MA);
    gpio_set_slew_rate(pin, GPIO_SLEW_RATE_FAST);
}

void pwm_set_pins(pwm_output_instance_t *inst) {
    int pwm_pin = inst->audio_pin_base;
    if (!inst->sd_func->is_mono && !(inst->audio_pin_base & 0x01)) {
        pwm_set_pin(pwm_pin);
        pwm_set_pin(pwm_pin + 1);
    } else {
        pwm_set_pin(pwm_pin);
    }
}

void pwm_unset_pins(pwm_output_instance_t *inst) {
    int pwm_pin = inst->audio_pin_base;
    if (!inst->sd_func->is_mono && !(inst->audio_pin_base & 0x01)) {
        gpio_deinit(pwm_pin);
        gpio_deinit(pwm_pin + 1);
    } else {
        gpio_deinit(pwm_pin);
    }
}

static void pwm_setup_pwm(pwm_output_instance_t *inst) {
    int os_ratio = inst->sd_func->os;
    inst->freq = inst->sd_func->sample_rate;
    struct pwm_params *p = inst->pwm_params;

    uint32_t const clock_hz = clock_get_hz(clk_sys);

    uint32_t pwm_wrap;
    int freq = inst->sd_func->sample_rate;
    if (freq == 96000) {
        freq = 48000;
    }
    if (freq == 44100 && os_ratio == 9) {
        pwm_wrap = 387;
    } else {
        pwm_wrap = clock_hz / (freq * 2 * os_ratio);
    }
    p->wrap = (uint32_t)pwm_wrap;
    p->center = p->wrap / 2;

    p->slice_num = pwm_gpio_to_slice_num(inst->audio_pin_base & 0xfe);
    pwm_config pc = pwm_get_default_config();
    pwm_config_set_clkdiv(&pc, 1.0);
    pwm_config_set_wrap(&pc, p->wrap - 1);
    pwm_config_set_phase_correct(&pc, true);
    pwm_init(p->slice_num, &pc, true);
    pwm_set_chan_level(p->slice_num, 0, p->center);
    pwm_set_chan_level(p->slice_num, 1, p->center);
}

static void pwm_unsetup_pwm(pwm_output_instance_t *inst) {
    struct pwm_params *p = inst->pwm_params;
    pwm_set_enabled(p->slice_num, false);
}

static void inline pwm_change_dma_2350(pwm_output_instance_t *inst) {
    pwm_buffer_t *b = inst->pwm_buffer;
    struct pwm_params *p = inst->pwm_params;
    dma_channel_abort(inst->dma_channel);
    dma_channel_config_t c = dma_channel_get_default_config(inst->dma_channel);
    channel_config_set_dreq(&c, pwm_get_dreq(p->slice_num));
    channel_config_set_ring(&c, false, b->ring_bits);
    dma_channel_configure(inst->dma_channel, &c, &pwm_hw->slice[p->slice_num].cc, (void *)b->buf, dma_encode_endless_transfer_count(), true);
}

static void pwm_change_dma(pwm_output_instance_t *inst) {
    pwm_change_dma_2350(inst);
}

static void inline pwm_dma_run_2350(pwm_output_instance_t *inst) {
    dma_channel_start(inst->dma_channel);
}

static void inline pwm_dma_run_2040(pwm_output_instance_t *inst) {
    dma_channel_start(inst->dma_channel);
}

static void inline pwm_dma_run(pwm_output_instance_t *inst) {
    if (!inst->dma_running) {
        pwm_buffer_t *b = inst->pwm_buffer;
        update_pwm_buffer_state(inst, 0);
        int32_t out_fill = b->used / inst->sd_func->os;
        ;
        if (out_fill < 100) {
            // dspi_log("F %d\n", out_fill);
            return;
        }
        if (!pwm_using_int) {
            pwm_dma_run_2350(inst);
        } else {
            pwm_dma_run_2040(inst);
        }
        inst->dma_running = 1;
        inst->dma_start_time = time_us_64();
        // dspi_log("DMA R\n");
    }
}

static void inline pwm_dma_stop_2350(pwm_output_instance_t *inst) {
    dma_channel_abort(inst->dma_channel);
}

static void inline pwm_dma_stop_2040(pwm_output_instance_t *inst) {
    dma_channel_abort(inst->dma_reload_channel);
    dma_channel_abort(inst->dma_channel);
}

static void pwm_dma_stop(pwm_output_instance_t *inst) {
    if (!pwm_using_int) {
        pwm_dma_stop_2350(inst);
    } else {
        pwm_dma_stop_2040(inst);
    }
    struct pwm_params *p = inst->pwm_params;
    pwm_set_chan_level(p->slice_num, 0, p->center);
    pwm_set_chan_level(p->slice_num, 1, p->center);
    // dspi_log("DMA S\n");
    inst->dma_running = 0;
}

static void pwm_dma_stop_and_reset(pwm_output_instance_t *inst) {
    pwm_dma_stop(inst);
    pwm_buffer_t *b = inst->pwm_buffer;
    float_loop_filter_state_t *s = inst->float_loop_filter_state;
    pwm_params_t *p = inst->pwm_params;
    uint16_t center = (uint16_t)p->center;
    uint32_t silence = center << 16 | center;
    for (int i = 0; i < b->size; i++) {
        b->buf[i] = silence;
    }
    b->write_index = 0;
    dma_channel_set_read_addr(b->dma_channel, (void *)b->buf, false);
    s->buf_index = 0;
    pwm_dma_all_running = false;
}

static void pwm_setup_dma_2350(pwm_output_instance_t *inst) {
    int inst_num = inst->instance_num;
    uint32_t buf_size = default_pwm_buf_size;
    float_loop_filter_state_t *s = inst->float_loop_filter_state;
    pwm_buffer_t *b = inst->pwm_buffer;
    b->dma_channel = inst->dma_channel;
    struct pwm_params *p = inst->pwm_params;
    if (b->buf && b->size < buf_size / 4) {
        free(b->buf);
        b->buf = NULL;
    }
    if (!b->buf) {
        b->buf = aligned_alloc(buf_size, buf_size);
        s->buf = b->buf;
    }
    if (!b->buf) {
        dspi_log_now("pwm_setup_dma: aligned_alloc failed\n");
        while (1)
            tight_loop_contents();
    }
    b->size = buf_size / 4;
    b->ring_bits = 33 - __builtin_clz(b->size);
    b->write_index_mask = b->size - 1;
    s->buf_mask = b->write_index_mask;
    s->buf_index = 0;
    uint16_t center = (uint16_t)p->center;
    uint32_t silence = center << 16 | center;
    for (int i = 0; i < b->size; i++) {
        b->buf[i] = silence;
    }
    if (dma_channel_is_claimed(inst->dma_channel)) {
        dspi_log_now("pwm_setup_dma: dma %d is already claimed\n", inst->dma_channel);
        while (1)
            tight_loop_contents();
    }
    dma_channel_claim(inst->dma_channel);
    dma_channel_config_t c = dma_channel_get_default_config(inst->dma_channel);
    channel_config_set_dreq(&c, pwm_get_dreq(p->slice_num));
    channel_config_set_ring(&c, false, b->ring_bits);
    channel_config_set_high_priority(&c, true);
    // dspi_log("dma cfg %08x\n", c.ctrl);
    dma_channel_configure(inst->dma_channel, &c, &pwm_hw->slice[p->slice_num].cc, (void *)b->buf, dma_encode_endless_transfer_count(), false);
}

static void pwm_setup_dma_2040(pwm_output_instance_t *inst) {
    int inst_num = inst->instance_num;
    uint32_t buf_size = default_pwm_buf_size;
    int_loop_filter_state_t *s = inst->int_loop_filter_state;
    pwm_buffer_t *b = inst->pwm_buffer;
    b->dma_channel = inst->dma_channel;
    struct pwm_params *p = inst->pwm_params;
    if (b->buf && b->size < buf_size / 4) {
        free(b->buf);
        b->buf = NULL;
    }
    if (!b->buf) {
        b->buf = aligned_alloc(buf_size, buf_size);
        s->buf = b->buf;
    }
    if (!b->buf) {
        dspi_log_now("pwm_setup_dma: aligned_alloc failed\n");
        while (1)
            tight_loop_contents();
    }
    b->size = buf_size / 4;
    b->write_index_mask = b->size - 1;
    s->buf_mask = b->write_index_mask;
    s->buf_index = 0;
    uint16_t center = (uint16_t)p->center;
    uint32_t silence = center << 16 | center;
    for (int i = 0; i < b->size; i++) {
        b->buf[i] = silence;
    }
    if (dma_channel_is_claimed(inst->dma_channel) || dma_channel_is_claimed(inst->dma_reload_channel)) {
        dspi_log_now("pwm_setup_dma: dma %d or %d is already claimed\n", inst->dma_channel, inst->dma_reload_channel);
        while (1)
            tight_loop_contents();
    }
    dma_channel_claim(inst->dma_channel);
    dma_channel_claim(inst->dma_reload_channel);
    dma_channel_config_t c = dma_channel_get_default_config(inst->dma_channel);
    dma_channel_config_t c_reload = dma_channel_get_default_config(inst->dma_reload_channel);

    channel_config_set_dreq(&c, pwm_get_dreq(p->slice_num));
    channel_config_set_high_priority(&c, true);
    channel_config_set_chain_to(&c, inst->dma_reload_channel);
    dma_channel_configure(inst->dma_channel, &c, &pwm_hw->slice[p->slice_num].cc, (void *)b->buf, b->size, false);

    channel_config_set_high_priority(&c_reload, true);
    channel_config_set_read_increment(&c_reload, false);
    channel_config_set_write_increment(&c_reload, false);
    dma_channel_configure(inst->dma_reload_channel, &c_reload, &dma_hw->ch[inst->dma_channel].al3_read_addr_trig, &b->buf, 1, false);
}

static void pwm_setup_dma(pwm_output_instance_t *inst) {
    if (!pwm_using_int) {
        pwm_setup_dma_2350(inst);
    } else {
        pwm_setup_dma_2040(inst);
    }
}

static void pwm_unsetup_dma_2350(pwm_output_instance_t *inst) {
    dma_channel_abort(inst->dma_channel);
    dma_channel_unclaim(inst->dma_channel);
    dma_channel_cleanup(inst->dma_channel);
}

static void pwm_unsetup_dma_2040(pwm_output_instance_t *inst) {
    dma_channel_abort(inst->dma_reload_channel);
    dma_channel_unclaim(inst->dma_reload_channel);
    dma_channel_cleanup(inst->dma_reload_channel);
    dma_channel_abort(inst->dma_channel);
    dma_channel_unclaim(inst->dma_channel);
    dma_channel_cleanup(inst->dma_channel);
}

static void pwm_unsetup_dma(pwm_output_instance_t *inst) {
    if (!pwm_using_int) {
        pwm_unsetup_dma_2350(inst);
    } else {
        pwm_unsetup_dma_2040(inst);
    }
}
