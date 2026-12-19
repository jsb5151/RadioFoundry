# SPDX-License-Identifier: MIT
# Copyright (c) 2026 The RadioFoundry Authors
# Board wiring and layout: docs/spec/hardware-dm36.md.
include boards/dm32/board.mk
BOARD_DIRS := boards/dm36 $(BOARD_DIRS)
MCU_DEFS += -DBOARD_EXTERNAL_DESCRIPTOR -Iboards/dm36 -Iboards/dm32
# Effective outer deviation at the unscaled modulation bytes, in Hz (hardware-dm36.md 10.2).
MCU_DEFS += -DHRC7000_AIR_P25_REF_HZ=1771 -DHRC7000_AIR_NXDN48_REF_HZ=2154 -DHRC7000_AIR_NXDN96_REF_HZ=2252
LDSCRIPT := boards/dm36/memory.ld
# Preserve the 48 KiB stock bootloader (hardware-dm36.md 2).
APP_BASE := 0x0300C000
# The board flash map reserves 0xE00000..0xEFFFFF before the native codeplug (hardware-dm36.md 10.3).
