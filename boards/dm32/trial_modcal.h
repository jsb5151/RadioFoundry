// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The RadioFoundry Authors
#pragma once
#include <stdbool.h>
#include <stdint.h>

static uint16_t trial_modcal(uint32_t hz, uint16_t cal, bool digital, bool valid)
{
	if (!digital || !valid || hz < 136000000u || hz > 174000000u)
		return cal;
	uint32_t b = cal & 255u;
	if (b == 0 || b != (cal >> 8))
		return cal;
	b = (b * 1055u + 500u) / 1000u;
	if (b > 255u)
		b = 255u;
	return (uint16_t)(b * 0x0101u);
}
