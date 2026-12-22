// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The RadioFoundry Authors
#include "trial_modcal.h"

int main(void)
{
	const uint16_t cal = 0xc3c3;
	return trial_modcal(146437500u, cal, true, true) != 0xcece ||
		trial_modcal(136000000u, cal, true, true) != 0xcece ||
		trial_modcal(174000000u, cal, true, true) != 0xcece ||
		trial_modcal(135999999u, cal, true, true) != cal ||
		trial_modcal(174000001u, cal, true, true) != cal ||
		trial_modcal(446000000u, 0x4242, true, true) != 0x4242 ||
		trial_modcal(146437500u, cal, false, true) != cal ||
		trial_modcal(146437500u, cal, true, false) != cal ||
		trial_modcal(146437500u, 0xc3c4, true, true) != 0xc3c4 ||
		trial_modcal(146437500u, 0, true, true) != 0 ||
		trial_modcal(146437500u, 0xfafa, true, true) != 0xffff;
}
