/* tim.c: HAL_TIM_PeriodElapsedCallback (5 ms UI tick, 1 s stopwatch, infra PWM, motor hours) */
#include "test_support.h"
#include "tim.h"
#include "buttons.h"
#include "machine_driver.h"
#include "eeprom.h"

void setUp(void)
{
    test_reset_all();
    MX_TIM1_Init();
    MX_TIM3_Init();
    MX_TIM14_Init();
    MX_TIM16_Init();
    MX_TIM17_Init();
}
void tearDown(void) {}

static void tick17(void) { HAL_TIM_PeriodElapsedCallback(&htim17); }
static void tick16(void) { HAL_TIM_PeriodElapsedCallback(&htim16); }
static void tick14(void) { HAL_TIM_PeriodElapsedCallback(&htim14); }
static void tick3(void)  { HAL_TIM_PeriodElapsedCallback(&htim3); }

static void test_init_functions_configure_expected_periods(void)
{
    TEST_ASSERT_EQUAL_UINT32(0, fake_error_handler_count());
    TEST_ASSERT_EQUAL_PTR(TIM17, htim17.Instance);
    TEST_ASSERT_EQUAL_UINT32(5000, htim17.Init.Period);     /* 5 ms  @ 1 MHz  */
    TEST_ASSERT_EQUAL_UINT32(1000, htim16.Init.Period);     /* 1 s   @ 1 kHz  */
    TEST_ASSERT_EQUAL_UINT32(1000, htim3.Init.Period);      /* 1 s   @ 1 kHz  */
    TEST_ASSERT_EQUAL_UINT32(1000, htim1.Init.Period);      /* PWM for drum speed */
}

/* ---------- buzzer ---------- */

static int count_beeps(uint16_t start_timer, int ticks)
{
    int beeps = 0;
    uint8_t prev = 0;
    buzzer_timer = start_timer;
    for (int t = 0; t < ticks; t++) {
        tick17();
        uint8_t now = fake_gpio_get(BUZZ_GPIO_Port, BUZZ_Pin);
        if (now && !prev) beeps++;
        prev = now;
    }
    return beeps;
}

static void test_buzzer_single_beep(void)
{
    TEST_ASSERT_EQUAL_INT(1, count_beeps(100 / 5, 200));
    TEST_ASSERT_EQUAL_UINT16(0, buzzer_timer);
    TEST_ASSERT_EQUAL(GPIO_PIN_RESET, fake_gpio_get(BUZZ_GPIO_Port, BUZZ_Pin));
}

static void test_buzzer_double_and_triple_beep(void)
{
    TEST_ASSERT_EQUAL_INT(2, count_beeps(300 / 5, 200));
    TEST_ASSERT_EQUAL_INT(3, count_beeps(500 / 5, 200));
}

static void test_buzzer_on_time_is_about_100ms(void)
{
    buzzer_timer = 100 / 5;
    int on_ticks = 0;
    for (int t = 0; t < 40; t++) {
        tick17();
        on_ticks += fake_gpio_get(BUZZ_GPIO_Port, BUZZ_Pin);
    }
    TEST_ASSERT_INT_WITHIN(1, 20, on_ticks);
}

/* ---------- display timer ---------- */

static void test_display_timer_counts_down_and_beeps_before_zero(void)
{
    display_timer = 3;
    tick17();
    TEST_ASSERT_EQUAL_UINT16(2, display_timer);
    TEST_ASSERT_EQUAL_UINT16(0, buzzer_timer);
    tick17();
    TEST_ASSERT_EQUAL_UINT16(1, display_timer);
    TEST_ASSERT_EQUAL_UINT16(100 / 5 - 1, buzzer_timer);   /* armed, already ticked once */
    tick17();
    TEST_ASSERT_EQUAL_UINT16(0, display_timer);
    tick17();
    TEST_ASSERT_EQUAL_UINT16(0, display_timer);             /* no underflow */
}

/* ---------- display multiplexing ---------- */

static int enabled_digit(void)
{
    int d = -1, n = 0;
    if (!fake_gpio_get(CY_1_GPIO_Port, CY_1_Pin)) { d = 0; n++; }
    if (!fake_gpio_get(CY_2_GPIO_Port, CY_2_Pin)) { d = 1; n++; }
    if (!fake_gpio_get(CY_3_GPIO_Port, CY_3_Pin)) { d = 2; n++; }
    if (!fake_gpio_get(CY_4_GPIO_Port, CY_4_Pin)) { d = 3; n++; }
    return n == 1 ? d : -1;
}

static void test_display_handler_cycles_through_four_digits(void)
{
    put_on_display(1, 2, false, 3, 4);
    const uint8_t expected_seg[4] = {
        SEG_B | SEG_C,
        SEG_A | SEG_B | SEG_D | SEG_E | SEG_G,
        SEG_A | SEG_B | SEG_C | SEG_D | SEG_G,
        SEG_B | SEG_C | SEG_F | SEG_G,
    };
    bool seen[4] = { false };
    for (int t = 0; t < 8; t++) {
        tick17();
        int d = enabled_digit();
        TEST_ASSERT_TRUE(d >= 0);
        TEST_ASSERT_EQUAL_HEX8(expected_seg[d], test_segments_lit());
        seen[d] = true;
    }
    for (int d = 0; d < 4; d++) TEST_ASSERT_TRUE(seen[d]);
}

static void test_colon_follows_colon_var(void)
{
    put_on_display(1, 2, true, 3, 4);
    tick17();
    TEST_ASSERT_EQUAL(GPIO_PIN_SET, fake_gpio_get(COLON_GPIO_Port, COLON_Pin));
    put_on_display(1, 2, false, 3, 4);
    tick17();
    TEST_ASSERT_EQUAL(GPIO_PIN_RESET, fake_gpio_get(COLON_GPIO_Port, COLON_Pin));
}

/* ---------- LED blinking ---------- */

static void test_blinking_led_toggles_every_51_ticks(void)
{
    infra_blink = 1;
    int toggles_at[4], n = 0;
    uint32_t prev = 0;
    for (int t = 1; t <= 220 && n < 4; t++) {
        tick17();
        uint32_t c = fake_gpio_toggle_count(LED3_GPIO_Port, LED3_Pin);
        if (c != prev) toggles_at[n++] = t;
        prev = c;
    }
    TEST_ASSERT_EQUAL_INT(4, n);
    TEST_ASSERT_EQUAL_INT(51, toggles_at[2] - toggles_at[1]);   /* counter > 50 -> 51 ticks = 255 ms */
    TEST_ASSERT_EQUAL_INT(51, toggles_at[3] - toggles_at[2]);
    TEST_ASSERT_EQUAL_UINT32(0, fake_gpio_toggle_count(LED1_GPIO_Port, LED1_Pin));
    TEST_ASSERT_EQUAL_UINT32(0, fake_gpio_toggle_count(LED2_GPIO_Port, LED2_Pin));
}

/* ---------- ON/OFF long press ---------- */

static void test_holding_on_off_for_3s_requests_stop(void)
{
    fake_gpio_set_input(BUTTON_ON_OFF_GPIO_Port, BUTTON_ON_OFF_Pin, PRESSED);
    for (int t = 0; t < ON_OFF_TIMER - 1; t++) tick17();
    TEST_ASSERT_FALSE(machine_stop);
    tick17();
    TEST_ASSERT_TRUE(machine_stop);
}

static void test_releasing_on_off_restarts_the_3s_window(void)
{
    fake_gpio_set_input(BUTTON_ON_OFF_GPIO_Port, BUTTON_ON_OFF_Pin, PRESSED);
    for (int t = 0; t < ON_OFF_TIMER - 10; t++) tick17();
    fake_gpio_set_input(BUTTON_ON_OFF_GPIO_Port, BUTTON_ON_OFF_Pin, NOT_PRESSED);
    tick17();
    TEST_ASSERT_EQUAL_UINT16(0, on_off_timer);
    fake_gpio_set_input(BUTTON_ON_OFF_GPIO_Port, BUTTON_ON_OFF_Pin, PRESSED);
    for (int t = 0; t < ON_OFF_TIMER - 10; t++) tick17();
    TEST_ASSERT_FALSE(machine_stop);
}

/* ---------- TIM16 stopwatch ---------- */

static void test_stopwatch_counts_down_to_zero(void)
{
    stoper = 2;
    tick16();
    TEST_ASSERT_EQUAL_UINT16(1, stoper);
    tick16();
    tick16();
    TEST_ASSERT_EQUAL_UINT16(0, stoper);
}

static void test_other_timers_do_not_touch_stopwatch(void)
{
    stoper = 5;
    tick17();
    tick14();
    TEST_ASSERT_EQUAL_UINT16(5, stoper);
}

/* ---------- TIM14 infra heater PWM ---------- */

static int infra_on_ticks(uint8_t power, int ticks)
{
    power_value = power;
    int on = 0;
    for (int t = 0; t < ticks; t++) {
        tick14();
        on += fake_gpio_get(INFRA_OUT_GPIO_Port, INFRA_OUT_Pin);
    }
    return on;
}

static void test_infra_off_keeps_output_low(void)
{
    TEST_ASSERT_EQUAL_INT(0, infra_on_ticks(0, 100));
}

static void test_infra_duty_cycle_follows_power_value(void)
{
    for (uint8_t p = 1; p < INFRA_MAX; p++) {
        infra_on_ticks(0, 1);                       /* reset the PWM phase */
        TEST_ASSERT_EQUAL_INT_MESSAGE(p * 10, infra_on_ticks(p, 100), "power level");
    }
}

static void test_KNOWN_BUG_infra_max_power_is_full_duty(void)
{
    KNOWN_BUG("power_value = INFRA_MAX (10) gives 10/11 duty (period becomes 11 ticks) "
              "instead of the 100% promised by the comment in tim.c");
    infra_on_ticks(0, 1);
    TEST_ASSERT_EQUAL_INT(110, infra_on_ticks(INFRA_MAX, 110));
}

/* ---------- TIM3 motor-hour accounting ---------- */

static uint32_t stored_counter(uint8_t type)
{
    uint32_t v = 0;
    for (int b = 0; b < 4; b++)
        v |= (uint32_t)i2c_sim_eeprom_get(MTRHRMEMBLOCK, (uint8_t)(type * MTRHR_SLOT_SIZE + b)) << (8 * b);
    return v;
}

static void test_tim3_counts_seconds_of_active_outputs(void)
{
    for (int b = 0; b < 30; b++) i2c_sim_eeprom_set(MTRHRMEMBLOCK, (uint8_t)b, 0);
    mtrh_measure(true);                              /* loads zeros */

    roller_driver(1, 0, 0, 'L', 3);                  /* drum on */
    for (int s = 0; s < 10; s++) tick3();
    led_infra_state(1);                              /* infra on (taken from its LED) */
    for (int s = 0; s < 4; s++) tick3();
    roller_driver(0, 0, 1, 'L', 0);                  /* only collagen */
    for (int s = 0; s < 3; s++) tick3();

    mtrh_measure(false);                             /* persists */
    TEST_ASSERT_EQUAL_UINT32(14, stored_counter(MTRHR_EE_MOTOR));
    TEST_ASSERT_EQUAL_UINT32(7,  stored_counter(MTRHR_EE_INFRA));
    TEST_ASSERT_EQUAL_UINT32(3,  stored_counter(MTRHR_EE_KOLAG));
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_init_functions_configure_expected_periods);
    RUN_TEST(test_buzzer_single_beep);
    RUN_TEST(test_buzzer_double_and_triple_beep);
    RUN_TEST(test_buzzer_on_time_is_about_100ms);
    RUN_TEST(test_display_timer_counts_down_and_beeps_before_zero);
    RUN_TEST(test_display_handler_cycles_through_four_digits);
    RUN_TEST(test_colon_follows_colon_var);
    RUN_TEST(test_blinking_led_toggles_every_51_ticks);
    RUN_TEST(test_holding_on_off_for_3s_requests_stop);
    RUN_TEST(test_releasing_on_off_restarts_the_3s_window);
    RUN_TEST(test_stopwatch_counts_down_to_zero);
    RUN_TEST(test_other_timers_do_not_touch_stopwatch);
    RUN_TEST(test_infra_off_keeps_output_low);
    RUN_TEST(test_infra_duty_cycle_follows_power_value);
    RUN_TEST(test_KNOWN_BUG_infra_max_power_is_full_duty);
    RUN_TEST(test_tim3_counts_seconds_of_active_outputs);
    return UNITY_END();
}
