// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Stephen Dredge

#include <math.h>
#include "f_pwm_filters_priv.h"

__attribute__((section(".f_2_10_250_cheb_48000")))
void sigma_delta_f_2_10_250_cheb_48000(float_loop_filter_state_t *s, float *left, float *right, uint32_t sample_count) {
	float left_val;
	float right_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		right_val = *right;
		f_pre_emphasis_filter(&left_val, &right_val, s);
		f_inverse_sync_48000(&left_val, &right_val, s);
		left_val *=  1.063028f;
		right_val *= 1.063028f;
		left_val = fmaxf(-0.820513f, fminf(0.820513f, left_val));
		right_val = fmaxf(-0.820513f, fminf(0.820513f, right_val));
		#pragma GCC unroll 10
		for(int j = 0; j < 10; j++) {
			calculate_f_pwm_sample_2_10_250_cheb(left_val, right_val, s, &s->buf[s->buf_index]);
			f_inc_pwm_buf(s);
		}
		left++;
		right++;
	}
}


__attribute__((section(".f_2_10_250_cheb_96000")))
void sigma_delta_f_2_10_250_cheb_96000(float_loop_filter_state_t *s, float *left, float *right, uint32_t sample_count) {
	float left_val;
	float right_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		right_val = *right;
		f_pre_emphasis_filter(&left_val, &right_val, s);
		left_val *=  1.063028f;
		right_val *= 1.063028f;
		left_val = fmaxf(-0.820513f, fminf(0.820513f, left_val));
		right_val = fmaxf(-0.820513f, fminf(0.820513f, right_val));
		#pragma GCC unroll 5
		for(int j = 0; j < 5; j++) {
			calculate_f_pwm_sample_2_10_250_cheb(left_val, right_val, s, &s->buf[s->buf_index]);
			f_inc_pwm_buf(s);
		}
		left++;
		right++;
	}
}


__attribute__((section(".f_2_10_250_simple_48000")))
void sigma_delta_f_2_10_250_simple_48000(float_loop_filter_state_t *s, float *left, float *right, uint32_t sample_count) {
	float left_val;
	float right_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		right_val = *right;
		left_val *=  1.000022f;
		right_val *= 1.000022f;
		left_val = fmaxf(-0.876712f, fminf(0.876712f, left_val));
		right_val = fmaxf(-0.876712f, fminf(0.876712f, right_val));
		#pragma GCC unroll 10
		for(int j = 0; j < 10; j++) {
			calculate_f_pwm_sample_2_10_250_simple(left_val, right_val, s, &s->buf[s->buf_index]);
			f_inc_pwm_buf(s);
		}
		left++;
		right++;
	}
}


__attribute__((section(".f_2_10_250_simple_48000_mono")))
void sigma_delta_f_2_10_250_simple_48000_mono(float_loop_filter_state_t *s, float *left, float *right, uint32_t sample_count) {
	(void)right;
	float left_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		left_val *=  1.000022f;
		left_val = fmaxf(-0.876712f, fminf(0.876712f, left_val));
		#pragma GCC unroll 10
		for(int j = 0; j < 10; j++) {
			calculate_f_pwm_sample_2_10_250_simple_mono(left_val, s, &s->buf[s->buf_index]);
			f_inc_pwm_buf(s);
		}
		left++;
	}
}


__attribute__((section(".f_2_10_250_simple_96000")))
void sigma_delta_f_2_10_250_simple_96000(float_loop_filter_state_t *s, float *left, float *right, uint32_t sample_count) {
	float left_val;
	float right_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		right_val = *right;
		left_val *=  1.000022f;
		right_val *= 1.000022f;
		left_val = fmaxf(-0.876712f, fminf(0.876712f, left_val));
		right_val = fmaxf(-0.876712f, fminf(0.876712f, right_val));
		#pragma GCC unroll 5
		for(int j = 0; j < 5; j++) {
			calculate_f_pwm_sample_2_10_250_simple(left_val, right_val, s, &s->buf[s->buf_index]);
			f_inc_pwm_buf(s);
		}
		left++;
		right++;
	}
}


__attribute__((section(".f_2_10_250_simple_96000_mono")))
void sigma_delta_f_2_10_250_simple_96000_mono(float_loop_filter_state_t *s, float *left, float *right, uint32_t sample_count) {
	(void)right;
	float left_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		left_val *=  1.000022f;
		left_val = fmaxf(-0.876712f, fminf(0.876712f, left_val));
		#pragma GCC unroll 5
		for(int j = 0; j < 5; j++) {
			calculate_f_pwm_sample_2_10_250_simple_mono(left_val, s, &s->buf[s->buf_index]);
			f_inc_pwm_buf(s);
		}
		left++;
	}
}


__attribute__((section(".f_2_8_250_cheb_48000")))
void sigma_delta_f_2_8_250_cheb_48000(float_loop_filter_state_t *s, float *left, float *right, uint32_t sample_count) {
	float left_val;
	float right_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		right_val = *right;
		f_pre_emphasis_filter(&left_val, &right_val, s);
		f_inverse_sync_48000(&left_val, &right_val, s);
		left_val *=  1.099831f;
		right_val *= 1.099831f;
		left_val = fmaxf(-0.842105f, fminf(0.842105f, left_val));
		right_val = fmaxf(-0.842105f, fminf(0.842105f, right_val));
		#pragma GCC unroll 8
		for(int j = 0; j < 8; j++) {
			calculate_f_pwm_sample_2_8_250_cheb(left_val, right_val, s, &s->buf[s->buf_index]);
			f_inc_pwm_buf(s);
		}
		left++;
		right++;
	}
}


__attribute__((section(".f_2_8_250_cheb_96000")))
void sigma_delta_f_2_8_250_cheb_96000(float_loop_filter_state_t *s, float *left, float *right, uint32_t sample_count) {
	float left_val;
	float right_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		right_val = *right;
		f_pre_emphasis_filter(&left_val, &right_val, s);
		left_val *=  1.099831f;
		right_val *= 1.099831f;
		left_val = fmaxf(-0.842105f, fminf(0.842105f, left_val));
		right_val = fmaxf(-0.842105f, fminf(0.842105f, right_val));
		#pragma GCC unroll 4
		for(int j = 0; j < 4; j++) {
			calculate_f_pwm_sample_2_8_250_cheb(left_val, right_val, s, &s->buf[s->buf_index]);
			f_inc_pwm_buf(s);
		}
		left++;
		right++;
	}
}


__attribute__((section(".f_2_8_250_simple_48000")))
void sigma_delta_f_2_8_250_simple_48000(float_loop_filter_state_t *s, float *left, float *right, uint32_t sample_count) {
	float left_val;
	float right_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		right_val = *right;
		left_val *=  1.000023f;
		right_val *= 1.000023f;
		left_val = fmaxf(-0.909091f, fminf(0.909091f, left_val));
		right_val = fmaxf(-0.909091f, fminf(0.909091f, right_val));
		#pragma GCC unroll 8
		for(int j = 0; j < 8; j++) {
			calculate_f_pwm_sample_2_8_250_simple(left_val, right_val, s, &s->buf[s->buf_index]);
			f_inc_pwm_buf(s);
		}
		left++;
		right++;
	}
}


__attribute__((section(".f_2_8_250_simple_48000_mono")))
void sigma_delta_f_2_8_250_simple_48000_mono(float_loop_filter_state_t *s, float *left, float *right, uint32_t sample_count) {
	(void)right;
	float left_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		left_val *=  1.000023f;
		left_val = fmaxf(-0.909091f, fminf(0.909091f, left_val));
		#pragma GCC unroll 8
		for(int j = 0; j < 8; j++) {
			calculate_f_pwm_sample_2_8_250_simple_mono(left_val, s, &s->buf[s->buf_index]);
			f_inc_pwm_buf(s);
		}
		left++;
	}
}


__attribute__((section(".f_2_8_250_simple_96000")))
void sigma_delta_f_2_8_250_simple_96000(float_loop_filter_state_t *s, float *left, float *right, uint32_t sample_count) {
	float left_val;
	float right_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		right_val = *right;
		left_val *=  1.000023f;
		right_val *= 1.000023f;
		left_val = fmaxf(-0.909091f, fminf(0.909091f, left_val));
		right_val = fmaxf(-0.909091f, fminf(0.909091f, right_val));
		#pragma GCC unroll 4
		for(int j = 0; j < 4; j++) {
			calculate_f_pwm_sample_2_8_250_simple(left_val, right_val, s, &s->buf[s->buf_index]);
			f_inc_pwm_buf(s);
		}
		left++;
		right++;
	}
}


__attribute__((section(".f_2_8_250_simple_96000_mono")))
void sigma_delta_f_2_8_250_simple_96000_mono(float_loop_filter_state_t *s, float *left, float *right, uint32_t sample_count) {
	(void)right;
	float left_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		left_val *=  1.000023f;
		left_val = fmaxf(-0.909091f, fminf(0.909091f, left_val));
		#pragma GCC unroll 4
		for(int j = 0; j < 4; j++) {
			calculate_f_pwm_sample_2_8_250_simple_mono(left_val, s, &s->buf[s->buf_index]);
			f_inc_pwm_buf(s);
		}
		left++;
	}
}


__attribute__((section(".f_2_9_250_cheb_44100")))
void sigma_delta_f_2_9_250_cheb_44100(float_loop_filter_state_t *s, float *left, float *right, uint32_t sample_count) {
	float left_val;
	float right_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		right_val = *right;
		f_pre_emphasis_filter(&left_val, &right_val, s);
		f_inverse_sync_44100(&left_val, &right_val, s);
		left_val *=  1.078262f;
		right_val *= 1.078262f;
		left_val = fmaxf(-0.836957f, fminf(0.836957f, left_val));
		right_val = fmaxf(-0.836957f, fminf(0.836957f, right_val));
		#pragma GCC unroll 9
		for(int j = 0; j < 9; j++) {
			calculate_f_pwm_sample_2_9_250_cheb(left_val, right_val, s, &s->buf[s->buf_index]);
			f_inc_pwm_buf(s);
		}
		left++;
		right++;
	}
}


__attribute__((section(".f_2_9_250_simple_44100")))
void sigma_delta_f_2_9_250_simple_44100(float_loop_filter_state_t *s, float *left, float *right, uint32_t sample_count) {
	float left_val;
	float right_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		right_val = *right;
		left_val *=  1.000023f;
		right_val *= 1.000023f;
		left_val = fmaxf(-0.500000f, fminf(0.500000f, left_val));
		right_val = fmaxf(-0.500000f, fminf(0.500000f, right_val));
		#pragma GCC unroll 9
		for(int j = 0; j < 9; j++) {
			calculate_f_pwm_sample_2_9_250_simple(left_val, right_val, s, &s->buf[s->buf_index]);
			f_inc_pwm_buf(s);
		}
		left++;
		right++;
	}
}


__attribute__((section(".f_2_9_250_simple_44100_mono")))
void sigma_delta_f_2_9_250_simple_44100_mono(float_loop_filter_state_t *s, float *left, float *right, uint32_t sample_count) {
	(void)right;
	float left_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		left_val *=  1.000023f;
		left_val = fmaxf(-0.500000f, fminf(0.500000f, left_val));
		#pragma GCC unroll 9
		for(int j = 0; j < 9; j++) {
			calculate_f_pwm_sample_2_9_250_simple_mono(left_val, s, &s->buf[s->buf_index]);
			f_inc_pwm_buf(s);
		}
		left++;
	}
}


__attribute__((section(".f_4_10_250_cheb_48000")))
void sigma_delta_f_4_10_250_cheb_48000(float_loop_filter_state_t *s, float *left, float *right, uint32_t sample_count) {
	float left_val;
	float right_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		right_val = *right;
		f_pre_emphasis_filter(&left_val, &right_val, s);
		f_inverse_sync_48000(&left_val, &right_val, s);
		left_val *=  1.219210f;
		right_val *= 1.219210f;
		left_val = fmaxf(-0.888889f, fminf(0.888889f, left_val));
		right_val = fmaxf(-0.888889f, fminf(0.888889f, right_val));
		#pragma GCC unroll 10
		for(int j = 0; j < 10; j++) {
			calculate_f_pwm_sample_4_10_250_cheb(left_val, right_val, s, &s->buf[s->buf_index]);
			f_inc_pwm_buf(s);
		}
		left++;
		right++;
	}
}


__attribute__((section(".f_4_10_250_cheb_96000")))
void sigma_delta_f_4_10_250_cheb_96000(float_loop_filter_state_t *s, float *left, float *right, uint32_t sample_count) {
	float left_val;
	float right_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		right_val = *right;
		f_pre_emphasis_filter(&left_val, &right_val, s);
		left_val *=  1.219210f;
		right_val *= 1.219210f;
		left_val = fmaxf(-0.888889f, fminf(0.888889f, left_val));
		right_val = fmaxf(-0.888889f, fminf(0.888889f, right_val));
		#pragma GCC unroll 5
		for(int j = 0; j < 5; j++) {
			calculate_f_pwm_sample_4_10_250_cheb(left_val, right_val, s, &s->buf[s->buf_index]);
			f_inc_pwm_buf(s);
		}
		left++;
		right++;
	}
}


__attribute__((section(".f_4_16_250_cheb_48000")))
void sigma_delta_f_4_16_250_cheb_48000(float_loop_filter_state_t *s, float *left, float *right, uint32_t sample_count) {
	float left_val;
	float right_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		right_val = *right;
		f_pre_emphasis_filter(&left_val, &right_val, s);
		f_inverse_sync_48000(&left_val, &right_val, s);
		left_val *=  1.080434f;
		right_val *= 1.080434f;
		left_val = fmaxf(-0.784314f, fminf(0.784314f, left_val));
		right_val = fmaxf(-0.784314f, fminf(0.784314f, right_val));
		#pragma GCC unroll 16
		for(int j = 0; j < 16; j++) {
			calculate_f_pwm_sample_4_16_250_cheb(left_val, right_val, s, &s->buf[s->buf_index]);
			f_inc_pwm_buf(s);
		}
		left++;
		right++;
	}
}


__attribute__((section(".f_4_16_250_cheb_96000")))
void sigma_delta_f_4_16_250_cheb_96000(float_loop_filter_state_t *s, float *left, float *right, uint32_t sample_count) {
	float left_val;
	float right_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		right_val = *right;
		f_pre_emphasis_filter(&left_val, &right_val, s);
		left_val *=  1.080434f;
		right_val *= 1.080434f;
		left_val = fmaxf(-0.784314f, fminf(0.784314f, left_val));
		right_val = fmaxf(-0.784314f, fminf(0.784314f, right_val));
		#pragma GCC unroll 8
		for(int j = 0; j < 8; j++) {
			calculate_f_pwm_sample_4_16_250_cheb(left_val, right_val, s, &s->buf[s->buf_index]);
			f_inc_pwm_buf(s);
		}
		left++;
		right++;
	}
}


__attribute__((section(".f_4_8_250_cheb_48000")))
void sigma_delta_f_4_8_250_cheb_48000(float_loop_filter_state_t *s, float *left, float *right, uint32_t sample_count) {
	float left_val;
	float right_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		right_val = *right;
		f_pre_emphasis_filter(&left_val, &right_val, s);
		f_inverse_sync_48000(&left_val, &right_val, s);
		left_val *=  1.365624f;
		right_val *= 1.365624f;
		left_val = fmaxf(-0.987654f, fminf(0.987654f, left_val));
		right_val = fmaxf(-0.987654f, fminf(0.987654f, right_val));
		#pragma GCC unroll 8
		for(int j = 0; j < 8; j++) {
			calculate_f_pwm_sample_4_8_250_cheb(left_val, right_val, s, &s->buf[s->buf_index]);
			f_inc_pwm_buf(s);
		}
		left++;
		right++;
	}
}


__attribute__((section(".f_4_8_250_cheb_96000")))
void sigma_delta_f_4_8_250_cheb_96000(float_loop_filter_state_t *s, float *left, float *right, uint32_t sample_count) {
	float left_val;
	float right_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		right_val = *right;
		f_pre_emphasis_filter(&left_val, &right_val, s);
		left_val *=  1.365624f;
		right_val *= 1.365624f;
		left_val = fmaxf(-0.987654f, fminf(0.987654f, left_val));
		right_val = fmaxf(-0.987654f, fminf(0.987654f, right_val));
		#pragma GCC unroll 4
		for(int j = 0; j < 4; j++) {
			calculate_f_pwm_sample_4_8_250_cheb(left_val, right_val, s, &s->buf[s->buf_index]);
			f_inc_pwm_buf(s);
		}
		left++;
		right++;
	}
}


__attribute__((section(".f_4_9_250_cheb_44100")))
void sigma_delta_f_4_9_250_cheb_44100(float_loop_filter_state_t *s, float *left, float *right, uint32_t sample_count) {
	float left_val;
	float right_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		right_val = *right;
		f_pre_emphasis_filter(&left_val, &right_val, s);
		f_inverse_sync_44100(&left_val, &right_val, s);
		left_val *=  1.277857f;
		right_val *= 1.277857f;
		left_val = fmaxf(-0.927710f, fminf(0.927710f, left_val));
		right_val = fmaxf(-0.927710f, fminf(0.927710f, right_val));
		#pragma GCC unroll 9
		for(int j = 0; j < 9; j++) {
			calculate_f_pwm_sample_4_9_250_cheb(left_val, right_val, s, &s->buf[s->buf_index]);
			f_inc_pwm_buf(s);
		}
		left++;
		right++;
	}
}


__attribute__((section(".f_6_10_250_cheb_48000")))
void sigma_delta_f_6_10_250_cheb_48000(float_loop_filter_state_t *s, float *left, float *right, uint32_t sample_count) {
	float left_val;
	float right_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		right_val = *right;
		f_pre_emphasis_filter(&left_val, &right_val, s);
		f_inverse_sync_48000(&left_val, &right_val, s);
		left_val *=  1.432455f;
		right_val *= 1.432455f;
		left_val = fmaxf(-1.000000f, fminf(1.000000f, left_val));
		right_val = fmaxf(-1.000000f, fminf(1.000000f, right_val));
		#pragma GCC unroll 10
		for(int j = 0; j < 10; j++) {
			calculate_f_pwm_sample_6_10_250_cheb(left_val, right_val, s, &s->buf[s->buf_index]);
			f_inc_pwm_buf(s);
		}
		left++;
		right++;
	}
}


__attribute__((section(".f_6_10_250_cheb_96000")))
void sigma_delta_f_6_10_250_cheb_96000(float_loop_filter_state_t *s, float *left, float *right, uint32_t sample_count) {
	float left_val;
	float right_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		right_val = *right;
		f_pre_emphasis_filter(&left_val, &right_val, s);
		left_val *=  1.432455f;
		right_val *= 1.432455f;
		left_val = fmaxf(-1.000000f, fminf(1.000000f, left_val));
		right_val = fmaxf(-1.000000f, fminf(1.000000f, right_val));
		#pragma GCC unroll 5
		for(int j = 0; j < 5; j++) {
			calculate_f_pwm_sample_6_10_250_cheb(left_val, right_val, s, &s->buf[s->buf_index]);
			f_inc_pwm_buf(s);
		}
		left++;
		right++;
	}
}


__attribute__((section(".f_6_16_250_cheb_48000")))
void sigma_delta_f_6_16_250_cheb_48000(float_loop_filter_state_t *s, float *left, float *right, uint32_t sample_count) {
	float left_val;
	float right_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		right_val = *right;
		f_pre_emphasis_filter(&left_val, &right_val, s);
		f_inverse_sync_48000(&left_val, &right_val, s);
		left_val *=  1.153986f;
		right_val *= 1.153986f;
		left_val = fmaxf(-0.816327f, fminf(0.816327f, left_val));
		right_val = fmaxf(-0.816327f, fminf(0.816327f, right_val));
		#pragma GCC unroll 16
		for(int j = 0; j < 16; j++) {
			calculate_f_pwm_sample_6_16_250_cheb(left_val, right_val, s, &s->buf[s->buf_index]);
			f_inc_pwm_buf(s);
		}
		left++;
		right++;
	}
}


__attribute__((section(".f_6_16_250_cheb_96000")))
void sigma_delta_f_6_16_250_cheb_96000(float_loop_filter_state_t *s, float *left, float *right, uint32_t sample_count) {
	float left_val;
	float right_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		right_val = *right;
		f_pre_emphasis_filter(&left_val, &right_val, s);
		left_val *=  1.153986f;
		right_val *= 1.153986f;
		left_val = fmaxf(-0.816327f, fminf(0.816327f, left_val));
		right_val = fmaxf(-0.816327f, fminf(0.816327f, right_val));
		#pragma GCC unroll 8
		for(int j = 0; j < 8; j++) {
			calculate_f_pwm_sample_6_16_250_cheb(left_val, right_val, s, &s->buf[s->buf_index]);
			f_inc_pwm_buf(s);
		}
		left++;
		right++;
	}
}


__attribute__((section(".f_6_8_250_cheb_48000")))
void sigma_delta_f_6_8_250_cheb_48000(float_loop_filter_state_t *s, float *left, float *right, uint32_t sample_count) {
	float left_val;
	float right_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		right_val = *right;
		f_pre_emphasis_filter(&left_val, &right_val, s);
		f_inverse_sync_48000(&left_val, &right_val, s);
		left_val *=  1.751586f;
		right_val *= 1.751586f;
		left_val = fmaxf(-1.194030f, fminf(1.194030f, left_val));
		right_val = fmaxf(-1.194030f, fminf(1.194030f, right_val));
		#pragma GCC unroll 8
		for(int j = 0; j < 8; j++) {
			calculate_f_pwm_sample_6_8_250_cheb(left_val, right_val, s, &s->buf[s->buf_index]);
			f_inc_pwm_buf(s);
		}
		left++;
		right++;
	}
}


__attribute__((section(".f_6_8_250_cheb_96000")))
void sigma_delta_f_6_8_250_cheb_96000(float_loop_filter_state_t *s, float *left, float *right, uint32_t sample_count) {
	float left_val;
	float right_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		right_val = *right;
		f_pre_emphasis_filter(&left_val, &right_val, s);
		left_val *=  1.751586f;
		right_val *= 1.751586f;
		left_val = fmaxf(-1.194030f, fminf(1.194030f, left_val));
		right_val = fmaxf(-1.194030f, fminf(1.194030f, right_val));
		#pragma GCC unroll 4
		for(int j = 0; j < 4; j++) {
			calculate_f_pwm_sample_6_8_250_cheb(left_val, right_val, s, &s->buf[s->buf_index]);
			f_inc_pwm_buf(s);
		}
		left++;
		right++;
	}
}


__attribute__((section(".f_6_9_250_cheb_44100")))
void sigma_delta_f_6_9_250_cheb_44100(float_loop_filter_state_t *s, float *left, float *right, uint32_t sample_count) {
	float left_val;
	float right_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		right_val = *right;
		f_pre_emphasis_filter(&left_val, &right_val, s);
		f_inverse_sync_44100(&left_val, &right_val, s);
		left_val *=  1.556658f;
		right_val *= 1.556658f;
		left_val = fmaxf(-1.069444f, fminf(1.069444f, left_val));
		right_val = fmaxf(-1.069444f, fminf(1.069444f, right_val));
		#pragma GCC unroll 9
		for(int j = 0; j < 9; j++) {
			calculate_f_pwm_sample_6_9_250_cheb(left_val, right_val, s, &s->buf[s->buf_index]);
			f_inc_pwm_buf(s);
		}
		left++;
		right++;
	}
}

