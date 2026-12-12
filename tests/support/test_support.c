#include "test_support.h"
#include "buttons.h"

void test_reset_all(void)
{
    fake_hal_reset();

    disp_0 = disp_1 = disp_2 = disp_3 = 0;
    colon_var = false;
    global_demo = false;
    display_timer = 0;
    buzzer_timer = 0;
    stoper = 0;
    on_off_timer = 0;
    infra_blink = collagen_blink = on_off_blink = 0;
    pause = false;
    pr2_massages_count = 0;
    go_to_main_loop = false;
    machine_stop = false;
    power_value = collagen_value = drum_speed_value = massage_program_number = 0;
}

void test_buttons_settle(void)
{
    /* After a press the debounce counter starts at DEBOUNCE_DELAY and counts up
     * to 65536 (wraps to 0) while the button is released: 2000 calls. */
    for (int i = 0; i < 2100; i++) {
        (void)on_off_button_state();
        (void)infra_button_state();
        (void)collagen_button_state();
        (void)plus_button_state();
        (void)minus_button_state();
        (void)up_button_state();
        (void)down_button_state();
    }
    buzzer_timer = 0;
}

uint8_t test_segments_lit(void)
{
    uint8_t s = 0;
    if (fake_gpio_get(SEG_A_GPIO_Port, SEG_A_Pin))     s |= SEG_A;
    if (fake_gpio_get(SEG_B_GPIO_Port, SEG_B_Pin))     s |= SEG_B;
    if (fake_gpio_get(SEG_C_GPIO_Port, SEG_C_Pin))     s |= SEG_C;
    if (fake_gpio_get(SEG_D_GPIO_Port, SEG_D_Pin))     s |= SEG_D;
    if (fake_gpio_get(SEG_E_GPIO_Port, SEG_E_Pin))     s |= SEG_E;
    if (fake_gpio_get(SEG_F_GPIO_Port, SEG_F_Pin))     s |= SEG_F;
    if (fake_gpio_get(SEG_G_GPIO_Port, SEG_G_Pin))     s |= SEG_G;
    if (fake_gpio_get(SEG_DOT_GPIO_Port, SEG_DOT_Pin)) s |= SEG_DP;
    return s;
}
