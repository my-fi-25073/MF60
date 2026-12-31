// SPDX-License-Identifier: GPL-2.0-or-later
#include "quantum.h"

// Physical LED1 through LED7. Both Caps positions use the same resistor.
static const pin_t indicators[] = {B1, A10, A5, A15, B5, B4, B3};
static bool sleeping;
static bool testing;
static uint32_t started;

static void refresh_indicators(void) {
    bool fn = get_highest_layer(layer_state | default_layer_state) != 0;
    led_t host = host_keyboard_led_state();
    uint8_t mods = get_mods() | get_weak_mods();
    bool on[] = {fn, host.num_lock, host.caps_lock, host.scroll_lock,
                 mods & MOD_MASK_CTRL, mods & MOD_MASK_ALT, mods & MOD_MASK_GUI};
    bool test = !sleeping && fn && matrix_is_on(1, 6);
    if (test && !testing) started = timer_read32();
    testing = test;
    uint8_t step = (timer_elapsed32(started) / 400) % ARRAY_SIZE(indicators);
    // Share high loads across three banks. Turn off the old bank first.
    uint8_t count = 0;
    for (uint8_t i = 0; i < ARRAY_SIZE(indicators); ++i) count += on[i];
    uint8_t bank = timer_read32() % 3;
    for (uint8_t i = 0; i < ARRAY_SIZE(indicators); ++i) {
        on[i] = !sleeping && (test ? i == step : on[i] && (count <= 3 || i % 3 == bank));
        if (!on[i]) gpio_write_pin_low(indicators[i]);
    }
    for (uint8_t i = 0; i < ARRAY_SIZE(indicators); ++i) {
        if (on[i]) gpio_write_pin_high(indicators[i]);
    }
}

void keyboard_post_init_kb(void) {
    for (uint8_t i = 0; i < ARRAY_SIZE(indicators); ++i) {
        gpio_write_pin_low(indicators[i]);
        gpio_set_pin_output(indicators[i]);
    }
    keyboard_post_init_user();
    refresh_indicators();
}

void housekeeping_task_kb(void) {
    refresh_indicators();
}

void suspend_power_down_kb(void) {
    sleeping = true;
    refresh_indicators();
    suspend_power_down_user();
}

void suspend_wakeup_init_kb(void) {
    suspend_wakeup_init_user();
    sleeping = false;
    refresh_indicators();
}
