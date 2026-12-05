// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Stephen Dredge

#ifndef F_PWM_FILTERS_H
#define F_PWM_FILTERS_H
#include <stdint.h>

typedef struct float_loop_filter_state {
        uint32_t *buf;
        uint32_t buf_index;
        uint32_t buf_mask;
        float z1_l;
        float z1_r;
        float z2_l;
        float z2_r;
        float z3_l;
        float z3_r;
        float z4_l;
        float z4_r;
        float z5_l;
        float z5_r;
        float z6_l;
        float z6_r;
        float output_l;
        float output_r;
        float inverse_sync_z1_l;
        float inverse_sync_z1_r;
        float inverse_sync_z2_l;
        float inverse_sync_z2_r;
        float pre_emp_b0;
        float pre_emp_b1;
        float pre_emp_in_z1_l;
        float pre_emp_in_z1_r;
        float pre_emp_out_z1_l;
        float pre_emp_out_z1_r;
} float_loop_filter_state_t;

#ifndef __vcvta_s32_f32
inline int32_t __vcvta_s32_f32(float x) {
    int32_t result;
    // the initial vmov into an FPU register before this block even executes.
    __asm__ volatile (
        "vcvta.s32.f32 s0, %1 \n\t"  // Convert the input FPU register into s0
        "vmov %0, s0"               // Explicitly pass the result back to core register
        : "=r" (result)             // Output: core integer register
        : "t" (x)                   // Input: allocation handled cleanly by GCC's FPU tracking
        : "s0"                      // Tells GCC that s0 is dirtied
    );
    return result;
}
#endif

__attribute__((always_inline)) inline void f_inverse_sync_44100(float *l, float *r, float_loop_filter_state_t *s) {
        // ps = -0.090281; pc = 1.180562;
        // scaled pc = 1, ps = 0.0764729, gain 0.8470542
	float l_tmp = s->inverse_sync_z1_l - (*l + s->inverse_sync_z2_l) * 0.0764729f;
	float r_tmp = s->inverse_sync_z1_r - (*r + s->inverse_sync_z2_r) * 0.0764729f;
        s->inverse_sync_z2_l = s->inverse_sync_z1_l;
        s->inverse_sync_z2_r = s->inverse_sync_z1_r;
        s->inverse_sync_z1_l = *l; 
        s->inverse_sync_z1_r = *r;
        *l = l_tmp;
        *r = r_tmp; 
}       
        

__attribute__((always_inline)) inline void f_inverse_sync_48000(float *l, float *r, float_loop_filter_state_t *s) {
	// ps = -0.091775; pc = 1.183550;
	// scaled to pc = 1, ps = 0.07754214,  gain = 0.84491572
	float l_tmp = s->inverse_sync_z1_l - (*l + s->inverse_sync_z2_l) * 0.07754214f;
	float r_tmp = s->inverse_sync_z1_r - (*r + s->inverse_sync_z2_r) * 0.07754214f;
	s->inverse_sync_z2_l = s->inverse_sync_z1_l;
	s->inverse_sync_z2_r = s->inverse_sync_z1_r;
	s->inverse_sync_z1_l = *l;
	s->inverse_sync_z1_r = *r;
	*l = l_tmp;
	*r = r_tmp;
}


// CHECKME, check gain
__attribute__((always_inline)) inline void f_pre_emphasis_filter(float *left, float *right, float_loop_filter_state_t *s) {
        float l = -*left  * s->pre_emp_b0 + s->pre_emp_in_z1_l *s->pre_emp_b1  - s->pre_emp_out_z1_l * 0.12f;
	float r = -*right * s->pre_emp_b0 + s->pre_emp_in_z1_r *s->pre_emp_b1  - s->pre_emp_out_z1_r * 0.12f;

        s->pre_emp_in_z1_l = *left;
        s->pre_emp_in_z1_r = *right;
        s->pre_emp_out_z1_l = l;
        s->pre_emp_out_z1_r = r;

        *left = l;
        *right = r;
}


__attribute__((always_inline)) inline void f_set_pwm_val_007812_160(float target_l, float target_r, float *output_l, float *output_r, uint32_t *buf){
	int32_t pwm_val_l = __vcvta_s32_f32(target_l / 0.007812f);
	int32_t pwm_val_r = __vcvta_s32_f32(target_r / 0.007812f);
	*output_l = (float)pwm_val_l * 0.007812f;
	*output_r = (float)pwm_val_r * 0.007812f;
	*buf = ((pwm_val_r + 160) << 16) | (pwm_val_l + 160);
}

__attribute__((always_inline)) inline void f_set_pwm_val_007812_160_mono(float target_l, float *output_l, uint32_t *buf){
	int32_t pwm_val_l = __vcvta_s32_f32(target_l / 0.007812f);
	*output_l = (float)pwm_val_l * 0.007812f;
	int32_t val = pwm_val_l + 160;
	*buf = (val << 16) | val;
}

__attribute__((always_inline)) inline void f_set_pwm_val_006250_200(float target_l, float target_r, float *output_l, float *output_r, uint32_t *buf){
	int32_t pwm_val_l = __vcvta_s32_f32(target_l / 0.006250f);
	int32_t pwm_val_r = __vcvta_s32_f32(target_r / 0.006250f);
	*output_l = (float)pwm_val_l * 0.006250f;
	*output_r = (float)pwm_val_r * 0.006250f;
	*buf = ((pwm_val_r + 200) << 16) | (pwm_val_l + 200);
}

__attribute__((always_inline)) inline void f_set_pwm_val_006250_200_mono(float target_l, float *output_l, uint32_t *buf){
	int32_t pwm_val_l = __vcvta_s32_f32(target_l / 0.006250f);
	*output_l = (float)pwm_val_l * 0.006250f;
	int32_t val = pwm_val_l + 200;
	*buf = (val << 16) | val;
}

__attribute__((always_inline)) inline void f_set_pwm_val_012500_100(float target_l, float target_r, float *output_l, float *output_r, uint32_t *buf){
	int32_t pwm_val_l = __vcvta_s32_f32(target_l / 0.012500f);
	int32_t pwm_val_r = __vcvta_s32_f32(target_r / 0.012500f);
	*output_l = (float)pwm_val_l * 0.012500f;
	*output_r = (float)pwm_val_r * 0.012500f;
	*buf = ((pwm_val_r + 100) << 16) | (pwm_val_l + 100);
}

__attribute__((always_inline)) inline void f_set_pwm_val_006494_193(float target_l, float target_r, float *output_l, float *output_r, uint32_t *buf){
	int32_t pwm_val_l = __vcvta_s32_f32(target_l / 0.006494f);
	int32_t pwm_val_r = __vcvta_s32_f32(target_r / 0.006494f);
	*output_l = (float)pwm_val_l * 0.006494f;
	*output_r = (float)pwm_val_r * 0.006494f;
	*buf = ((pwm_val_r + 193) << 16) | (pwm_val_l + 193);
}

__attribute__((always_inline)) inline void f_set_pwm_val_006494_193_mono(float target_l, float *output_l, uint32_t *buf){
	int32_t pwm_val_l = __vcvta_s32_f32(target_l / 0.006494f);
	*output_l = (float)pwm_val_l * 0.006494f;
	int32_t val = pwm_val_l + 193;
	*buf = (val << 16) | val;
}

__attribute__((always_inline)) inline void calculate_f_pwm_sample_2_10_250_cheb(float input_l, float input_r, float_loop_filter_state_t *s, uint32_t *buf) {
	float old_z2_l = s->z2_l;
	s->z2_l += s->z1_l - s->output_l * 1.622315f;
	s->z1_l += (input_l - s->output_l) * 0.775874f - old_z2_l * 0.048936f;
	float old_z2_r = s->z2_r;
	s->z2_r += s->z1_r - s->output_r * 1.622315f;
	s->z1_r += (input_r - s->output_r) * 0.775874f - old_z2_r * 0.048936f;
	f_set_pwm_val_007812_160(s->z2_l, s->z2_r, &s->output_l, &s->output_r,  buf);
}

__attribute__((always_inline)) inline void calculate_f_pwm_sample_2_10_250_simple(float input_l, float input_r, float_loop_filter_state_t *s, uint32_t *buf) {
	s->z2_l += s->z1_l - s->output_l * 1.622315f;
	s->z1_l += (input_l - s->output_l) * 0.775874f;
	s->z2_r += s->z1_r - s->output_r * 1.622315f;
	s->z1_r += (input_r - s->output_r) * 0.775874f;
	f_set_pwm_val_007812_160(s->z2_l, s->z2_r, &s->output_l, &s->output_r,  buf);
}

__attribute__((always_inline)) inline void calculate_f_pwm_sample_2_10_250_simple_mono(float input_l, float_loop_filter_state_t *s, uint32_t *buf) {
	s->z2_l += s->z1_l - s->output_l * 1.622315f;
	s->z1_l += (input_l - s->output_l) * 0.775874f;
	f_set_pwm_val_007812_160_mono(s->z2_l, &s->output_l,  buf);
}

__attribute__((always_inline)) inline void calculate_f_pwm_sample_2_8_250_cheb(float input_l, float input_r, float_loop_filter_state_t *s, uint32_t *buf) {
	float old_z2_l = s->z2_l;
	s->z2_l += s->z1_l - s->output_l * 1.634962f;
	s->z1_l += (input_l - s->output_l) * 0.762792f - old_z2_l * 0.076092f;
	float old_z2_r = s->z2_r;
	s->z2_r += s->z1_r - s->output_r * 1.634962f;
	s->z1_r += (input_r - s->output_r) * 0.762792f - old_z2_r * 0.076092f;
	f_set_pwm_val_006250_200(s->z2_l, s->z2_r, &s->output_l, &s->output_r,  buf);
}

__attribute__((always_inline)) inline void calculate_f_pwm_sample_2_8_250_simple(float input_l, float input_r, float_loop_filter_state_t *s, uint32_t *buf) {
	s->z2_l += s->z1_l - s->output_l * 1.634962f;
	s->z1_l += (input_l - s->output_l) * 0.762792f;
	s->z2_r += s->z1_r - s->output_r * 1.634962f;
	s->z1_r += (input_r - s->output_r) * 0.762792f;
	f_set_pwm_val_006250_200(s->z2_l, s->z2_r, &s->output_l, &s->output_r,  buf);
}

__attribute__((always_inline)) inline void calculate_f_pwm_sample_2_8_250_simple_mono(float input_l, float_loop_filter_state_t *s, uint32_t *buf) {
	s->z2_l += s->z1_l - s->output_l * 1.634962f;
	s->z1_l += (input_l - s->output_l) * 0.762792f;
	f_set_pwm_val_006250_200_mono(s->z2_l, &s->output_l,  buf);
}

__attribute__((always_inline)) inline void calculate_f_pwm_sample_2_9_250_cheb(float input_l, float input_r, float_loop_filter_state_t *s, uint32_t *buf) {
	float old_z2_l = s->z2_l;
	s->z2_l += s->z1_l - s->output_l * 1.627580f;
	s->z1_l += (input_l - s->output_l) * 0.770375f - old_z2_l * 0.060293f;
	float old_z2_r = s->z2_r;
	s->z2_r += s->z1_r - s->output_r * 1.627580f;
	s->z1_r += (input_r - s->output_r) * 0.770375f - old_z2_r * 0.060293f;
	f_set_pwm_val_006494_193(s->z2_l, s->z2_r, &s->output_l, &s->output_r,  buf);
}

__attribute__((always_inline)) inline void calculate_f_pwm_sample_2_9_250_simple(float input_l, float input_r, float_loop_filter_state_t *s, uint32_t *buf) {
	s->z2_l += s->z1_l - s->output_l * 1.627580f;
	s->z1_l += (input_l - s->output_l) * 0.770375f;
	s->z2_r += s->z1_r - s->output_r * 1.627580f;
	s->z1_r += (input_r - s->output_r) * 0.770375f;
	f_set_pwm_val_006494_193(s->z2_l, s->z2_r, &s->output_l, &s->output_r,  buf);
}

__attribute__((always_inline)) inline void calculate_f_pwm_sample_2_9_250_simple_mono(float input_l, float_loop_filter_state_t *s, uint32_t *buf) {
	s->z2_l += s->z1_l - s->output_l * 1.627580f;
	s->z1_l += (input_l - s->output_l) * 0.770375f;
	f_set_pwm_val_006494_193_mono(s->z2_l, &s->output_l,  buf);
}

__attribute__((always_inline)) inline void calculate_f_pwm_sample_4_10_250_cheb(float input_l, float input_r, float_loop_filter_state_t *s, uint32_t *buf) {
	float old_z4_l = s->z4_l;
	float old_z2_l = s->z2_l;
	s->z4_l += s->z3_l - s->output_l * 1.844003f;
	s->z3_l += s->z2_l - s->output_l * 1.459267f - old_z4_l * 0.082094f;
	s->z2_l += s->z1_l - s->output_l * 0.650091f;
	s->z1_l += (input_l - s->output_l) * 0.102619f - old_z2_l * 0.014587f;
	float old_z4_r = s->z4_r;
	float old_z2_r = s->z2_r;
	s->z4_r += s->z3_r - s->output_r * 1.844003f;
	s->z3_r += s->z2_r - s->output_r * 1.459267f - old_z4_r * 0.082094f;
	s->z2_r += s->z1_r - s->output_r * 0.650091f;
	s->z1_r += (input_r - s->output_r) * 0.102619f - old_z2_r * 0.014587f;
	f_set_pwm_val_007812_160(s->z4_l, s->z4_r, &s->output_l, &s->output_r,  buf);
}

__attribute__((always_inline)) inline void calculate_f_pwm_sample_4_16_250_cheb(float input_l, float input_r, float_loop_filter_state_t *s, uint32_t *buf) {
	float old_z4_l = s->z4_l;
	float old_z2_l = s->z2_l;
	s->z4_l += s->z3_l - s->output_l * 1.802148f;
	s->z3_l += s->z2_l - s->output_l * 1.433219f - old_z4_l * 0.032578f;
	s->z2_l += s->z1_l - s->output_l * 0.610752f;
	s->z1_l += (input_l - s->output_l) * 0.103391f - old_z2_l * 0.005666f;
	float old_z4_r = s->z4_r;
	float old_z2_r = s->z2_r;
	s->z4_r += s->z3_r - s->output_r * 1.802148f;
	s->z3_r += s->z2_r - s->output_r * 1.433219f - old_z4_r * 0.032578f;
	s->z2_r += s->z1_r - s->output_r * 0.610752f;
	s->z1_r += (input_r - s->output_r) * 0.103391f - old_z2_r * 0.005666f;
	f_set_pwm_val_012500_100(s->z4_l, s->z4_r, &s->output_l, &s->output_r,  buf);
}

__attribute__((always_inline)) inline void calculate_f_pwm_sample_4_8_250_cheb(float input_l, float input_r, float_loop_filter_state_t *s, uint32_t *buf) {
	float old_z4_l = s->z4_l;
	float old_z2_l = s->z2_l;
	s->z4_l += s->z3_l - s->output_l * 1.882615f;
	s->z3_l += s->z2_l - s->output_l * 1.485048f - old_z4_l * 0.126405f;
	s->z2_l += s->z1_l - s->output_l * 0.686474f;
	s->z1_l += (input_l - s->output_l) * 0.101012f - old_z2_l * 0.022911f;
	float old_z4_r = s->z4_r;
	float old_z2_r = s->z2_r;
	s->z4_r += s->z3_r - s->output_r * 1.882615f;
	s->z3_r += s->z2_r - s->output_r * 1.485048f - old_z4_r * 0.126405f;
	s->z2_r += s->z1_r - s->output_r * 0.686474f;
	s->z1_r += (input_r - s->output_r) * 0.101012f - old_z2_r * 0.022911f;
	f_set_pwm_val_006250_200(s->z4_l, s->z4_r, &s->output_l, &s->output_r,  buf);
}

__attribute__((always_inline)) inline void calculate_f_pwm_sample_4_9_250_cheb(float input_l, float input_r, float_loop_filter_state_t *s, uint32_t *buf) {
	float old_z4_l = s->z4_l;
	float old_z2_l = s->z2_l;
	s->z4_l += s->z3_l - s->output_l * 1.860107f;
	s->z3_l += s->z2_l - s->output_l * 1.469817f - old_z4_l * 0.100734f;
	s->z2_l += s->z1_l - s->output_l * 0.665255f;
	s->z1_l += (input_l - s->output_l) * 0.102055f - old_z2_l * 0.018048f;
	float old_z4_r = s->z4_r;
	float old_z2_r = s->z2_r;
	s->z4_r += s->z3_r - s->output_r * 1.860107f;
	s->z3_r += s->z2_r - s->output_r * 1.469817f - old_z4_r * 0.100734f;
	s->z2_r += s->z1_r - s->output_r * 0.665255f;
	s->z1_r += (input_r - s->output_r) * 0.102055f - old_z2_r * 0.018048f;
	f_set_pwm_val_006494_193(s->z4_l, s->z4_r, &s->output_l, &s->output_r,  buf);
}

__attribute__((always_inline)) inline void calculate_f_pwm_sample_6_10_250_cheb(float input_l, float input_r, float_loop_filter_state_t *s, uint32_t *buf) {
	float old_z6_l = s->z6_l;
	float old_z4_l = s->z4_l;
	float old_z2_l = s->z2_l;
	s->z6_l += s->z5_l - s->output_l * 1.925870f;
	s->z5_l += s->z4_l - s->output_l * 1.695402f - old_z6_l * 0.089388f;
	s->z4_l += s->z3_l - s->output_l * 0.963460f;
	s->z3_l += s->z2_l - s->output_l * 0.293108f - old_z4_l * 0.048936f;
	s->z2_l += s->z1_l - s->output_l * 0.078038f;
	s->z1_l += (input_l - s->output_l) * 0.005897f - old_z2_l * 0.006699f;
	float old_z6_r = s->z6_r;
	float old_z4_r = s->z4_r;
	float old_z2_r = s->z2_r;
	s->z6_r += s->z5_r - s->output_r * 1.925870f;
	s->z5_r += s->z4_r - s->output_r * 1.695402f - old_z6_r * 0.089388f;
	s->z4_r += s->z3_r - s->output_r * 0.963460f;
	s->z3_r += s->z2_r - s->output_r * 0.293108f - old_z4_r * 0.048936f;
	s->z2_r += s->z1_r - s->output_r * 0.078038f;
	s->z1_r += (input_r - s->output_r) * 0.005897f - old_z2_r * 0.006699f;
	f_set_pwm_val_007812_160(s->z6_l, s->z6_r, &s->output_l, &s->output_r,  buf);
}

__attribute__((always_inline)) inline void calculate_f_pwm_sample_6_16_250_cheb(float input_l, float input_r, float_loop_filter_state_t *s, uint32_t *buf) {
	float old_z6_l = s->z6_l;
	float old_z4_l = s->z4_l;
	float old_z2_l = s->z2_l;
	s->z6_l += s->z5_l - s->output_l * 1.854153f;
	s->z5_l += s->z4_l - s->output_l * 1.613605f - old_z6_l * 0.035556f;
	s->z4_l += s->z3_l - s->output_l * 0.873200f;
	s->z3_l += s->z2_l - s->output_l * 0.279189f - old_z4_l * 0.019214f;
	s->z2_l += s->z1_l - s->output_l * 0.062082f;
	s->z1_l += (input_l - s->output_l) * 0.005248f - old_z2_l * 0.002596f;
	float old_z6_r = s->z6_r;
	float old_z4_r = s->z4_r;
	float old_z2_r = s->z2_r;
	s->z6_r += s->z5_r - s->output_r * 1.854153f;
	s->z5_r += s->z4_r - s->output_r * 1.613605f - old_z6_r * 0.035556f;
	s->z4_r += s->z3_r - s->output_r * 0.873200f;
	s->z3_r += s->z2_r - s->output_r * 0.279189f - old_z4_r * 0.019214f;
	s->z2_r += s->z1_r - s->output_r * 0.062082f;
	s->z1_r += (input_r - s->output_r) * 0.005248f - old_z2_r * 0.002596f;
	f_set_pwm_val_012500_100(s->z6_l, s->z6_r, &s->output_l, &s->output_r,  buf);
}

__attribute__((always_inline)) inline void calculate_f_pwm_sample_6_8_250_cheb(float input_l, float input_r, float_loop_filter_state_t *s, uint32_t *buf) {
	float old_z6_l = s->z6_l;
	float old_z4_l = s->z4_l;
	float old_z2_l = s->z2_l;
	s->z6_l += s->z5_l - s->output_l * 1.991974f;
	s->z5_l += s->z4_l - s->output_l * 1.774950f - old_z6_l * 0.137336f;
	s->z4_l += s->z3_l - s->output_l * 1.049025f;
	s->z3_l += s->z2_l - s->output_l * 0.303833f - old_z4_l * 0.076092f;
	s->z2_l += s->z1_l - s->output_l * 0.094041f;
	s->z1_l += (input_l - s->output_l) * 0.006307f - old_z2_l * 0.010546f;
	float old_z6_r = s->z6_r;
	float old_z4_r = s->z4_r;
	float old_z2_r = s->z2_r;
	s->z6_r += s->z5_r - s->output_r * 1.991974f;
	s->z5_r += s->z4_r - s->output_r * 1.774950f - old_z6_r * 0.137336f;
	s->z4_r += s->z3_r - s->output_r * 1.049025f;
	s->z3_r += s->z2_r - s->output_r * 0.303833f - old_z4_r * 0.076092f;
	s->z2_r += s->z1_r - s->output_r * 0.094041f;
	s->z1_r += (input_r - s->output_r) * 0.006307f - old_z2_r * 0.010546f;
	f_set_pwm_val_006250_200(s->z6_l, s->z6_r, &s->output_l, &s->output_r,  buf);
}

__attribute__((always_inline)) inline void calculate_f_pwm_sample_6_9_250_cheb(float input_l, float input_r, float_loop_filter_state_t *s, uint32_t *buf) {
	float old_z6_l = s->z6_l;
	float old_z4_l = s->z4_l;
	float old_z2_l = s->z2_l;
	s->z6_l += s->z5_l - s->output_l * 1.953447f;
	s->z5_l += s->z4_l - s->output_l * 1.728104f - old_z6_l * 0.109584f;
	s->z4_l += s->z3_l - s->output_l * 0.998877f;
	s->z3_l += s->z2_l - s->output_l * 0.297830f - old_z4_l * 0.060293f;
	s->z2_l += s->z1_l - s->output_l * 0.084563f;
	s->z1_l += (input_l - s->output_l) * 0.006093f - old_z2_l * 0.008296f;
	float old_z6_r = s->z6_r;
	float old_z4_r = s->z4_r;
	float old_z2_r = s->z2_r;
	s->z6_r += s->z5_r - s->output_r * 1.953447f;
	s->z5_r += s->z4_r - s->output_r * 1.728104f - old_z6_r * 0.109584f;
	s->z4_r += s->z3_r - s->output_r * 0.998877f;
	s->z3_r += s->z2_r - s->output_r * 0.297830f - old_z4_r * 0.060293f;
	s->z2_r += s->z1_r - s->output_r * 0.084563f;
	s->z1_r += (input_r - s->output_r) * 0.006093f - old_z2_r * 0.008296f;
	f_set_pwm_val_006494_193(s->z6_l, s->z6_r, &s->output_l, &s->output_r,  buf);
}
                
__attribute__((always_inline)) inline void f_inc_pwm_buf(float_loop_filter_state_t *s) {
        s->buf_index++;
        s->buf_index &= s->buf_mask;
}       

#endif
