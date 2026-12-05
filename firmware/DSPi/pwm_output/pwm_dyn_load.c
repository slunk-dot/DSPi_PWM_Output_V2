#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "hardware/sync.h"
#include "pwm_dyn_load.h"
#include "dspi_log.h"
#include <stdio.h>

#define PWM_DYN_SLOTS 4



static int32_t sigma_delta_func_num = (29 * 2) - 8;


extern char __i_2_10_250_cheb_48000_start, __i_2_10_250_cheb_48000_end;
extern char __f_2_10_250_cheb_48000_start, __f_2_10_250_cheb_48000_end;
extern char __i_2_10_250_cheb_96000_start, __i_2_10_250_cheb_96000_end;
extern char __f_2_10_250_cheb_96000_start, __f_2_10_250_cheb_96000_end;
extern char __i_2_10_250_simple_48000_start, __i_2_10_250_simple_48000_end;
extern char __f_2_10_250_simple_48000_start, __f_2_10_250_simple_48000_end;
extern char __i_2_10_250_simple_48000_mono_start, __i_2_10_250_simple_48000_mono_end;
extern char __f_2_10_250_simple_48000_mono_start, __f_2_10_250_simple_48000_mono_end;
extern char __i_2_10_250_simple_96000_start, __i_2_10_250_simple_96000_end;
extern char __f_2_10_250_simple_96000_start, __f_2_10_250_simple_96000_end;
extern char __i_2_10_250_simple_96000_mono_start, __i_2_10_250_simple_96000_mono_end;
extern char __f_2_10_250_simple_96000_mono_start, __f_2_10_250_simple_96000_mono_end;
extern char __i_2_8_250_cheb_48000_start, __i_2_8_250_cheb_48000_end;
extern char __f_2_8_250_cheb_48000_start, __f_2_8_250_cheb_48000_end;
extern char __i_2_8_250_cheb_96000_start, __i_2_8_250_cheb_96000_end;
extern char __f_2_8_250_cheb_96000_start, __f_2_8_250_cheb_96000_end;
extern char __i_2_8_250_simple_48000_start, __i_2_8_250_simple_48000_end;
extern char __f_2_8_250_simple_48000_start, __f_2_8_250_simple_48000_end;
extern char __i_2_8_250_simple_48000_mono_start, __i_2_8_250_simple_48000_mono_end;
extern char __f_2_8_250_simple_48000_mono_start, __f_2_8_250_simple_48000_mono_end;
extern char __i_2_8_250_simple_96000_start, __i_2_8_250_simple_96000_end;
extern char __f_2_8_250_simple_96000_start, __f_2_8_250_simple_96000_end;
extern char __i_2_8_250_simple_96000_mono_start, __i_2_8_250_simple_96000_mono_end;
extern char __f_2_8_250_simple_96000_mono_start, __f_2_8_250_simple_96000_mono_end;
extern char __i_2_9_250_cheb_44100_start, __i_2_9_250_cheb_44100_end;
extern char __f_2_9_250_cheb_44100_start, __f_2_9_250_cheb_44100_end;
extern char __i_2_9_250_simple_44100_start, __i_2_9_250_simple_44100_end;
extern char __f_2_9_250_simple_44100_start, __f_2_9_250_simple_44100_end;
extern char __i_2_9_250_simple_44100_mono_start, __i_2_9_250_simple_44100_mono_end;
extern char __f_2_9_250_simple_44100_mono_start, __f_2_9_250_simple_44100_mono_end;
extern char __i_4_10_250_cheb_48000_start, __i_4_10_250_cheb_48000_end;
extern char __f_4_10_250_cheb_48000_start, __f_4_10_250_cheb_48000_end;
extern char __i_4_10_250_cheb_96000_start, __i_4_10_250_cheb_96000_end;
extern char __f_4_10_250_cheb_96000_start, __f_4_10_250_cheb_96000_end;
extern char __i_4_16_250_cheb_48000_start, __i_4_16_250_cheb_48000_end;
extern char __f_4_16_250_cheb_48000_start, __f_4_16_250_cheb_48000_end;
extern char __i_4_16_250_cheb_96000_start, __i_4_16_250_cheb_96000_end;
extern char __f_4_16_250_cheb_96000_start, __f_4_16_250_cheb_96000_end;
extern char __i_4_8_250_cheb_48000_start, __i_4_8_250_cheb_48000_end;
extern char __f_4_8_250_cheb_48000_start, __f_4_8_250_cheb_48000_end;
extern char __i_4_8_250_cheb_96000_start, __i_4_8_250_cheb_96000_end;
extern char __f_4_8_250_cheb_96000_start, __f_4_8_250_cheb_96000_end;
extern char __i_4_9_250_cheb_44100_start, __i_4_9_250_cheb_44100_end;
extern char __f_4_9_250_cheb_44100_start, __f_4_9_250_cheb_44100_end;
extern char __i_6_10_250_cheb_48000_start, __i_6_10_250_cheb_48000_end;
extern char __f_6_10_250_cheb_48000_start, __f_6_10_250_cheb_48000_end;
extern char __i_6_10_250_cheb_96000_start, __i_6_10_250_cheb_96000_end;
extern char __f_6_10_250_cheb_96000_start, __f_6_10_250_cheb_96000_end;
extern char __i_6_16_250_cheb_48000_start, __i_6_16_250_cheb_48000_end;
extern char __f_6_16_250_cheb_48000_start, __f_6_16_250_cheb_48000_end;
extern char __i_6_16_250_cheb_96000_start, __i_6_16_250_cheb_96000_end;
extern char __f_6_16_250_cheb_96000_start, __f_6_16_250_cheb_96000_end;
extern char __i_6_8_250_cheb_48000_start, __i_6_8_250_cheb_48000_end;
extern char __f_6_8_250_cheb_48000_start, __f_6_8_250_cheb_48000_end;
extern char __i_6_8_250_cheb_96000_start, __i_6_8_250_cheb_96000_end;
extern char __f_6_8_250_cheb_96000_start, __f_6_8_250_cheb_96000_end;
extern char __i_6_9_250_cheb_44100_start, __i_6_9_250_cheb_44100_end;
extern char __f_6_9_250_cheb_44100_start, __f_6_9_250_cheb_44100_end;

const struct pwm_dyn_load_func pwm_dyn_load_funcs[] = {
	{.id = 1, .name = "2_10_250_cheb_48000", .type = 0, .sample_rate = 48000, .rank = 3, .os = 10, .is_sub = 0, .is_mono = 0, .start = &__f_2_10_250_cheb_48000_start, .end = &__f_2_10_250_cheb_48000_end},
	{.id = 2, .name = "2_10_250_cheb_48000", .type = 1, .sample_rate = 48000, .rank = 3, .os = 10, .is_sub = 0, .is_mono = 0, .start = &__i_2_10_250_cheb_48000_start, .end = &__i_2_10_250_cheb_48000_end},
	{.id = 3, .name = "2_10_250_cheb_96000", .type = 0, .sample_rate = 96000, .rank = 3, .os = 10, .is_sub = 0, .is_mono = 0, .start = &__f_2_10_250_cheb_96000_start, .end = &__f_2_10_250_cheb_96000_end},
	{.id = 4, .name = "2_10_250_cheb_96000", .type = 1, .sample_rate = 96000, .rank = 3, .os = 10, .is_sub = 0, .is_mono = 0, .start = &__i_2_10_250_cheb_96000_start, .end = &__i_2_10_250_cheb_96000_end},
	//{.id = 5, .name = "2_10_250_simple_48000", .type = 0, .sample_rate = 48000, .rank = 1, .os = 10, .is_sub = 1, .is_mono = 0, .start = &__f_2_10_250_simple_48000_start, .end = &__f_2_10_250_simple_48000_end},
	//{.id = 6, .name = "2_10_250_simple_48000", .type = 1, .sample_rate = 48000, .rank = 1, .os = 10, .is_sub = 1, .is_mono = 0, .start = &__i_2_10_250_simple_48000_start, .end = &__i_2_10_250_simple_48000_end},
	//{.id = 7, .name = "2_10_250_simple_48000_mono", .type = 0, .sample_rate = 48000, .rank = 1, .os = 10, .is_sub = 1, .is_mono = 1, .start = &__f_2_10_250_simple_48000_mono_start, .end = &__f_2_10_250_simple_48000_mono_end},
	//{.id = 8, .name = "2_10_250_simple_48000_mono", .type = 1, .sample_rate = 48000, .rank = 1, .os = 10, .is_sub = 1, .is_mono = 1, .start = &__i_2_10_250_simple_48000_mono_start, .end = &__i_2_10_250_simple_48000_mono_end},
	//{.id = 9, .name = "2_10_250_simple_96000", .type = 0, .sample_rate = 96000, .rank = 1, .os = 10, .is_sub = 1, .is_mono = 0, .start = &__f_2_10_250_simple_96000_start, .end = &__f_2_10_250_simple_96000_end},
	//{.id = 10, .name = "2_10_250_simple_96000", .type = 1, .sample_rate = 96000, .rank = 1, .os = 10, .is_sub = 1, .is_mono = 0, .start = &__i_2_10_250_simple_96000_start, .end = &__i_2_10_250_simple_96000_end},
	//{.id = 11, .name = "2_10_250_simple_96000_mono", .type = 0, .sample_rate = 96000, .rank = 1, .os = 10, .is_sub = 1, .is_mono = 1, .start = &__f_2_10_250_simple_96000_mono_start, .end = &__f_2_10_250_simple_96000_mono_end},
	//{.id = 12, .name = "2_10_250_simple_96000_mono", .type = 1, .sample_rate = 96000, .rank = 1, .os = 10, .is_sub = 1, .is_mono = 1, .start = &__i_2_10_250_simple_96000_mono_start, .end = &__i_2_10_250_simple_96000_mono_end},
	{.id = 13, .name = "2_8_250_cheb_48000", .type = 0, .sample_rate = 48000, .rank = 2, .os = 8, .is_sub = 0, .is_mono = 0, .start = &__f_2_8_250_cheb_48000_start, .end = &__f_2_8_250_cheb_48000_end},
	{.id = 14, .name = "2_8_250_cheb_48000", .type = 1, .sample_rate = 48000, .rank = 2, .os = 8, .is_sub = 0, .is_mono = 0, .start = &__i_2_8_250_cheb_48000_start, .end = &__i_2_8_250_cheb_48000_end},
	{.id = 15, .name = "2_8_250_cheb_96000", .type = 0, .sample_rate = 96000, .rank = 2, .os = 8, .is_sub = 0, .is_mono = 0, .start = &__f_2_8_250_cheb_96000_start, .end = &__f_2_8_250_cheb_96000_end},
	{.id = 16, .name = "2_8_250_cheb_96000", .type = 1, .sample_rate = 96000, .rank = 2, .os = 8, .is_sub = 0, .is_mono = 0, .start = &__i_2_8_250_cheb_96000_start, .end = &__i_2_8_250_cheb_96000_end},
	{.id = 17, .name = "2_8_250_simple_48000", .type = 0, .sample_rate = 48000, .rank = 1, .os = 8, .is_sub = 1, .is_mono = 0, .start = &__f_2_8_250_simple_48000_start, .end = &__f_2_8_250_simple_48000_end},
	{.id = 18, .name = "2_8_250_simple_48000", .type = 1, .sample_rate = 48000, .rank = 1, .os = 8, .is_sub = 1, .is_mono = 0, .start = &__i_2_8_250_simple_48000_start, .end = &__i_2_8_250_simple_48000_end},
	{.id = 19, .name = "2_8_250_simple_48000_mono", .type = 0, .sample_rate = 48000, .rank = 1, .os = 8, .is_sub = 1, .is_mono = 1, .start = &__f_2_8_250_simple_48000_mono_start, .end = &__f_2_8_250_simple_48000_mono_end},
	{.id = 20, .name = "2_8_250_simple_48000_mono", .type = 1, .sample_rate = 48000, .rank = 1, .os = 8, .is_sub = 1, .is_mono = 1, .start = &__i_2_8_250_simple_48000_mono_start, .end = &__i_2_8_250_simple_48000_mono_end},
	{.id = 21, .name = "2_8_250_simple_96000", .type = 0, .sample_rate = 96000, .rank = 1, .os = 8, .is_sub = 1, .is_mono = 0, .start = &__f_2_8_250_simple_96000_start, .end = &__f_2_8_250_simple_96000_end},
	{.id = 22, .name = "2_8_250_simple_96000", .type = 1, .sample_rate = 96000, .rank = 1, .os = 8, .is_sub = 1, .is_mono = 0, .start = &__i_2_8_250_simple_96000_start, .end = &__i_2_8_250_simple_96000_end},
	{.id = 23, .name = "2_8_250_simple_96000_mono", .type = 0, .sample_rate = 96000, .rank = 1, .os = 8, .is_sub = 1, .is_mono = 1, .start = &__f_2_8_250_simple_96000_mono_start, .end = &__f_2_8_250_simple_96000_mono_end},
	{.id = 24, .name = "2_8_250_simple_96000_mono", .type = 1, .sample_rate = 96000, .rank = 1, .os = 8, .is_sub = 1, .is_mono = 1, .start = &__i_2_8_250_simple_96000_mono_start, .end = &__i_2_8_250_simple_96000_mono_end},
	{.id = 25, .name = "2_9_250_cheb_44100", .type = 0, .sample_rate = 44100, .rank = 3, .os = 9, .is_sub = 0, .is_mono = 0, .start = &__f_2_9_250_cheb_44100_start, .end = &__f_2_9_250_cheb_44100_end},
	{.id = 26, .name = "2_9_250_cheb_44100", .type = 1, .sample_rate = 44100, .rank = 3, .os = 9, .is_sub = 0, .is_mono = 0, .start = &__i_2_9_250_cheb_44100_start, .end = &__i_2_9_250_cheb_44100_end},
	{.id = 27, .name = "2_9_250_simple_44100", .type = 0, .sample_rate = 44100, .rank = 1, .os = 9, .is_sub = 1, .is_mono = 0, .start = &__f_2_9_250_simple_44100_start, .end = &__f_2_9_250_simple_44100_end},
	{.id = 28, .name = "2_9_250_simple_44100", .type = 1, .sample_rate = 44100, .rank = 1, .os = 9, .is_sub = 1, .is_mono = 0, .start = &__i_2_9_250_simple_44100_start, .end = &__i_2_9_250_simple_44100_end},
	{.id = 29, .name = "2_9_250_simple_44100_mono", .type = 0, .sample_rate = 44100, .rank = 1, .os = 9, .is_sub = 1, .is_mono = 1, .start = &__f_2_9_250_simple_44100_mono_start, .end = &__f_2_9_250_simple_44100_mono_end},
	{.id = 30, .name = "2_9_250_simple_44100_mono", .type = 1, .sample_rate = 44100, .rank = 1, .os = 9, .is_sub = 1, .is_mono = 1, .start = &__i_2_9_250_simple_44100_mono_start, .end = &__i_2_9_250_simple_44100_mono_end},
	{.id = 31, .name = "4_10_250_cheb_48000", .type = 0, .sample_rate = 48000, .rank = 5, .os = 10, .is_sub = 0, .is_mono = 0, .start = &__f_4_10_250_cheb_48000_start, .end = &__f_4_10_250_cheb_48000_end},
	{.id = 32, .name = "4_10_250_cheb_48000", .type = 1, .sample_rate = 48000, .rank = 5, .os = 10, .is_sub = 0, .is_mono = 0, .start = &__i_4_10_250_cheb_48000_start, .end = &__i_4_10_250_cheb_48000_end},
	{.id = 33, .name = "4_10_250_cheb_96000", .type = 0, .sample_rate = 96000, .rank = 5, .os = 10, .is_sub = 0, .is_mono = 0, .start = &__f_4_10_250_cheb_96000_start, .end = &__f_4_10_250_cheb_96000_end},
	{.id = 34, .name = "4_10_250_cheb_96000", .type = 1, .sample_rate = 96000, .rank = 5, .os = 10, .is_sub = 0, .is_mono = 0, .start = &__i_4_10_250_cheb_96000_start, .end = &__i_4_10_250_cheb_96000_end},
	{.id = 35, .name = "4_16_250_cheb_48000", .type = 0, .sample_rate = 48000, .rank = 8, .os = 16, .is_sub = 0, .is_mono = 0, .start = &__f_4_16_250_cheb_48000_start, .end = &__f_4_16_250_cheb_48000_end},
	{.id = 36, .name = "4_16_250_cheb_48000", .type = 1, .sample_rate = 48000, .rank = 8, .os = 16, .is_sub = 0, .is_mono = 0, .start = &__i_4_16_250_cheb_48000_start, .end = &__i_4_16_250_cheb_48000_end},
	{.id = 37, .name = "4_16_250_cheb_96000", .type = 0, .sample_rate = 96000, .rank = 8, .os = 16, .is_sub = 0, .is_mono = 0, .start = &__f_4_16_250_cheb_96000_start, .end = &__f_4_16_250_cheb_96000_end},
	{.id = 38, .name = "4_16_250_cheb_96000", .type = 1, .sample_rate = 96000, .rank = 8, .os = 16, .is_sub = 0, .is_mono = 0, .start = &__i_4_16_250_cheb_96000_start, .end = &__i_4_16_250_cheb_96000_end},
	{.id = 39, .name = "4_8_250_cheb_48000", .type = 0, .sample_rate = 48000, .rank = 4, .os = 8, .is_sub = 0, .is_mono = 0, .start = &__f_4_8_250_cheb_48000_start, .end = &__f_4_8_250_cheb_48000_end},
	{.id = 40, .name = "4_8_250_cheb_48000", .type = 1, .sample_rate = 48000, .rank = 4, .os = 8, .is_sub = 0, .is_mono = 0, .start = &__i_4_8_250_cheb_48000_start, .end = &__i_4_8_250_cheb_48000_end},
	{.id = 41, .name = "4_8_250_cheb_96000", .type = 0, .sample_rate = 96000, .rank = 4, .os = 8, .is_sub = 0, .is_mono = 0, .start = &__f_4_8_250_cheb_96000_start, .end = &__f_4_8_250_cheb_96000_end},
	{.id = 42, .name = "4_8_250_cheb_96000", .type = 1, .sample_rate = 96000, .rank = 4, .os = 8, .is_sub = 0, .is_mono = 0, .start = &__i_4_8_250_cheb_96000_start, .end = &__i_4_8_250_cheb_96000_end},
	{.id = 43, .name = "4_9_250_cheb_44100", .type = 0, .sample_rate = 44100, .rank = 5, .os = 9, .is_sub = 0, .is_mono = 0, .start = &__f_4_9_250_cheb_44100_start, .end = &__f_4_9_250_cheb_44100_end},
	{.id = 44, .name = "4_9_250_cheb_44100", .type = 1, .sample_rate = 44100, .rank = 5, .os = 9, .is_sub = 0, .is_mono = 0, .start = &__i_4_9_250_cheb_44100_start, .end = &__i_4_9_250_cheb_44100_end},
	{.id = 45, .name = "6_10_250_cheb_48000", .type = 0, .sample_rate = 48000, .rank = 7, .os = 10, .is_sub = 0, .is_mono = 0, .start = &__f_6_10_250_cheb_48000_start, .end = &__f_6_10_250_cheb_48000_end},
	{.id = 46, .name = "6_10_250_cheb_48000", .type = 1, .sample_rate = 48000, .rank = 7, .os = 10, .is_sub = 0, .is_mono = 0, .start = &__i_6_10_250_cheb_48000_start, .end = &__i_6_10_250_cheb_48000_end},
	{.id = 47, .name = "6_10_250_cheb_96000", .type = 0, .sample_rate = 96000, .rank = 7, .os = 10, .is_sub = 0, .is_mono = 0, .start = &__f_6_10_250_cheb_96000_start, .end = &__f_6_10_250_cheb_96000_end},
	{.id = 48, .name = "6_10_250_cheb_96000", .type = 1, .sample_rate = 96000, .rank = 7, .os = 10, .is_sub = 0, .is_mono = 0, .start = &__i_6_10_250_cheb_96000_start, .end = &__i_6_10_250_cheb_96000_end},
	{.id = 49, .name = "6_16_250_cheb_48000", .type = 0, .sample_rate = 48000, .rank = 9, .os = 16, .is_sub = 0, .is_mono = 0, .start = &__f_6_16_250_cheb_48000_start, .end = &__f_6_16_250_cheb_48000_end},
	{.id = 50, .name = "6_16_250_cheb_48000", .type = 1, .sample_rate = 48000, .rank = 9, .os = 16, .is_sub = 0, .is_mono = 0, .start = &__i_6_16_250_cheb_48000_start, .end = &__i_6_16_250_cheb_48000_end},
	{.id = 51, .name = "6_16_250_cheb_96000", .type = 0, .sample_rate = 96000, .rank = 9, .os = 16, .is_sub = 0, .is_mono = 0, .start = &__f_6_16_250_cheb_96000_start, .end = &__f_6_16_250_cheb_96000_end},
	{.id = 52, .name = "6_16_250_cheb_96000", .type = 1, .sample_rate = 96000, .rank = 9, .os = 16, .is_sub = 0, .is_mono = 0, .start = &__i_6_16_250_cheb_96000_start, .end = &__i_6_16_250_cheb_96000_end},
	{.id = 53, .name = "6_8_250_cheb_48000", .type = 0, .sample_rate = 48000, .rank = 6, .os = 8, .is_sub = 0, .is_mono = 0, .start = &__f_6_8_250_cheb_48000_start, .end = &__f_6_8_250_cheb_48000_end},
	{.id = 54, .name = "6_8_250_cheb_48000", .type = 1, .sample_rate = 48000, .rank = 6, .os = 8, .is_sub = 0, .is_mono = 0, .start = &__i_6_8_250_cheb_48000_start, .end = &__i_6_8_250_cheb_48000_end},
	{.id = 55, .name = "6_8_250_cheb_96000", .type = 0, .sample_rate = 96000, .rank = 6, .os = 8, .is_sub = 0, .is_mono = 0, .start = &__f_6_8_250_cheb_96000_start, .end = &__f_6_8_250_cheb_96000_end},
	{.id = 56, .name = "6_8_250_cheb_96000", .type = 1, .sample_rate = 96000, .rank = 6, .os = 8, .is_sub = 0, .is_mono = 0, .start = &__i_6_8_250_cheb_96000_start, .end = &__i_6_8_250_cheb_96000_end},
	{.id = 57, .name = "6_9_250_cheb_44100", .type = 0, .sample_rate = 44100, .rank = 7, .os = 9, .is_sub = 0, .is_mono = 0, .start = &__f_6_9_250_cheb_44100_start, .end = &__f_6_9_250_cheb_44100_end},
	{.id = 58, .name = "6_9_250_cheb_44100", .type = 1, .sample_rate = 44100, .rank = 7, .os = 9, .is_sub = 0, .is_mono = 0, .start = &__i_6_9_250_cheb_44100_start, .end = &__i_6_9_250_cheb_44100_end}
};


static uint16_t *sigma_delta_funcs_alloc_sizes = NULL;
//static const uint8_t sigma_delta_funcs_alloc_sizes_type = 0;
static bool sigma_delta_funcs_alloc_sizes_created = false;

static void make_sigma_delta_funcs_alloc_sizes(uint8_t type) {
	if(sigma_delta_funcs_alloc_sizes_created) {
		return;
	}	
	if(!sigma_delta_funcs_alloc_sizes) {
		sigma_delta_funcs_alloc_sizes = calloc(16, sizeof(uint16_t));
		if(!sigma_delta_funcs_alloc_sizes) {
			dspi_log_now("calloc failed\n");
			while(1) tight_loop_contents();
		}	
	}			
	for(int rank = 0; rank < 16; rank++) {
		uint16_t max_size = 0;
        	for(int i = 0; i < sigma_delta_func_num; i++) {
                	const struct pwm_dyn_load_func *cur_f = &pwm_dyn_load_funcs[i];
                	if(cur_f->rank == rank && cur_f->type == type) {
				uint16_t cur_size = cur_f->end - cur_f->start;
				if(cur_size > max_size) {
					max_size = cur_size;
				}
			}
			sigma_delta_funcs_alloc_sizes[rank] = max_size;
		}
	}
	for(int rank = 0; rank < 24; rank++) {
		dspi_log_now("R %d S %d\n", rank, sigma_delta_funcs_alloc_sizes[rank]);
	}
	sigma_delta_funcs_alloc_sizes_created = true;	
}	



struct loaded_sigma_delta_func {
	uint8_t id;
	uint8_t ref_count;
	uint8_t loaded;
	uint8_t type;
	void *buf;
	size_t buf_size;
};	


struct loaded_sigma_delta_func loaded_sigma_delta_funcs[PWM_DYN_SLOTS] = {};


struct loaded_sigma_delta_func *get_best_free_slot(const struct pwm_dyn_load_func *f) {
	size_t func_size = f->end - f->start;
	struct loaded_sigma_delta_func *best_slot = NULL;
	// first look for a free slot, with the smallest big enough allocation 
	for(int i = 0; i < PWM_DYN_SLOTS; i++) {
		struct loaded_sigma_delta_func *cur_slot = &loaded_sigma_delta_funcs[i];
		if(!cur_slot->ref_count && cur_slot->buf_size >= func_size) {
			if(!best_slot) {
				best_slot = cur_slot;
			} else if (cur_slot->buf_size < best_slot->buf_size) {
				best_slot = cur_slot;
			}
		}
	}
	if(best_slot) {
		best_slot->loaded = 0;
		return best_slot;
	}
	uint32_t alloc_size = func_size;
	if(f->alloc_size > func_size) {
		alloc_size = f->alloc_size;
	}
	if(sigma_delta_funcs_alloc_sizes[f->rank] > alloc_size) {
		alloc_size = sigma_delta_funcs_alloc_sizes[f->rank];
	}	
	// find the bigest allocation 
	for(int i = 0; i < PWM_DYN_SLOTS; i++) {
		struct loaded_sigma_delta_func *cur_slot = &loaded_sigma_delta_funcs[i];
		if(!cur_slot->ref_count && cur_slot->buf_size) {
			if(!best_slot) {
				best_slot = cur_slot;
			} else if (cur_slot->buf_size > best_slot->buf_size) {
				best_slot = cur_slot;
			}
		}
	}
	if(best_slot) {
		free(best_slot->buf);
		best_slot->buf = aligned_alloc(16, alloc_size);
		best_slot->loaded = 0;
		if(!best_slot->buf) {
			best_slot->buf_size = 0;
			return NULL;
		}
		best_slot->buf_size = alloc_size;
		return best_slot;
	}
	// first free slot
	for(int i = 0; i < PWM_DYN_SLOTS; i++) {
		struct loaded_sigma_delta_func *cur_slot = &loaded_sigma_delta_funcs[i];
		if(!cur_slot->ref_count) {
			best_slot = cur_slot;
			best_slot->buf = aligned_alloc(16, alloc_size);
			best_slot->loaded = 0;
			if(!best_slot->buf) {	
				best_slot->buf_size = 0;
				return NULL;
			}
			best_slot->buf_size = alloc_size;
			return best_slot;
		}
	}	
	return NULL;
}	


void *get_sigma_delta_func_ptr_by_id(uint8_t id, uint8_t type, const struct pwm_dyn_load_func **func) {
	make_sigma_delta_funcs_alloc_sizes(type);
	const struct pwm_dyn_load_func *f = NULL;
	// find the function
	for(int i = 0; i < sigma_delta_func_num; i++) {
                const struct pwm_dyn_load_func *cur_f = &pwm_dyn_load_funcs[i];
                if(cur_f->id == id && cur_f->type == type) {
                        f = cur_f;
                        break;
                }
        }
	// look for a already loaded slot
	for(int i = 0; i < PWM_DYN_SLOTS; i++) {
		struct loaded_sigma_delta_func *slot = &loaded_sigma_delta_funcs[i];
		if(slot->type == type && slot->id == id && slot->loaded) {
			slot->ref_count++;
			if(func) {
				*func = f;
			}	
			return slot->buf + 1;
		}
	}
	if(!f) {
		return NULL;	
	}
	struct loaded_sigma_delta_func *slot = get_best_free_slot(f);
	if(!slot) {
		return NULL;
	}
	size_t func_size = f->end - f->start;
	memcpy(slot->buf, f->start, func_size);
	__dmb();
	__isb();
	slot->ref_count++;
	slot->loaded = 1;
	slot->type = type;
	slot->id = id;
	if(func) {
		*func = f;
	}
	return slot->buf + 1;
}	

i_sigma_delta_func_t *i_get_sigma_delta_func_ptr_by_id(uint8_t id) {
	return (i_sigma_delta_func_t*)get_sigma_delta_func_ptr_by_id(id, 1, NULL);
}

f_sigma_delta_func_t *f_get_sigma_delta_func_ptr_by_id(uint8_t id) {
        return (f_sigma_delta_func_t*)get_sigma_delta_func_ptr_by_id(id, 0, NULL);
}


void give_sigma_delta_func_ptr(void *buf) {
	for(int i = 0; i < PWM_DYN_SLOTS; i++) {
		struct loaded_sigma_delta_func *slot = &loaded_sigma_delta_funcs[i];
		if(slot->buf + 1 == buf) {
			slot->ref_count--;
			if(slot->ref_count < 1) {
				slot->ref_count = 0;
			}
		}
	}			
}

void i_give_sigma_delta_func_ptr(i_sigma_delta_func_t *buf) {
	give_sigma_delta_func_ptr((void*)buf);
}	

void f_give_sigma_delta_func_ptr(f_sigma_delta_func_t *buf) {
        give_sigma_delta_func_ptr((void*)buf);
}

int8_t  get_func_id_by_prop(uint32_t sample_rate, uint8_t rank, uint8_t is_sub, uint8_t is_mono, uint8_t type) {
	const struct pwm_dyn_load_func *best = NULL;
dspi_log_now("get id %u %hhu %hhu %hhu %hhu\n", sample_rate, rank, is_sub, is_mono, type);
        for(int i = 0; i < sigma_delta_func_num; i++) {
                const struct pwm_dyn_load_func *cur_f = &pwm_dyn_load_funcs[i];
		if(cur_f->sample_rate == sample_rate && cur_f->is_sub == is_sub && cur_f->is_mono == is_mono && cur_f->type == type) {
			if(!best  && cur_f->rank <= rank) {
				best = cur_f;
			} else if (best->rank < cur_f->rank && cur_f->rank <= rank) {
				best = cur_f;
			}
		}
	}
	if(best) {
		return best->id;
	}
	return -1;
}	

int8_t i_get_func_id_by_prop(uint32_t sample_rate, uint8_t rank, uint8_t is_sub, uint8_t is_mono) {
	return get_func_id_by_prop(sample_rate, rank, is_sub, is_mono, 1);
}

i_sigma_delta_func_t *i_get_sigma_delta_func_ptr_by_prop(uint32_t sample_rate, uint8_t rank, uint8_t is_sub, uint8_t is_mono) {
	int8_t id = get_func_id_by_prop(sample_rate, rank, is_sub, is_mono, 1);
	if(id < 0) {
		return NULL;
	}	
        return (i_sigma_delta_func_t*)get_sigma_delta_func_ptr_by_id(id, 1, NULL);
}	

int8_t f_get_func_id_by_prop(uint32_t sample_rate, uint8_t rank, uint8_t is_sub, uint8_t is_mono) {
        return get_func_id_by_prop(sample_rate, rank, is_sub, is_mono, 0);
}

f_sigma_delta_func_t *f_get_sigma_delta_func_ptr_by_prop(uint32_t sample_rate, uint8_t rank, uint8_t is_sub, uint8_t is_mono) {
        int8_t id = get_func_id_by_prop(sample_rate, rank, is_sub, is_mono, 0);
        if(id < 0) {
                return NULL;
        }
        return (f_sigma_delta_func_t*)get_sigma_delta_func_ptr_by_id(id, 0, NULL);
}



void pwm_dyn_load_free_all() {
	for(int i = 0; i < PWM_DYN_SLOTS; i++) {
		struct loaded_sigma_delta_func *slot = &loaded_sigma_delta_funcs[i];
		free(slot->buf);
		slot->buf = NULL;
		slot->buf_size = 0;
		slot->loaded = 0;
		slot->ref_count = 0;
	}
}	

void pwm_dyn_load_free_unused() {
        for(int i = 0; i < PWM_DYN_SLOTS; i++) {
                struct loaded_sigma_delta_func *slot = &loaded_sigma_delta_funcs[i];
		if(!slot->ref_count) {
                	free(slot->buf);
			slot->buf = NULL;
                	slot->buf_size = 0;
                	slot->loaded = 0;
		}
        }
}

void dump_loaded_modules() {
	printf("Dynamic load slots:\n");
	for(int i = 0; i < PWM_DYN_SLOTS; i++) {
		struct loaded_sigma_delta_func *slot = &loaded_sigma_delta_funcs[i];
		printf("\t%d: ", i);
		printf("id %d type %d loaded %d ref %d size %d @ %p ",slot->id, slot->type, slot->loaded, slot->ref_count, slot->buf_size, slot->buf);
		if(slot->loaded) {
			const struct pwm_dyn_load_func *f = NULL;
			for(int i = 0; i < sigma_delta_func_num; i++) {
				const struct pwm_dyn_load_func *cur_f = &pwm_dyn_load_funcs[i];
                		if(cur_f->id == slot->id && cur_f->type == slot->type) {
					f = cur_f;
					break;
				}
			}
			if(f) {
				printf(" %s", f->name);
			}

		}
		printf("\n");
	}
}	

const char *pwm_dyn_get_name_by_id(uint8_t id, uint8_t type) {
	const struct pwm_dyn_load_func *f = NULL;
	for(int i = 0; i < sigma_delta_func_num; i++) {
		const struct pwm_dyn_load_func *cur_f = &pwm_dyn_load_funcs[i];
		if(cur_f->id == id && cur_f->type == type) {
			f = cur_f;
			break;
		}
	}	
	if(f) {
		return f->name;
	}	
	return "";	
}	

