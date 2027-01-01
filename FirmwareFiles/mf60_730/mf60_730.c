// SPDX-License-Identifier: GPL-2.0-or-later
#include QMK_KEYBOARD_H

void keyboard_pre_init_kb(void) {
    // Synchronize HSI48 to USB SOF (48,000 cycles per millisecond).
    RCC->APB1ENR |= RCC_APB1ENR_CRSEN;
    CRS->CR |= CRS_CR_AUTOTRIMEN | CRS_CR_CEN;
    gpio_write_pin_low(ESC_LED_PIN);
    gpio_set_pin_output(ESC_LED_PIN);
    keyboard_pre_init_user();
}

layer_state_t layer_state_set_kb(layer_state_t state) {
    state = layer_state_set_user(state);
    gpio_write_pin(ESC_LED_PIN, (state & ~(layer_state_t)1) != 0);
    return state;
}
