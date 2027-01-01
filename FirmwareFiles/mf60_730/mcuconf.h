// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

#include_next <mcuconf.h>

// PF0 and PF1 drive the indicator LEDs. USB uses the internal 48 MHz clock.
#undef STM32_HSI48_ENABLED
#define STM32_HSI48_ENABLED TRUE
