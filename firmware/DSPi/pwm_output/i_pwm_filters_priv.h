// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Stephen Dredge

#ifndef I_PWM_FILTERS_H
#define i_PWM_FILTERS_H
#include <stdint.h>


typedef struct int_loop_filter_state {
	uint32_t *buf;
	uint32_t buf_index;
	uint32_t buf_mask;
	int32_t z1_l;
	int32_t z1_r;
	int32_t z2_l;
	int32_t z2_r;
	int32_t z3_l;
	int32_t z3_r;
	int32_t z4_l;
	int32_t z4_r;
	int32_t z5_l;
	int32_t z5_r;
	int32_t z6_l;
	int32_t z6_r;
	int32_t output_l;
	int32_t output_r;
	int32_t inverse_sync_z1_l;
	int32_t inverse_sync_z1_r;
	int32_t inverse_sync_z2_l;
	int32_t inverse_sync_z2_r;
	uint32_t pre_emp_b0;
	uint32_t pre_emp_b1;
	int32_t pre_emp_in_z1_l;
	int32_t pre_emp_in_z1_r;
	int32_t pre_emp_out_z1_l;
	int32_t pre_emp_out_z1_r;
} int_loop_filter_state_t;


// gcc seems to have the wrong cost for muls and sometimes optimises constant multiplies to shifts, force use of muls	
/*
__attribute__((always_inline)) inline int32_t hm(int32_t val, uint32_t immediate_8bit) {
    int32_t result;
    asm (
        "movs %[res], %[imm]\n\t"  // Load 8-bit immediate constant into register
        "muls %[res], %[val]"      // Execute 32x32 hardware multiply
        : [res] "=&r" (result)
        : [val] "r" (val), [imm] "I" (immediate_8bit)
    );
    return result;
}

#define hm_macro(val, imm) ({ \
    int32_t result; \
    asm ( \
        "movs %[res], #" #imm "\n\t" \
        "muls %[res], %[val]" \
        : [res] "=&r" (result) \
        : [val] "r" (val) \
    ); \
    result; \
})
*/

extern void __attribute__((error("hm() immediate must be a compile-time constant!"))) 
hm_must_be_constant_error(void);

/*

__attribute__((always_inline)) inline int32_t hm(int32_t val, uint32_t immediate_8bit) {
    
    // Compile-time check
    if (__builtin_constant_p(immediate_8bit)) {
        int32_t result;
        asm (
            "movs %[res], %[imm]\n\t"  // Load 8-bit immediate safely
            "muls %[res], %[val]"      // Cortex-M0: res = res * val
            : [res] "=r" (result)
            : [val] "r" (val), [imm] "I" (immediate_8bit)
        );
        return result;
    } else {
        // Safe-guard: If the compiler can't prove it's a constant, break the build
        hm_must_be_constant_error();
        return 0; 
    }
}    
*/

__attribute__((always_inline)) inline int32_t hm(int32_t val, uint32_t immediate_8bit) {
    if (__builtin_constant_p(immediate_8bit)) {
        asm (
            ".syntax unified\n\t"
            "movs r0, %[imm]\n\t"        // Temporary scratch register for the immediate
            "muls %[val], %[val], r0"    // val = val * r0
            : [val] "+l" (val)           // '+' means read and write
            : [imm] "I" (immediate_8bit)
            : "r0"                       // Inform GCC we are overwriting r0
        );
        return val;
    } else {
        hm_must_be_constant_error();
        return 0;
    }
}

// Multiply Long by Byte with Shift
__attribute__((always_inline)) inline int32_t mlbs(int32_t val, uint8_t shift, uint8_t m) {
	return hm((val >> shift), m);
}	

// Multiply Long by Short
__attribute__((always_inline)) inline int32_t mls(int32_t val, uint16_t m) {
        int32_t high = (val >> 16) * m;
        int32_t low =  (val & 0xffff) * m;
        return high + (low >> 16);
}  


__attribute__((always_inline)) inline void i_inverse_sync_44100(int32_t *l, int32_t *r, int_loop_filter_state_t *s) {
	// ps = -0.090281; pc = 1.180562;
	// scaled to 2^16, pc = 1, ps = 0.0764729, gain 0.8470542 
	int32_t l_tmp = s->inverse_sync_z1_l - mls(*l + s->inverse_sync_z2_l, 0x1293);
	int32_t r_tmp = s->inverse_sync_z1_r - mls(*r + s->inverse_sync_z2_r, 0x1293);
	s->inverse_sync_z2_l = s->inverse_sync_z1_l;
	s->inverse_sync_z2_r = s->inverse_sync_z1_r;
	s->inverse_sync_z1_l = *l;
	s->inverse_sync_z1_r = *r;
	*l = l_tmp;
	*r = r_tmp;
}


__attribute__((always_inline)) inline void i_inverse_sync_48000(int32_t *l, int32_t *r, int_loop_filter_state_t *s) {
        // ps = -0.091775; pc = 1.183550;
        // scaled to 2^16, pc = 1, ps = 0.07754214,  gain = 0.84491572
	int32_t l_tmp = s->inverse_sync_z1_l - mls(*l + s->inverse_sync_z2_l, 0x13d9);
	int32_t r_tmp = s->inverse_sync_z1_r - mls(*r + s->inverse_sync_z2_r, 0x13d9);
        s->inverse_sync_z2_l = s->inverse_sync_z1_l;
        s->inverse_sync_z2_r = s->inverse_sync_z1_r;
        s->inverse_sync_z1_l = *l;
        s->inverse_sync_z1_r = *r;
        *l = l_tmp;
        *r = r_tmp;
}


// CHECKME, check gain 
// coeffs 16 bit, 0x1000 = 1, allows for 800hz and above 	
__attribute__((always_inline)) inline void i_pre_emphasis_filter(int32_t *left, int32_t *right, int_loop_filter_state_t *s) {
	int32_t l = -mls(*left, s->pre_emp_b0) + mls(s->pre_emp_in_z1_l, s->pre_emp_b1)  - mls(s->pre_emp_out_z1_l, 0x1eb8 >> 4); // 0x1eb8 = 0.12
	int32_t r = -mls(*right, s->pre_emp_b0) + mls(s->pre_emp_in_z1_r, s->pre_emp_b1) - mls(s->pre_emp_out_z1_r, 0x1eb8 >> 4);

	l = l << 4;
	r = r << 4;

	s->pre_emp_in_z1_l = *left;
	s->pre_emp_in_z1_r = *right;
	s->pre_emp_out_z1_l = l;
	s->pre_emp_out_z1_r = r;

	*left = l;
	*right = r;
}


__attribute__((always_inline)) inline void i_set_pwm_val_9_200(int32_t target_l, int32_t target_r, int32_t *output_l, int32_t *output_r, uint32_t *buf){
	int32_t pwm_val_l = target_l >> 22;
	int32_t pwm_val_r = target_r >> 22;
	*output_l = pwm_val_l << 22;
	*output_r = pwm_val_r << 22;
	*buf = ((pwm_val_r + 200) << 16) | (pwm_val_l + 200);
}

__attribute__((always_inline)) inline void i_set_pwm_val_9_200_mono(int32_t target_l, int32_t *output_l, uint32_t *buf){
	int32_t pwm_val_l = target_l >> 22;
	*output_l = pwm_val_l << 22;
	int32_t val = pwm_val_l + 200;
	*buf = (val << 16) | val;
}

__attribute__((always_inline)) inline void i_set_pwm_val_9_193(int32_t target_l, int32_t target_r, int32_t *output_l, int32_t *output_r, uint32_t *buf){
	int32_t pwm_val_l = target_l >> 22;
	int32_t pwm_val_r = target_r >> 22;
	*output_l = pwm_val_l << 22;
	*output_r = pwm_val_r << 22;
	*buf = ((pwm_val_r + 193) << 16) | (pwm_val_l + 193);
}

__attribute__((always_inline)) inline void i_set_pwm_val_9_193_mono(int32_t target_l, int32_t *output_l, uint32_t *buf){
	int32_t pwm_val_l = target_l >> 22;
	*output_l = pwm_val_l << 22;
	int32_t val = pwm_val_l + 193;
	*buf = (val << 16) | val;
}

__attribute__((always_inline)) inline void i_set_pwm_val_9_160(int32_t target_l, int32_t target_r, int32_t *output_l, int32_t *output_r, uint32_t *buf){
	int32_t pwm_val_l = target_l >> 22;
	int32_t pwm_val_r = target_r >> 22;
	*output_l = pwm_val_l << 22;
	*output_r = pwm_val_r << 22;
	*buf = ((pwm_val_r + 160) << 16) | (pwm_val_l + 160);
}

__attribute__((always_inline)) inline void i_set_pwm_val_9_160_mono(int32_t target_l, int32_t *output_l, uint32_t *buf){
	int32_t pwm_val_l = target_l >> 22;
	*output_l = pwm_val_l << 22;
	int32_t val = pwm_val_l + 160;
	*buf = (val << 16) | val;
}

__attribute__((always_inline)) inline void i_set_pwm_val_8_100(int32_t target_l, int32_t target_r, int32_t *output_l, int32_t *output_r, uint32_t *buf){
	int32_t pwm_val_l = target_l >> 23;
	int32_t pwm_val_r = target_r >> 23;
	*output_l = pwm_val_l << 23;
	*output_r = pwm_val_r << 23;
	*buf = ((pwm_val_r + 100) << 16) | (pwm_val_l + 100);
}

__attribute__((always_inline)) inline void i_inc_pwm_buf(int_loop_filter_state_t *s) {
	s->buf_index++;
	s->buf_index &= s->buf_mask;
}	


__attribute__((always_inline)) inline void calculate_i_pwm_sample_2_10_250_cheb(int32_t input_l, int32_t input_r, int_loop_filter_state_t *s, uint32_t *buf) {
	int32_t old_z2_l = s->z2_l;
	s->z2_l += s->z1_l - mlbs(s->output_l, 7, 0xcf);
	s->z1_l += mlbs((input_l - s->output_l), 8, 0xc6) - mlbs(old_z2_l, 12, 0xc8);
	int32_t old_z2_r = s->z2_r;
	s->z2_r += s->z1_r - mlbs(s->output_r, 7, 0xcf);
	s->z1_r += mlbs((input_r - s->output_r), 8, 0xc6) - mlbs(old_z2_r, 12, 0xc8);
	i_set_pwm_val_9_160(s->z2_l, s->z2_r, &s->output_l, &s->output_r,  buf);
}

__attribute__((always_inline)) inline void calculate_i_pwm_sample_2_10_250_simple(int32_t input_l, int32_t input_r, int_loop_filter_state_t *s, uint32_t *buf) {
	s->z2_l += s->z1_l - mlbs(s->output_l, 7, 0xcf);
	s->z1_l += mlbs((input_l - s->output_l), 8, 0xc6);
	s->z2_r += s->z1_r - mlbs(s->output_r, 7, 0xcf);
	s->z1_r += mlbs((input_r - s->output_r), 8, 0xc6);
	i_set_pwm_val_9_160(s->z2_l, s->z2_r, &s->output_l, &s->output_r,  buf);
}

__attribute__((always_inline)) inline void calculate_i_pwm_sample_2_10_250_simple_mono(int32_t input_l, int_loop_filter_state_t *s, uint32_t *buf) {
	s->z2_l += s->z1_l - mlbs(s->output_l, 7, 0xcf);
	s->z1_l += mlbs((input_l - s->output_l), 8, 0xc6);
	i_set_pwm_val_9_160_mono(s->z2_l, &s->output_l,  buf);
}

__attribute__((always_inline)) inline void calculate_i_pwm_sample_2_8_250_cheb(int32_t input_l, int32_t input_r, int_loop_filter_state_t *s, uint32_t *buf) {
	int32_t old_z2_l = s->z2_l;
	s->z2_l += s->z1_l - mlbs(s->output_l, 7, 0xd1);
	s->z1_l += mlbs((input_l - s->output_l), 8, 0xc3) - mlbs(old_z2_l, 11, 0x9b);
	int32_t old_z2_r = s->z2_r;
	s->z2_r += s->z1_r - mlbs(s->output_r, 7, 0xd1);
	s->z1_r += mlbs((input_r - s->output_r), 8, 0xc3) - mlbs(old_z2_r, 11, 0x9b);
	i_set_pwm_val_9_200(s->z2_l, s->z2_r, &s->output_l, &s->output_r,  buf);
}

__attribute__((always_inline)) inline void calculate_i_pwm_sample_2_8_250_simple(int32_t input_l, int32_t input_r, int_loop_filter_state_t *s, uint32_t *buf) {
	s->z2_l += s->z1_l - mlbs(s->output_l, 7, 0xd1);
	s->z1_l += mlbs((input_l - s->output_l), 8, 0xc3);
	s->z2_r += s->z1_r - mlbs(s->output_r, 7, 0xd1);
	s->z1_r += mlbs((input_r - s->output_r), 8, 0xc3);
	i_set_pwm_val_9_200(s->z2_l, s->z2_r, &s->output_l, &s->output_r,  buf);
}

__attribute__((always_inline)) inline void calculate_i_pwm_sample_2_8_250_simple_mono(int32_t input_l, int_loop_filter_state_t *s, uint32_t *buf) {
	s->z2_l += s->z1_l - mlbs(s->output_l, 7, 0xd1);
	s->z1_l += mlbs((input_l - s->output_l), 8, 0xc3);
	i_set_pwm_val_9_200_mono(s->z2_l, &s->output_l,  buf);
}

__attribute__((always_inline)) inline void calculate_i_pwm_sample_2_9_250_cheb(int32_t input_l, int32_t input_r, int_loop_filter_state_t *s, uint32_t *buf) {
	int32_t old_z2_l = s->z2_l;
	s->z2_l += s->z1_l - mlbs(s->output_l, 7, 0xd0);
	s->z1_l += mlbs((input_l - s->output_l), 8, 0xc5) - mlbs(old_z2_l, 12, 0xf6);
	int32_t old_z2_r = s->z2_r;
	s->z2_r += s->z1_r - mlbs(s->output_r, 7, 0xd0);
	s->z1_r += mlbs((input_r - s->output_r), 8, 0xc5) - mlbs(old_z2_r, 12, 0xf6);
	i_set_pwm_val_9_193(s->z2_l, s->z2_r, &s->output_l, &s->output_r,  buf);
}

__attribute__((always_inline)) inline void calculate_i_pwm_sample_2_9_250_simple(int32_t input_l, int32_t input_r, int_loop_filter_state_t *s, uint32_t *buf) {
	s->z2_l += s->z1_l - mlbs(s->output_l, 7, 0xd0);
	s->z1_l += mlbs((input_l - s->output_l), 8, 0xc5);
	s->z2_r += s->z1_r - mlbs(s->output_r, 7, 0xd0);
	s->z1_r += mlbs((input_r - s->output_r), 8, 0xc5);
	i_set_pwm_val_9_193(s->z2_l, s->z2_r, &s->output_l, &s->output_r,  buf);
}

__attribute__((always_inline)) inline void calculate_i_pwm_sample_2_9_250_simple_mono(int32_t input_l, int_loop_filter_state_t *s, uint32_t *buf) {
	s->z2_l += s->z1_l - mlbs(s->output_l, 7, 0xd0);
	s->z1_l += mlbs((input_l - s->output_l), 8, 0xc5);
	i_set_pwm_val_9_193_mono(s->z2_l, &s->output_l,  buf);
}

__attribute__((always_inline)) inline void calculate_i_pwm_sample_4_10_250_cheb(int32_t input_l, int32_t input_r, int_loop_filter_state_t *s, uint32_t *buf) {
	int32_t old_z4_l = s->z4_l;
	int32_t old_z2_l = s->z2_l;
	s->z4_l += s->z3_l - mlbs(s->output_l, 7, 0xec);
	s->z3_l += s->z2_l - mlbs(s->output_l, 7, 0xba) - mlbs(old_z4_l, 11, 0xa8);
	s->z2_l += s->z1_l - mlbs(s->output_l, 8, 0xa6);
	s->z1_l += mlbs((input_l - s->output_l), 11, 0xd2) - mls(old_z2_l, 0x03bb);
	int32_t old_z4_r = s->z4_r;
	int32_t old_z2_r = s->z2_r;
	s->z4_r += s->z3_r - mlbs(s->output_r, 7, 0xec);
	s->z3_r += s->z2_r - mlbs(s->output_r, 7, 0xba) - mlbs(old_z4_r, 11, 0xa8);
	s->z2_r += s->z1_r - mlbs(s->output_r, 8, 0xa6);
	s->z1_r += mlbs((input_r - s->output_r), 11, 0xd2) - mls(old_z2_r, 0x03bb);
	i_set_pwm_val_9_160(s->z4_l, s->z4_r, &s->output_l, &s->output_r,  buf);
}

__attribute__((always_inline)) inline void calculate_i_pwm_sample_4_16_250_cheb(int32_t input_l, int32_t input_r, int_loop_filter_state_t *s, uint32_t *buf) {
	int32_t old_z4_l = s->z4_l;
	int32_t old_z2_l = s->z2_l;
	s->z4_l += s->z3_l - mlbs(s->output_l, 7, 0xe6);
	s->z3_l += s->z2_l - mlbs(s->output_l, 7, 0xb7) - mlbs(old_z4_l, 12, 0x85);
	s->z2_l += s->z1_l - mlbs(s->output_l, 8, 0x9c);
	s->z1_l += mlbs((input_l - s->output_l), 11, 0xd3) - mls(old_z2_l, 0x0173);
	int32_t old_z4_r = s->z4_r;
	int32_t old_z2_r = s->z2_r;
	s->z4_r += s->z3_r - mlbs(s->output_r, 7, 0xe6);
	s->z3_r += s->z2_r - mlbs(s->output_r, 7, 0xb7) - mlbs(old_z4_r, 12, 0x85);
	s->z2_r += s->z1_r - mlbs(s->output_r, 8, 0x9c);
	s->z1_r += mlbs((input_r - s->output_r), 11, 0xd3) - mls(old_z2_r, 0x0173);
	i_set_pwm_val_8_100(s->z4_l, s->z4_r, &s->output_l, &s->output_r,  buf);
}

__attribute__((always_inline)) inline void calculate_i_pwm_sample_4_8_250_cheb(int32_t input_l, int32_t input_r, int_loop_filter_state_t *s, uint32_t *buf) {
	int32_t old_z4_l = s->z4_l;
	int32_t old_z2_l = s->z2_l;
	s->z4_l += s->z3_l - mlbs(s->output_l, 7, 0xf0);
	s->z3_l += s->z2_l - mlbs(s->output_l, 7, 0xbe) - mlbs(old_z4_l, 10, 0x81);
	s->z2_l += s->z1_l - mlbs(s->output_l, 8, 0xaf);
	s->z1_l += mlbs((input_l - s->output_l), 11, 0xce) - mlbs(old_z2_l, 13, 0xbb);
	int32_t old_z4_r = s->z4_r;
	int32_t old_z2_r = s->z2_r;
	s->z4_r += s->z3_r - mlbs(s->output_r, 7, 0xf0);
	s->z3_r += s->z2_r - mlbs(s->output_r, 7, 0xbe) - mlbs(old_z4_r, 10, 0x81);
	s->z2_r += s->z1_r - mlbs(s->output_r, 8, 0xaf);
	s->z1_r += mlbs((input_r - s->output_r), 11, 0xce) - mlbs(old_z2_r, 13, 0xbb);
	i_set_pwm_val_9_200(s->z4_l, s->z4_r, &s->output_l, &s->output_r,  buf);
}

__attribute__((always_inline)) inline void calculate_i_pwm_sample_4_9_250_cheb(int32_t input_l, int32_t input_r, int_loop_filter_state_t *s, uint32_t *buf) {
	int32_t old_z4_l = s->z4_l;
	int32_t old_z2_l = s->z2_l;
	s->z4_l += s->z3_l - mlbs(s->output_l, 7, 0xee);
	s->z3_l += s->z2_l - mlbs(s->output_l, 7, 0xbc) - mlbs(old_z4_l, 11, 0xce);
	s->z2_l += s->z1_l - mlbs(s->output_l, 8, 0xaa);
	s->z1_l += mlbs((input_l - s->output_l), 11, 0xd1) - mlbs(old_z2_l, 13, 0x93);
	int32_t old_z4_r = s->z4_r;
	int32_t old_z2_r = s->z2_r;
	s->z4_r += s->z3_r - mlbs(s->output_r, 7, 0xee);
	s->z3_r += s->z2_r - mlbs(s->output_r, 7, 0xbc) - mlbs(old_z4_r, 11, 0xce);
	s->z2_r += s->z1_r - mlbs(s->output_r, 8, 0xaa);
	s->z1_r += mlbs((input_r - s->output_r), 11, 0xd1) - mlbs(old_z2_r, 13, 0x93);
	i_set_pwm_val_9_193(s->z4_l, s->z4_r, &s->output_l, &s->output_r,  buf);
}

__attribute__((always_inline)) inline void calculate_i_pwm_sample_6_10_250_cheb(int32_t input_l, int32_t input_r, int_loop_filter_state_t *s, uint32_t *buf) {
	int32_t old_z6_l = s->z6_l;
	int32_t old_z4_l = s->z4_l;
	int32_t old_z2_l = s->z2_l;
	s->z6_l += s->z5_l - mlbs(s->output_l, 7, 0xf6);
	s->z5_l += s->z4_l - mlbs(s->output_l, 7, 0xd9) - mlbs(old_z6_l, 11, 0xb7);
	s->z4_l += s->z3_l - mlbs(s->output_l, 8, 0xf6);
	s->z3_l += s->z2_l - mlbs(s->output_l, 9, 0x96) - mlbs(old_z4_l, 12, 0xc8);
	s->z2_l += s->z1_l - mlbs(s->output_l, 11, 0x9f);
	s->z1_l += mls((input_l - s->output_l), 0x0182) - mls(old_z2_l, 0x01b7);
	int32_t old_z6_r = s->z6_r;
	int32_t old_z4_r = s->z4_r;
	int32_t old_z2_r = s->z2_r;
	s->z6_r += s->z5_r - mlbs(s->output_r, 7, 0xf6);
	s->z5_r += s->z4_r - mlbs(s->output_r, 7, 0xd9) - mlbs(old_z6_r, 11, 0xb7);
	s->z4_r += s->z3_r - mlbs(s->output_r, 8, 0xf6);
	s->z3_r += s->z2_r - mlbs(s->output_r, 9, 0x96) - mlbs(old_z4_r, 12, 0xc8);
	s->z2_r += s->z1_r - mlbs(s->output_r, 11, 0x9f);
	s->z1_r += mls((input_r - s->output_r), 0x0182) - mls(old_z2_r, 0x01b7);
	i_set_pwm_val_9_160(s->z6_l, s->z6_r, &s->output_l, &s->output_r,  buf);
}

__attribute__((always_inline)) inline void calculate_i_pwm_sample_6_16_250_cheb(int32_t input_l, int32_t input_r, int_loop_filter_state_t *s, uint32_t *buf) {
	int32_t old_z6_l = s->z6_l;
	int32_t old_z4_l = s->z4_l;
	int32_t old_z2_l = s->z2_l;
	s->z6_l += s->z5_l - mlbs(s->output_l, 7, 0xed);
	s->z5_l += s->z4_l - mlbs(s->output_l, 7, 0xce) - mlbs(old_z6_l, 12, 0x91);
	s->z4_l += s->z3_l - mlbs(s->output_l, 8, 0xdf);
	s->z3_l += s->z2_l - mlbs(s->output_l, 9, 0x8e) - mlbs(old_z4_l, 13, 0x9d);
	s->z2_l += s->z1_l - mlbs(s->output_l, 12, 0xfe);
	s->z1_l += mls((input_l - s->output_l), 0x0157) - mls(old_z2_l, 0x00aa);
	int32_t old_z6_r = s->z6_r;
	int32_t old_z4_r = s->z4_r;
	int32_t old_z2_r = s->z2_r;
	s->z6_r += s->z5_r - mlbs(s->output_r, 7, 0xed);
	s->z5_r += s->z4_r - mlbs(s->output_r, 7, 0xce) - mlbs(old_z6_r, 12, 0x91);
	s->z4_r += s->z3_r - mlbs(s->output_r, 8, 0xdf);
	s->z3_r += s->z2_r - mlbs(s->output_r, 9, 0x8e) - mlbs(old_z4_r, 13, 0x9d);
	s->z2_r += s->z1_r - mlbs(s->output_r, 12, 0xfe);
	s->z1_r += mls((input_r - s->output_r), 0x0157) - mls(old_z2_r, 0x00aa);
	i_set_pwm_val_8_100(s->z6_l, s->z6_r, &s->output_l, &s->output_r,  buf);
}

__attribute__((always_inline)) inline void calculate_i_pwm_sample_6_8_250_cheb(int32_t input_l, int32_t input_r, int_loop_filter_state_t *s, uint32_t *buf) {
	int32_t old_z6_l = s->z6_l;
	int32_t old_z4_l = s->z4_l;
	int32_t old_z2_l = s->z2_l;
	s->z6_l += s->z5_l - mlbs(s->output_l, 7, 0xfe);
	s->z5_l += s->z4_l - mlbs(s->output_l, 7, 0xe3) - mlbs(old_z6_l, 10, 0x8c);
	s->z4_l += s->z3_l - mlbs(s->output_l, 7, 0x86);
	s->z3_l += s->z2_l - mlbs(s->output_l, 9, 0x9b) - mlbs(old_z4_l, 11, 0x9b);
	s->z2_l += s->z1_l - mlbs(s->output_l, 11, 0xc0);
	s->z1_l += mls((input_l - s->output_l), 0x019d) - mls(old_z2_l, 0x02b3);
	int32_t old_z6_r = s->z6_r;
	int32_t old_z4_r = s->z4_r;
	int32_t old_z2_r = s->z2_r;
	s->z6_r += s->z5_r - mlbs(s->output_r, 7, 0xfe);
	s->z5_r += s->z4_r - mlbs(s->output_r, 7, 0xe3) - mlbs(old_z6_r, 10, 0x8c);
	s->z4_r += s->z3_r - mlbs(s->output_r, 7, 0x86);
	s->z3_r += s->z2_r - mlbs(s->output_r, 9, 0x9b) - mlbs(old_z4_r, 11, 0x9b);
	s->z2_r += s->z1_r - mlbs(s->output_r, 11, 0xc0);
	s->z1_r += mls((input_r - s->output_r), 0x019d) - mls(old_z2_r, 0x02b3);
	i_set_pwm_val_9_200(s->z6_l, s->z6_r, &s->output_l, &s->output_r,  buf);
}

__attribute__((always_inline)) inline void calculate_i_pwm_sample_6_9_250_cheb(int32_t input_l, int32_t input_r, int_loop_filter_state_t *s, uint32_t *buf) {
	int32_t old_z6_l = s->z6_l;
	int32_t old_z4_l = s->z4_l;
	int32_t old_z2_l = s->z2_l;
	s->z6_l += s->z5_l - mlbs(s->output_l, 7, 0xfa);
	s->z5_l += s->z4_l - mlbs(s->output_l, 7, 0xdd) - mlbs(old_z6_l, 11, 0xe0);
	s->z4_l += s->z3_l - mlbs(s->output_l, 8, 0xff);
	s->z3_l += s->z2_l - mlbs(s->output_l, 9, 0x98) - mlbs(old_z4_l, 12, 0xf6);
	s->z2_l += s->z1_l - mlbs(s->output_l, 11, 0xad);
	s->z1_l += mls((input_l - s->output_l), 0x018f) - mls(old_z2_l, 0x021f);
	int32_t old_z6_r = s->z6_r;
	int32_t old_z4_r = s->z4_r;
	int32_t old_z2_r = s->z2_r;
	s->z6_r += s->z5_r - mlbs(s->output_r, 7, 0xfa);
	s->z5_r += s->z4_r - mlbs(s->output_r, 7, 0xdd) - mlbs(old_z6_r, 11, 0xe0);
	s->z4_r += s->z3_r - mlbs(s->output_r, 8, 0xff);
	s->z3_r += s->z2_r - mlbs(s->output_r, 9, 0x98) - mlbs(old_z4_r, 12, 0xf6);
	s->z2_r += s->z1_r - mlbs(s->output_r, 11, 0xad);
	s->z1_r += mls((input_r - s->output_r), 0x018f) - mls(old_z2_r, 0x021f);
	i_set_pwm_val_9_193(s->z6_l, s->z6_r, &s->output_l, &s->output_r,  buf);
}
#endif
