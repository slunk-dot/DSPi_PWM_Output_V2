// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Stephen Dredge

#include "i_pwm_filters_priv.h"

__attribute__((section(".i_2_10_250_cheb_48000")))
void sigma_delta_i_2_10_250_cheb_48000(int_loop_filter_state_t *s, int32_t *left, int32_t *right, uint32_t sample_count) {
	int32_t left_val;
	int32_t right_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		right_val = *right;
		i_pre_emphasis_filter(&left_val, &right_val, s);
		i_inverse_sync_48000(&left_val, &right_val, s);
		left_val = mls(left_val, 0xa118);
		right_val = mls(left_val, 0xa118);
		left_val = left_val > 0x06a63b68 ? 0x06a63b68 : left_val < -0x06a63b68 ? -0x06a63b68 : left_val;
		right_val = right_val > 0x06a63b68 ? 0x06a63b68 : right_val < -0x06a63b68 ? -0x06a63b68 : right_val;
		left_val = left_val << 3;
		right_val = right_val << 3;
		#pragma GCC unroll 10
		for(int j = 0; j < 10; j++) {
			calculate_i_pwm_sample_2_10_250_cheb(left_val, right_val, s, &s->buf[s->buf_index]);
			i_inc_pwm_buf(s);
		}
		left++;
		right++;
	}
}


__attribute__((section(".i_2_10_250_cheb_96000")))
void sigma_delta_i_2_10_250_cheb_96000(int_loop_filter_state_t *s, int32_t *left, int32_t *right, uint32_t sample_count) {
	int32_t left_val;
	int32_t right_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		right_val = *right;
		i_pre_emphasis_filter(&left_val, &right_val, s);
		left_val = mls(left_val, 0x881d);
		right_val = mls(left_val, 0x881d);
		left_val = left_val > 0x06a63b68 ? 0x06a63b68 : left_val < -0x06a63b68 ? -0x06a63b68 : left_val;
		right_val = right_val > 0x06a63b68 ? 0x06a63b68 : right_val < -0x06a63b68 ? -0x06a63b68 : right_val;
		left_val = left_val << 3;
		right_val = right_val << 3;
		#pragma GCC unroll 5
		for(int j = 0; j < 5; j++) {
			calculate_i_pwm_sample_2_10_250_cheb(left_val, right_val, s, &s->buf[s->buf_index]);
			i_inc_pwm_buf(s);
		}
		left++;
		right++;
	}
}


__attribute__((section(".i_2_10_250_simple_48000")))
void sigma_delta_i_2_10_250_simple_48000(int_loop_filter_state_t *s, int32_t *left, int32_t *right, uint32_t sample_count) {
	int32_t left_val;
	int32_t right_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		right_val = *right;
		left_val = mls(left_val, 0x8000);
		right_val = mls(left_val, 0x8000);
		left_val = left_val > 0x06f74ab9 ? 0x06f74ab9 : left_val < -0x06f74ab9 ? -0x06f74ab9 : left_val;
		right_val = right_val > 0x06f74ab9 ? 0x06f74ab9 : right_val < -0x06f74ab9 ? -0x06f74ab9 : right_val;
		left_val = left_val << 3;
		right_val = right_val << 3;
		#pragma GCC unroll 10
		for(int j = 0; j < 10; j++) {
			calculate_i_pwm_sample_2_10_250_simple(left_val, right_val, s, &s->buf[s->buf_index]);
			i_inc_pwm_buf(s);
		}
		left++;
		right++;
	}
}


__attribute__((section(".i_2_10_250_simple_48000_mono")))
void sigma_delta_i_2_10_250_simple_48000_mono(int_loop_filter_state_t *s, int32_t *left, int32_t *right, uint32_t sample_count) {
	(void)right;
	int32_t left_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		left_val = mls(left_val, 0x8000);
		left_val = left_val > 0x06f74ab9 ? 0x06f74ab9 : left_val < -0x06f74ab9 ? -0x06f74ab9 : left_val;
		left_val = left_val << 3;
		#pragma GCC unroll 10
		for(int j = 0; j < 10; j++) {
			calculate_i_pwm_sample_2_10_250_simple_mono(left_val, s, &s->buf[s->buf_index]);
			i_inc_pwm_buf(s);
		}
		left++;
	}
}


__attribute__((section(".i_2_10_250_simple_96000")))
void sigma_delta_i_2_10_250_simple_96000(int_loop_filter_state_t *s, int32_t *left, int32_t *right, uint32_t sample_count) {
	int32_t left_val;
	int32_t right_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		right_val = *right;
		left_val = mls(left_val, 0x8000);
		right_val = mls(left_val, 0x8000);
		left_val = left_val > 0x06f74ab9 ? 0x06f74ab9 : left_val < -0x06f74ab9 ? -0x06f74ab9 : left_val;
		right_val = right_val > 0x06f74ab9 ? 0x06f74ab9 : right_val < -0x06f74ab9 ? -0x06f74ab9 : right_val;
		left_val = left_val << 3;
		right_val = right_val << 3;
		#pragma GCC unroll 5
		for(int j = 0; j < 5; j++) {
			calculate_i_pwm_sample_2_10_250_simple(left_val, right_val, s, &s->buf[s->buf_index]);
			i_inc_pwm_buf(s);
		}
		left++;
		right++;
	}
}


__attribute__((section(".i_2_10_250_simple_96000_mono")))
void sigma_delta_i_2_10_250_simple_96000_mono(int_loop_filter_state_t *s, int32_t *left, int32_t *right, uint32_t sample_count) {
	(void)right;
	int32_t left_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		left_val = mls(left_val, 0x8000);
		left_val = left_val > 0x06f74ab9 ? 0x06f74ab9 : left_val < -0x06f74ab9 ? -0x06f74ab9 : left_val;
		left_val = left_val << 3;
		#pragma GCC unroll 5
		for(int j = 0; j < 5; j++) {
			calculate_i_pwm_sample_2_10_250_simple_mono(left_val, s, &s->buf[s->buf_index]);
			i_inc_pwm_buf(s);
		}
		left++;
	}
}


__attribute__((section(".i_2_8_250_cheb_48000")))
void sigma_delta_i_2_8_250_cheb_48000(int_loop_filter_state_t *s, int32_t *left, int32_t *right, uint32_t sample_count) {
	int32_t left_val;
	int32_t right_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		right_val = *right;
		i_pre_emphasis_filter(&left_val, &right_val, s);
		i_inverse_sync_48000(&left_val, &right_val, s);
		left_val = mls(left_val, 0xd042);
		right_val = mls(left_val, 0xd042);
		left_val = left_val > 0x087a109c ? 0x087a109c : left_val < -0x087a109c ? -0x087a109c : left_val;
		right_val = right_val > 0x087a109c ? 0x087a109c : right_val < -0x087a109c ? -0x087a109c : right_val;
		left_val = left_val << 3;
		right_val = right_val << 3;
		#pragma GCC unroll 8
		for(int j = 0; j < 8; j++) {
			calculate_i_pwm_sample_2_8_250_cheb(left_val, right_val, s, &s->buf[s->buf_index]);
			i_inc_pwm_buf(s);
		}
		left++;
		right++;
	}
}


__attribute__((section(".i_2_8_250_cheb_96000")))
void sigma_delta_i_2_8_250_cheb_96000(int_loop_filter_state_t *s, int32_t *left, int32_t *right, uint32_t sample_count) {
	int32_t left_val;
	int32_t right_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		right_val = *right;
		i_pre_emphasis_filter(&left_val, &right_val, s);
		left_val = mls(left_val, 0xaff6);
		right_val = mls(left_val, 0xaff6);
		left_val = left_val > 0x087a109c ? 0x087a109c : left_val < -0x087a109c ? -0x087a109c : left_val;
		right_val = right_val > 0x087a109c ? 0x087a109c : right_val < -0x087a109c ? -0x087a109c : right_val;
		left_val = left_val << 3;
		right_val = right_val << 3;
		#pragma GCC unroll 4
		for(int j = 0; j < 4; j++) {
			calculate_i_pwm_sample_2_8_250_cheb(left_val, right_val, s, &s->buf[s->buf_index]);
			i_inc_pwm_buf(s);
		}
		left++;
		right++;
	}
}


__attribute__((section(".i_2_8_250_simple_48000")))
void sigma_delta_i_2_8_250_simple_48000(int_loop_filter_state_t *s, int32_t *left, int32_t *right, uint32_t sample_count) {
	int32_t left_val;
	int32_t right_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		right_val = *right;
		left_val = mls(left_val, 0xa000);
		right_val = mls(left_val, 0xa000);
		left_val = left_val > 0x092492bb ? 0x092492bb : left_val < -0x092492bb ? -0x092492bb : left_val;
		right_val = right_val > 0x092492bb ? 0x092492bb : right_val < -0x092492bb ? -0x092492bb : right_val;
		left_val = left_val << 3;
		right_val = right_val << 3;
		#pragma GCC unroll 8
		for(int j = 0; j < 8; j++) {
			calculate_i_pwm_sample_2_8_250_simple(left_val, right_val, s, &s->buf[s->buf_index]);
			i_inc_pwm_buf(s);
		}
		left++;
		right++;
	}
}


__attribute__((section(".i_2_8_250_simple_48000_mono")))
void sigma_delta_i_2_8_250_simple_48000_mono(int_loop_filter_state_t *s, int32_t *left, int32_t *right, uint32_t sample_count) {
	(void)right;
	int32_t left_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		left_val = mls(left_val, 0xa000);
		left_val = left_val > 0x092492bb ? 0x092492bb : left_val < -0x092492bb ? -0x092492bb : left_val;
		left_val = left_val << 3;
		#pragma GCC unroll 8
		for(int j = 0; j < 8; j++) {
			calculate_i_pwm_sample_2_8_250_simple_mono(left_val, s, &s->buf[s->buf_index]);
			i_inc_pwm_buf(s);
		}
		left++;
	}
}


__attribute__((section(".i_2_8_250_simple_96000")))
void sigma_delta_i_2_8_250_simple_96000(int_loop_filter_state_t *s, int32_t *left, int32_t *right, uint32_t sample_count) {
	int32_t left_val;
	int32_t right_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		right_val = *right;
		left_val = mls(left_val, 0xa000);
		right_val = mls(left_val, 0xa000);
		left_val = left_val > 0x092492bb ? 0x092492bb : left_val < -0x092492bb ? -0x092492bb : left_val;
		right_val = right_val > 0x092492bb ? 0x092492bb : right_val < -0x092492bb ? -0x092492bb : right_val;
		left_val = left_val << 3;
		right_val = right_val << 3;
		#pragma GCC unroll 4
		for(int j = 0; j < 4; j++) {
			calculate_i_pwm_sample_2_8_250_simple(left_val, right_val, s, &s->buf[s->buf_index]);
			i_inc_pwm_buf(s);
		}
		left++;
		right++;
	}
}


__attribute__((section(".i_2_8_250_simple_96000_mono")))
void sigma_delta_i_2_8_250_simple_96000_mono(int_loop_filter_state_t *s, int32_t *left, int32_t *right, uint32_t sample_count) {
	(void)right;
	int32_t left_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		left_val = mls(left_val, 0xa000);
		left_val = left_val > 0x092492bb ? 0x092492bb : left_val < -0x092492bb ? -0x092492bb : left_val;
		left_val = left_val << 3;
		#pragma GCC unroll 4
		for(int j = 0; j < 4; j++) {
			calculate_i_pwm_sample_2_8_250_simple_mono(left_val, s, &s->buf[s->buf_index]);
			i_inc_pwm_buf(s);
		}
		left++;
	}
}


__attribute__((section(".i_2_9_250_cheb_44100")))
void sigma_delta_i_2_9_250_cheb_44100(int_loop_filter_state_t *s, int32_t *left, int32_t *right, uint32_t sample_count) {
	int32_t left_val;
	int32_t right_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		right_val = *right;
		i_pre_emphasis_filter(&left_val, &right_val, s);
		i_inverse_sync_44100(&left_val, &right_val, s);
		left_val = mls(left_val, 0xc40f);
		right_val = mls(left_val, 0xc40f);
		left_val = left_val > 0x080d62be ? 0x080d62be : left_val < -0x080d62be ? -0x080d62be : left_val;
		right_val = right_val > 0x080d62be ? 0x080d62be : right_val < -0x080d62be ? -0x080d62be : right_val;
		left_val = left_val << 3;
		right_val = right_val << 3;
		#pragma GCC unroll 9
		for(int j = 0; j < 9; j++) {
			calculate_i_pwm_sample_2_9_250_cheb(left_val, right_val, s, &s->buf[s->buf_index]);
			i_inc_pwm_buf(s);
		}
		left++;
		right++;
	}
}


__attribute__((section(".i_2_9_250_simple_44100")))
void sigma_delta_i_2_9_250_simple_44100(int_loop_filter_state_t *s, int32_t *left, int32_t *right, uint32_t sample_count) {
	int32_t left_val;
	int32_t right_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		right_val = *right;
		left_val = mls(left_val, 0x9a00);
		right_val = mls(left_val, 0x9a00);
		left_val = left_val > 0x088e38a7 ? 0x088e38a7 : left_val < -0x088e38a7 ? -0x088e38a7 : left_val;
		right_val = right_val > 0x088e38a7 ? 0x088e38a7 : right_val < -0x088e38a7 ? -0x088e38a7 : right_val;
		left_val = left_val << 3;
		right_val = right_val << 3;
		#pragma GCC unroll 9
		for(int j = 0; j < 9; j++) {
			calculate_i_pwm_sample_2_9_250_simple(left_val, right_val, s, &s->buf[s->buf_index]);
			i_inc_pwm_buf(s);
		}
		left++;
		right++;
	}
}


__attribute__((section(".i_2_9_250_simple_44100_mono")))
void sigma_delta_i_2_9_250_simple_44100_mono(int_loop_filter_state_t *s, int32_t *left, int32_t *right, uint32_t sample_count) {
	(void)right;
	int32_t left_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		left_val = mls(left_val, 0x9a00);
		left_val = left_val > 0x088e38a7 ? 0x088e38a7 : left_val < -0x088e38a7 ? -0x088e38a7 : left_val;
		left_val = left_val << 3;
		#pragma GCC unroll 9
		for(int j = 0; j < 9; j++) {
			calculate_i_pwm_sample_2_9_250_simple_mono(left_val, s, &s->buf[s->buf_index]);
			i_inc_pwm_buf(s);
		}
		left++;
	}
}


__attribute__((section(".i_4_10_250_cheb_48000")))
void sigma_delta_i_4_10_250_cheb_48000(int_loop_filter_state_t *s, int32_t *left, int32_t *right, uint32_t sample_count) {
	int32_t left_val;
	int32_t right_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		right_val = *right;
		i_pre_emphasis_filter(&left_val, &right_val, s);
		i_inverse_sync_48000(&left_val, &right_val, s);
		left_val = mls(left_val, 0xe694);
		right_val = mls(left_val, 0xe694);
		left_val = left_val > 0x08e38865 ? 0x08e38865 : left_val < -0x08e38865 ? -0x08e38865 : left_val;
		right_val = right_val > 0x08e38865 ? 0x08e38865 : right_val < -0x08e38865 ? -0x08e38865 : right_val;
		left_val = left_val << 3;
		right_val = right_val << 3;
		#pragma GCC unroll 10
		for(int j = 0; j < 10; j++) {
			calculate_i_pwm_sample_4_10_250_cheb(left_val, right_val, s, &s->buf[s->buf_index]);
			i_inc_pwm_buf(s);
		}
		left++;
		right++;
	}
}


__attribute__((section(".i_4_10_250_cheb_96000")))
void sigma_delta_i_4_10_250_cheb_96000(int_loop_filter_state_t *s, int32_t *left, int32_t *right, uint32_t sample_count) {
	int32_t left_val;
	int32_t right_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		right_val = *right;
		i_pre_emphasis_filter(&left_val, &right_val, s);
		left_val = mls(left_val, 0xc2d1);
		right_val = mls(left_val, 0xc2d1);
		left_val = left_val > 0x08e38865 ? 0x08e38865 : left_val < -0x08e38865 ? -0x08e38865 : left_val;
		right_val = right_val > 0x08e38865 ? 0x08e38865 : right_val < -0x08e38865 ? -0x08e38865 : right_val;
		left_val = left_val << 3;
		right_val = right_val << 3;
		#pragma GCC unroll 5
		for(int j = 0; j < 5; j++) {
			calculate_i_pwm_sample_4_10_250_cheb(left_val, right_val, s, &s->buf[s->buf_index]);
			i_inc_pwm_buf(s);
		}
		left++;
		right++;
	}
}


__attribute__((section(".i_4_16_250_cheb_48000")))
void sigma_delta_i_4_16_250_cheb_48000(int_loop_filter_state_t *s, int32_t *left, int32_t *right, uint32_t sample_count) {
	int32_t left_val;
	int32_t right_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		right_val = *right;
		i_pre_emphasis_filter(&left_val, &right_val, s);
		i_inverse_sync_48000(&left_val, &right_val, s);
		left_val = mls(left_val, 0xcc99);
		right_val = mls(left_val, 0xcc99);
		left_val = left_val > 0x07ffffff ? 0x07ffffff : left_val < -0x07ffffff ? -0x07ffffff : left_val;
		right_val = right_val > 0x07ffffff ? 0x07ffffff : right_val < -0x07ffffff ? -0x07ffffff : right_val;
		left_val = left_val << 3;
		right_val = right_val << 3;
		#pragma GCC unroll 16
		for(int j = 0; j < 16; j++) {
			calculate_i_pwm_sample_4_16_250_cheb(left_val, right_val, s, &s->buf[s->buf_index]);
			i_inc_pwm_buf(s);
		}
		left++;
		right++;
	}
}


__attribute__((section(".i_4_16_250_cheb_96000")))
void sigma_delta_i_4_16_250_cheb_96000(int_loop_filter_state_t *s, int32_t *left, int32_t *right, uint32_t sample_count) {
	int32_t left_val;
	int32_t right_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		right_val = *right;
		i_pre_emphasis_filter(&left_val, &right_val, s);
		left_val = mls(left_val, 0xacde);
		right_val = mls(left_val, 0xacde);
		left_val = left_val > 0x07ffffff ? 0x07ffffff : left_val < -0x07ffffff ? -0x07ffffff : left_val;
		right_val = right_val > 0x07ffffff ? 0x07ffffff : right_val < -0x07ffffff ? -0x07ffffff : right_val;
		left_val = left_val << 3;
		right_val = right_val << 3;
		#pragma GCC unroll 8
		for(int j = 0; j < 8; j++) {
			calculate_i_pwm_sample_4_16_250_cheb(left_val, right_val, s, &s->buf[s->buf_index]);
			i_inc_pwm_buf(s);
		}
		left++;
		right++;
	}
}


__attribute__((section(".i_4_8_250_cheb_48000")))
void sigma_delta_i_4_8_250_cheb_48000(int_loop_filter_state_t *s, int32_t *left, int32_t *right, uint32_t sample_count) {
	int32_t left_val;
	int32_t right_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		right_val = *right;
		i_pre_emphasis_filter(&left_val, &right_val, s);
		i_inverse_sync_48000(&left_val, &right_val, s);
		left_val = mls(left_val, 0x814f);
		right_val = mls(left_val, 0x814f);
		left_val = left_val > 0x04ffffff ? 0x04ffffff : left_val < -0x04ffffff ? -0x04ffffff : left_val;
		right_val = right_val > 0x04ffffff ? 0x04ffffff : right_val < -0x04ffffff ? -0x04ffffff : right_val;
		left_val = left_val << 4;
		right_val = right_val << 4;
		#pragma GCC unroll 8
		for(int j = 0; j < 8; j++) {
			calculate_i_pwm_sample_4_8_250_cheb(left_val, right_val, s, &s->buf[s->buf_index]);
			i_inc_pwm_buf(s);
		}
		left++;
		right++;
	}
}


__attribute__((section(".i_4_8_250_cheb_96000")))
void sigma_delta_i_4_8_250_cheb_96000(int_loop_filter_state_t *s, int32_t *left, int32_t *right, uint32_t sample_count) {
	int32_t left_val;
	int32_t right_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		right_val = *right;
		i_pre_emphasis_filter(&left_val, &right_val, s);
		left_val = mls(left_val, 0xda83);
		right_val = mls(left_val, 0xda83);
		left_val = left_val > 0x09ffffff ? 0x09ffffff : left_val < -0x09ffffff ? -0x09ffffff : left_val;
		right_val = right_val > 0x09ffffff ? 0x09ffffff : right_val < -0x09ffffff ? -0x09ffffff : right_val;
		left_val = left_val << 3;
		right_val = right_val << 3;
		#pragma GCC unroll 4
		for(int j = 0; j < 4; j++) {
			calculate_i_pwm_sample_4_8_250_cheb(left_val, right_val, s, &s->buf[s->buf_index]);
			i_inc_pwm_buf(s);
		}
		left++;
		right++;
	}
}


__attribute__((section(".i_4_9_250_cheb_44100")))
void sigma_delta_i_4_9_250_cheb_44100(int_loop_filter_state_t *s, int32_t *left, int32_t *right, uint32_t sample_count) {
	int32_t left_val;
	int32_t right_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		right_val = *right;
		i_pre_emphasis_filter(&left_val, &right_val, s);
		i_inverse_sync_44100(&left_val, &right_val, s);
		left_val = mls(left_val, 0xe802);
		right_val = mls(left_val, 0xe802);
		left_val = left_val > 0x08fe21d8 ? 0x08fe21d8 : left_val < -0x08fe21d8 ? -0x08fe21d8 : left_val;
		right_val = right_val > 0x08fe21d8 ? 0x08fe21d8 : right_val < -0x08fe21d8 ? -0x08fe21d8 : right_val;
		left_val = left_val << 3;
		right_val = right_val << 3;
		#pragma GCC unroll 9
		for(int j = 0; j < 9; j++) {
			calculate_i_pwm_sample_4_9_250_cheb(left_val, right_val, s, &s->buf[s->buf_index]);
			i_inc_pwm_buf(s);
		}
		left++;
		right++;
	}
}


__attribute__((section(".i_6_10_250_cheb_48000")))
void sigma_delta_i_6_10_250_cheb_48000(int_loop_filter_state_t *s, int32_t *left, int32_t *right, uint32_t sample_count) {
	int32_t left_val;
	int32_t right_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		right_val = *right;
		i_pre_emphasis_filter(&left_val, &right_val, s);
		i_inverse_sync_48000(&left_val, &right_val, s);
		left_val = mls(left_val, 0x87a9);
		right_val = mls(left_val, 0x87a9);
		left_val = left_val > 0x04ec4ef7 ? 0x04ec4ef7 : left_val < -0x04ec4ef7 ? -0x04ec4ef7 : left_val;
		right_val = right_val > 0x04ec4ef7 ? 0x04ec4ef7 : right_val < -0x04ec4ef7 ? -0x04ec4ef7 : right_val;
		left_val = left_val << 4;
		right_val = right_val << 4;
		#pragma GCC unroll 10
		for(int j = 0; j < 10; j++) {
			calculate_i_pwm_sample_6_10_250_cheb(left_val, right_val, s, &s->buf[s->buf_index]);
			i_inc_pwm_buf(s);
		}
		left++;
		right++;
	}
}


__attribute__((section(".i_6_10_250_cheb_96000")))
void sigma_delta_i_6_10_250_cheb_96000(int_loop_filter_state_t *s, int32_t *left, int32_t *right, uint32_t sample_count) {
	int32_t left_val;
	int32_t right_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		right_val = *right;
		i_pre_emphasis_filter(&left_val, &right_val, s);
		left_val = mls(left_val, 0xe53f);
		right_val = mls(left_val, 0xe53f);
		left_val = left_val > 0x09d89df0 ? 0x09d89df0 : left_val < -0x09d89df0 ? -0x09d89df0 : left_val;
		right_val = right_val > 0x09d89df0 ? 0x09d89df0 : right_val < -0x09d89df0 ? -0x09d89df0 : right_val;
		left_val = left_val << 3;
		right_val = right_val << 3;
		#pragma GCC unroll 5
		for(int j = 0; j < 5; j++) {
			calculate_i_pwm_sample_6_10_250_cheb(left_val, right_val, s, &s->buf[s->buf_index]);
			i_inc_pwm_buf(s);
		}
		left++;
		right++;
	}
}


__attribute__((section(".i_6_16_250_cheb_48000")))
void sigma_delta_i_6_16_250_cheb_48000(int_loop_filter_state_t *s, int32_t *left, int32_t *right, uint32_t sample_count) {
	int32_t left_val;
	int32_t right_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		right_val = *right;
		i_pre_emphasis_filter(&left_val, &right_val, s);
		i_inverse_sync_48000(&left_val, &right_val, s);
		left_val = mls(left_val, 0xda65);
		right_val = mls(left_val, 0xda65);
		left_val = left_val > 0x083483ca ? 0x083483ca : left_val < -0x083483ca ? -0x083483ca : left_val;
		right_val = right_val > 0x083483ca ? 0x083483ca : right_val < -0x083483ca ? -0x083483ca : right_val;
		left_val = left_val << 3;
		right_val = right_val << 3;
		#pragma GCC unroll 16
		for(int j = 0; j < 16; j++) {
			calculate_i_pwm_sample_6_16_250_cheb(left_val, right_val, s, &s->buf[s->buf_index]);
			i_inc_pwm_buf(s);
		}
		left++;
		right++;
	}
}


__attribute__((section(".i_6_16_250_cheb_96000")))
void sigma_delta_i_6_16_250_cheb_96000(int_loop_filter_state_t *s, int32_t *left, int32_t *right, uint32_t sample_count) {
	int32_t left_val;
	int32_t right_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		right_val = *right;
		i_pre_emphasis_filter(&left_val, &right_val, s);
		left_val = mls(left_val, 0xb886);
		right_val = mls(left_val, 0xb886);
		left_val = left_val > 0x083483ca ? 0x083483ca : left_val < -0x083483ca ? -0x083483ca : left_val;
		right_val = right_val > 0x083483ca ? 0x083483ca : right_val < -0x083483ca ? -0x083483ca : right_val;
		left_val = left_val << 3;
		right_val = right_val << 3;
		#pragma GCC unroll 8
		for(int j = 0; j < 8; j++) {
			calculate_i_pwm_sample_6_16_250_cheb(left_val, right_val, s, &s->buf[s->buf_index]);
			i_inc_pwm_buf(s);
		}
		left++;
		right++;
	}
}


__attribute__((section(".i_6_8_250_cheb_48000")))
void sigma_delta_i_6_8_250_cheb_48000(int_loop_filter_state_t *s, int32_t *left, int32_t *right, uint32_t sample_count) {
	int32_t left_val;
	int32_t right_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		right_val = *right;
		i_pre_emphasis_filter(&left_val, &right_val, s);
		i_inverse_sync_48000(&left_val, &right_val, s);
		left_val = mls(left_val, 0xa5b5);
		right_val = mls(left_val, 0xa5b5);
		left_val = left_val > 0x05fb3742 ? 0x05fb3742 : left_val < -0x05fb3742 ? -0x05fb3742 : left_val;
		right_val = right_val > 0x05fb3742 ? 0x05fb3742 : right_val < -0x05fb3742 ? -0x05fb3742 : right_val;
		left_val = left_val << 4;
		right_val = right_val << 4;
		#pragma GCC unroll 8
		for(int j = 0; j < 8; j++) {
			calculate_i_pwm_sample_6_8_250_cheb(left_val, right_val, s, &s->buf[s->buf_index]);
			i_inc_pwm_buf(s);
		}
		left++;
		right++;
	}
}


__attribute__((section(".i_6_8_250_cheb_96000")))
void sigma_delta_i_6_8_250_cheb_96000(int_loop_filter_state_t *s, int32_t *left, int32_t *right, uint32_t sample_count) {
	int32_t left_val;
	int32_t right_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		right_val = *right;
		i_pre_emphasis_filter(&left_val, &right_val, s);
		left_val = mls(left_val, 0x8c02);
		right_val = mls(left_val, 0x8c02);
		left_val = left_val > 0x05fb3742 ? 0x05fb3742 : left_val < -0x05fb3742 ? -0x05fb3742 : left_val;
		right_val = right_val > 0x05fb3742 ? 0x05fb3742 : right_val < -0x05fb3742 ? -0x05fb3742 : right_val;
		left_val = left_val << 4;
		right_val = right_val << 4;
		#pragma GCC unroll 4
		for(int j = 0; j < 4; j++) {
			calculate_i_pwm_sample_6_8_250_cheb(left_val, right_val, s, &s->buf[s->buf_index]);
			i_inc_pwm_buf(s);
		}
		left++;
		right++;
	}
}


__attribute__((section(".i_6_9_250_cheb_44100")))
void sigma_delta_i_6_9_250_cheb_44100(int_loop_filter_state_t *s, int32_t *left, int32_t *right, uint32_t sample_count) {
	int32_t left_val;
	int32_t right_val;
	for(uint32_t i = 0; i < sample_count; i++) {
		left_val = *left;
		right_val = *right;
		i_pre_emphasis_filter(&left_val, &right_val, s);
		i_inverse_sync_44100(&left_val, &right_val, s);
		left_val = mls(left_val, 0x8d5a);
		right_val = mls(left_val, 0x8d5a);
		left_val = left_val > 0x052d2d44 ? 0x052d2d44 : left_val < -0x052d2d44 ? -0x052d2d44 : left_val;
		right_val = right_val > 0x052d2d44 ? 0x052d2d44 : right_val < -0x052d2d44 ? -0x052d2d44 : right_val;
		left_val = left_val << 4;
		right_val = right_val << 4;
		#pragma GCC unroll 9
		for(int j = 0; j < 9; j++) {
			calculate_i_pwm_sample_6_9_250_cheb(left_val, right_val, s, &s->buf[s->buf_index]);
			i_inc_pwm_buf(s);
		}
		left++;
		right++;
	}
}

