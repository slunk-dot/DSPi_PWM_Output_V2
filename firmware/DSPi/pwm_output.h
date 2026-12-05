#ifndef _PWM_OUTPUT_H
#define _PWM_OUTPUT_H

#include "pwm_output/pwm_dyn_load.h"

#include "config.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PICO_AUDIO_PWM_MAX_INSTANCES 4
#define PICO_AUDIO_PWM_CHUNK_SIZE 48L

#define PWM_TYPE_SUB (1 << 7)
#define PWM_TYPE_MONO (1 << 6)
#define PWM_TYPE_UPSAMPLE (1 << 5)

typedef struct public_pwm_output_instance {
    uint8_t inst_num;
    uint8_t audio_pin_base;
} public_pwm_output_instance_t;

extern public_pwm_output_instance_t *public_pwm_output_instance_ptrs[NUM_SPDIF_INSTANCES];

typedef struct pwm_output_config {
    uint8_t instance_num;
    uint8_t audio_pin_base; // Left channel, Right +1
    uint8_t dma_channel;
    uint8_t dma_reload_channel;
    uint8_t type;
    float pre_emp_freq;
    void *ring_base;
} pwm_output_config_t;

void pwm_check_input(float *buf, uint32_t count);
void pwm_test_setup();

void pwm_outputs_do_work();
void pwm_usb_mute();

uint32_t pwm_output_get_consumed_samples(public_pwm_output_instance_t *p_inst);
uint32_t pwm_output_get_queued_samples(public_pwm_output_instance_t *p_inst, bool in_isr);
uint32_t pwm_output_get_rx_samples(public_pwm_output_instance_t *p_inst);
uint32_t pwm_output_get_max_take_samples(public_pwm_output_instance_t *p_inst);
uint32_t pwm_output_get_running(public_pwm_output_instance_t *p_inst);
void pwm_output_insert_silence(public_pwm_output_instance_t *p_inst, uint32_t count);

void pwm_output_change_pin(public_pwm_output_instance_t *p_inst, int pin);
int pwm_output_setup(public_pwm_output_instance_t *p_inst, uint32_t output_rate_hz, const pwm_output_config_t *config);
void pwm_output_teardown(public_pwm_output_instance_t *p_inst);

void pwm_output_take_input(public_pwm_output_instance_t *p_inst, void *left, void *right, uint32_t count);

void pwm_outputs_reset_and_mute();
void pwm_dma_run_all();

#ifdef __cplusplus
}
#endif

#endif //_PWM_OUTPUT_H
