
#ifndef PWM_DYN_LOAD_H
#define PWM_DYN_LOAD_H
#include <stdint.h>
#include "i_pwm_filters_priv.h"
#include "f_pwm_filters_priv.h"

struct pwm_dyn_load_func {
        const void *start;
        const void *end;
        const uint32_t sample_rate;
        const uint8_t id;
        const uint8_t rank;
        const uint8_t os;
        const uint8_t is_sub;
        const uint8_t is_mono;
        const uint8_t type;
        const uint32_t alloc_size;
        const char name[32];
};

typedef void (*i_sigma_delta_func_t)(int_loop_filter_state_t *s, int32_t *left, int32_t *right, uint32_t sample_count);

typedef void (*f_sigma_delta_func_t)(float_loop_filter_state_t *s, float *left, float *right, uint32_t sample_count);

void *get_sigma_delta_func_ptr_by_id(uint8_t id, uint8_t type, const struct pwm_dyn_load_func **func);
i_sigma_delta_func_t *i_get_sigma_delta_func_ptr_by_id(uint8_t id);
f_sigma_delta_func_t *f_get_sigma_delta_func_ptr_by_id(uint8_t id);

void give_sigma_delta_func_ptr(void *buf);
void i_give_sigma_delta_func_ptr(i_sigma_delta_func_t *buf);
void f_give_sigma_delta_func_ptr(f_sigma_delta_func_t *buf);

int8_t get_func_id_by_prop(uint32_t sample_rate, uint8_t rank, uint8_t is_sub, uint8_t is_mono, uint8_t type);
int8_t i_get_func_id_by_prop(uint32_t sample_rate, uint8_t rank, uint8_t is_sub, uint8_t is_mono);
int8_t f_get_func_id_by_prop(uint32_t sample_rate, uint8_t rank, uint8_t is_sub, uint8_t is_mono);
i_sigma_delta_func_t *i_get_sigma_delta_func_ptr_by_prop(uint32_t sample_rate, uint8_t rank, uint8_t is_sub, uint8_t is_mono);
f_sigma_delta_func_t *f_get_sigma_delta_func_ptr_by_prop(uint32_t sample_rate, uint8_t rank, uint8_t is_sub, uint8_t is_mono);

void pwm_dyn_load_free_all();
void pwm_dyn_load_free_unused();

#endif
