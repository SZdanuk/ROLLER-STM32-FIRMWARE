/* machine_driver.c: outputs, motor-hour counters (EEPROM), time factor, STOP/pause */
#include "test_support.h"
#include "machine_driver.h"
#include "massage.h"
#include "eeprom.h"
#include "tim.h"
#include "buttons.h"

void setUp(void)
{
    test_reset_all();
    MX_TIM1_Init();
    MX_TIM3_Init();
    MX_TIM14_Init();
    MX_TIM16_Init();
    MX_TIM17_Init();
    test_buttons_settle();
}
void tearDown(void) { fake_delay_set_hook(NULL); }

/* ---------- roller_driver ---------- */

static void test_roller_driver_full_start(void)
{
    roller_driver(1, 5, 1, 'P', 4);
    TEST_ASSERT_EQUAL(GPIO_PIN_SET, fake_gpio_get(ON_OFF_OUT_GPIO_Port, ON_OFF_OUT_Pin));
    TEST_ASSERT_TRUE(fake_tim_base_running(TIM14));            /* infra PWM tick */
    TEST_ASSERT_EQUAL(GPIO_PIN_SET, fake_gpio_get(COLLAGEN_OUT_GPIO_Port, COLLAGEN_OUT_Pin));
    TEST_ASSERT_EQUAL(GPIO_PIN_SET, fake_gpio_get(LED1_GPIO_Port, LED1_Pin)); /* collagen LED */
    TEST_ASSERT_EQUAL(GPIO_PIN_SET, fake_gpio_get(KIER_OUT_GPIO_Port, KIER_OUT_Pin)); /* 'P' */
    TEST_ASSERT_TRUE(fake_tim_pwm_running(TIM1, TIM_CHANNEL_3));
    TEST_ASSERT_EQUAL_UINT32(4 * 20, TIM1->CCR3);
}

static void test_roller_driver_full_stop(void)
{
    roller_driver(1, 5, 1, 'P', 4);
    HAL_GPIO_WritePin(INFRA_OUT_GPIO_Port, INFRA_OUT_Pin, GPIO_PIN_SET);
    roller_driver(0, 0, 0, 'L', 0);
    TEST_ASSERT_EQUAL(GPIO_PIN_RESET, fake_gpio_get(ON_OFF_OUT_GPIO_Port, ON_OFF_OUT_Pin));
    TEST_ASSERT_FALSE(fake_tim_base_running(TIM14));
    TEST_ASSERT_EQUAL(GPIO_PIN_RESET, fake_gpio_get(INFRA_OUT_GPIO_Port, INFRA_OUT_Pin));
    TEST_ASSERT_EQUAL(GPIO_PIN_RESET, fake_gpio_get(COLLAGEN_OUT_GPIO_Port, COLLAGEN_OUT_Pin));
    TEST_ASSERT_EQUAL(GPIO_PIN_RESET, fake_gpio_get(LED1_GPIO_Port, LED1_Pin));
    TEST_ASSERT_EQUAL(GPIO_PIN_RESET, fake_gpio_get(KIER_OUT_GPIO_Port, KIER_OUT_Pin)); /* 'L' */
    TEST_ASSERT_FALSE(fake_tim_pwm_running(TIM1, TIM_CHANNEL_3));
    TEST_ASSERT_EQUAL_UINT32(0, TIM1->CCR3);
}

static void test_roller_driver_values_above_1_leave_relays_unchanged(void)
{
    roller_driver(1, 0, 1, 'L', 0);
    roller_driver(2, 0, 2, 'L', 0);
    TEST_ASSERT_EQUAL(GPIO_PIN_SET, fake_gpio_get(ON_OFF_OUT_GPIO_Port, ON_OFF_OUT_Pin));
    TEST_ASSERT_EQUAL(GPIO_PIN_SET, fake_gpio_get(COLLAGEN_OUT_GPIO_Port, COLLAGEN_OUT_Pin));
}

static void test_roller_driver_unknown_direction_keeps_direction(void)
{
    roller_driver(1, 0, 0, 'P', 1);
    roller_driver(1, 0, 0, 'X', 1);
    TEST_ASSERT_EQUAL(GPIO_PIN_SET, fake_gpio_get(KIER_OUT_GPIO_Port, KIER_OUT_Pin));
}

static void test_roller_driver_speed_scales_pwm(void)
{
    for (uint8_t speed = 1; speed <= OBROTY_MAX; speed++) {
        roller_driver(1, 0, 0, 'L', speed);
        TEST_ASSERT_EQUAL_UINT32(speed * 20u, TIM1->CCR3);
        TEST_ASSERT_TRUE(TIM1->CCR3 <= 1000);   /* TIM1 period */
    }
}

/* ---------- unlinear_time_factor (VERSION_2: 16 exercises) ---------- */

static void test_time_factor_is_identity_for_middle_exercises(void)
{
    for (uint8_t m = 0; m < NUMBER_OF_EXERCISES - 2; m++)
        for (uint8_t f = 0; f <= 10; f++)
            TEST_ASSERT_EQUAL_UINT8(f, unlinear_time_factor(m, f));
}

static void test_time_factor_boosts_last_two_exercises(void)
{
    for (uint8_t m = NUMBER_OF_EXERCISES - 2; m < NUMBER_OF_EXERCISES; m++) {
        TEST_ASSERT_EQUAL_UINT8(1, unlinear_time_factor(m, 1));
        TEST_ASSERT_EQUAL_UINT8(4, unlinear_time_factor(m, 3));
        TEST_ASSERT_EQUAL_UINT8(6, unlinear_time_factor(m, 5));
        TEST_ASSERT_EQUAL_UINT8(7, unlinear_time_factor(m, 7));
    }
}

/* ---------- parity ---------- */

static void test_parity_bit_matches_popcount(void)
{
    for (uint8_t d = 0; d <= 9; d++)
        TEST_ASSERT_EQUAL_MESSAGE(__builtin_parity(d), parity_bit_0_9(d), "digit");
}

/* ---------- motor-hour storage ---------- */

static void test_mtrh_eeprom_round_trip(void)
{
    const uint32_t values[] = { 0, 1, 255, 256, 3600, 0x00ABCDEF, 631152000u /* 20 years in s */ };
    for (unsigned i = 0; i < sizeof values / sizeof values[0]; i++) {
        for (uint8_t type = MTRHR_EE_MOTOR; type <= MTRHR_EE_KOLAG; type++) {
            uint32_t back = 0xDEADBEEF;
            mtrh_write_eeprom(values[i] + type, type);
            mtrh_read_eeprom(&back, type);
            TEST_ASSERT_EQUAL_UINT32(values[i] + type, back);
        }
    }
}

static void test_mtrh_is_little_endian_in_motorhour_block(void)
{
    mtrh_write_eeprom(0x12345678, MTRHR_EE_INFRA);
    const uint8_t base = MTRHR_EE_INFRA * MTRHR_SLOT_SIZE;
    TEST_ASSERT_EQUAL_HEX8(0x78, i2c_sim_eeprom_get(MTRHRMEMBLOCK, base + 0));
    TEST_ASSERT_EQUAL_HEX8(0x56, i2c_sim_eeprom_get(MTRHRMEMBLOCK, base + 1));
    TEST_ASSERT_EQUAL_HEX8(0x34, i2c_sim_eeprom_get(MTRHRMEMBLOCK, base + 2));
    TEST_ASSERT_EQUAL_HEX8(0x12, i2c_sim_eeprom_get(MTRHRMEMBLOCK, base + 3));
}

static void test_mtrh_counters_do_not_overlap(void)
{
    mtrh_write_eeprom(111, MTRHR_EE_MOTOR);
    mtrh_write_eeprom(222, MTRHR_EE_INFRA);
    mtrh_write_eeprom(333, MTRHR_EE_KOLAG);
    uint32_t m, i, k;
    mtrh_read_eeprom(&m, MTRHR_EE_MOTOR);
    mtrh_read_eeprom(&i, MTRHR_EE_INFRA);
    mtrh_read_eeprom(&k, MTRHR_EE_KOLAG);
    TEST_ASSERT_EQUAL_UINT32(111, m);
    TEST_ASSERT_EQUAL_UINT32(222, i);
    TEST_ASSERT_EQUAL_UINT32(333, k);
}

static void test_KNOWN_BUG_mtrh_write_touches_only_four_bytes(void)
{
    KNOWN_BUG("mtrh_write_eeprom() loops MTRHR_SLOT_SIZE (10) times over a uint32_t: "
              "shifts by 32..72 bits are undefined behaviour and cost 6 extra EEPROM writes");
    mtrh_write_eeprom(0x12345678, MTRHR_EE_MOTOR);
    TEST_ASSERT_EQUAL_UINT32(4, i2c_sim_eeprom_byte_writes());
}

static void seed_counter(uint8_t type, uint32_t value)
{
    for (int b = 0; b < 4; b++)
        i2c_sim_eeprom_set(MTRHRMEMBLOCK, (uint8_t)(type * MTRHR_SLOT_SIZE + b), (uint8_t)(value >> (8 * b)));
}

static uint32_t stored_counter(uint8_t type)
{
    uint32_t v = 0;
    for (int b = 0; b < 4; b++)
        v |= (uint32_t)i2c_sim_eeprom_get(MTRHRMEMBLOCK, (uint8_t)(type * MTRHR_SLOT_SIZE + b)) << (8 * b);
    return v;
}

static void test_mtrh_time_update_load_count_store(void)
{
    seed_counter(MTRHR_EE_MOTOR, 1000);
    seed_counter(MTRHR_EE_INFRA, 2000);
    seed_counter(MTRHR_EE_KOLAG, 3000);

    TEST_ASSERT_FALSE(mtrh_time_update(0, 0, 0, READ));            /* load */
    for (int s = 0; s < 5; s++)  TEST_ASSERT_FALSE(mtrh_time_update(0, 0, 1, READ));
    for (int s = 0; s < 7; s++)  TEST_ASSERT_FALSE(mtrh_time_update(0, 1, 0, READ));
    for (int s = 0; s < 11; s++) TEST_ASSERT_FALSE(mtrh_time_update(1, 0, 0, READ));
    TEST_ASSERT_FALSE(mtrh_time_update(0, 0, 0, WRITE));           /* store */

    TEST_ASSERT_EQUAL_UINT32(1005, stored_counter(MTRHR_EE_MOTOR));
    TEST_ASSERT_EQUAL_UINT32(2007, stored_counter(MTRHR_EE_INFRA));
    TEST_ASSERT_EQUAL_UINT32(3011, stored_counter(MTRHR_EE_KOLAG));
}

static void test_mtrh_time_update_flags_more_than_one_counter_as_error(void)
{
    TEST_ASSERT_TRUE(mtrh_time_update(1, 1, 0, READ));
    TEST_ASSERT_TRUE(mtrh_time_update(1, 0, 1, READ));
    TEST_ASSERT_TRUE(mtrh_time_update(0, 1, 1, READ));
    TEST_ASSERT_TRUE(mtrh_time_update(1, 1, 1, READ));
}

static void test_mtrh_measure_starts_and_stops_tim3_and_persists(void)
{
    seed_counter(MTRHR_EE_MOTOR, 42);
    seed_counter(MTRHR_EE_INFRA, 0);
    seed_counter(MTRHR_EE_KOLAG, 0);
    mtrh_measure(true);
    TEST_ASSERT_TRUE(fake_tim_base_running(TIM3));
    mtrh_time_update(0, 0, 1, READ);
    mtrh_measure(false);
    TEST_ASSERT_FALSE(fake_tim_base_running(TIM3));
    TEST_ASSERT_EQUAL_UINT32(43, stored_counter(MTRHR_EE_MOTOR));
}

/* ---------- mtrh_display / mtrh_big_value_display ---------- */

static uint8_t frames[32][4];
static int     n_frames;
static void capture_frame(uint32_t ms)
{
    if (ms < 500) return;          /* eeprom_read()/write() use HAL_Delay(2) */
    if (n_frames < 32) {
        frames[n_frames][0] = disp_0; frames[n_frames][1] = disp_1;
        frames[n_frames][2] = disp_2; frames[n_frames][3] = disp_3;
        n_frames++;
    }
}

static void test_big_value_scrolls_six_digits_through_the_display(void)
{
    n_frames = 0;
    fake_delay_set_hook(capture_frame);
    mtrh_big_value_display(123456);
    TEST_ASSERT_EQUAL_INT(13, n_frames);
    const uint8_t first[4]  = { ' ', ' ', ' ', ' ' };
    const uint8_t middle[4] = { 1, 2, 3, 4 };      /* frame 5 */
    const uint8_t later[4]  = { 3, 4, 5, 6 };      /* frame 7 */
    TEST_ASSERT_EQUAL_UINT8_ARRAY(first, frames[0], 4);
    TEST_ASSERT_EQUAL_UINT8_ARRAY(middle, frames[5], 4);
    TEST_ASSERT_EQUAL_UINT8_ARRAY(later, frames[7], 4);
    TEST_ASSERT_EQUAL_UINT32(13 * 500, fake_delay_total_ms());
}

static void test_mtrh_display_does_nothing_without_key_combo(void)
{
    mtrh_display();
    TEST_ASSERT_EQUAL_UINT32(0, fake_reset_count());
    TEST_ASSERT_EQUAL_UINT32(0, fake_delay_calls());
}

static void test_mtrh_display_shows_hours_then_resets(void)
{
    seed_counter(MTRHR_EE_MOTOR, 1234u * 3600u);
    seed_counter(MTRHR_EE_INFRA, 56u * 3600u + 3599u);   /* rounds down */
    seed_counter(MTRHR_EE_KOLAG, 7u * 3600u);
    fake_gpio_set_input(BUTTON_INFRA_GPIO_Port, BUTTON_INFRA_Pin, PRESSED);
    fake_gpio_set_input(BUTTON_PLUS_GPIO_Port, BUTTON_PLUS_Pin, PRESSED);

    n_frames = 0;
    fake_delay_set_hook(capture_frame);
    fake_reset_armed = true;
    if (setjmp(fake_reset_jmp) == 0) {
        mtrh_display();
        TEST_FAIL_MESSAGE("mtrh_display() should end with NVIC_SystemReset()");
    }
    TEST_ASSERT_EQUAL_UINT32(1, fake_reset_count());
    /* frame 0 is the 1 s entry delay, then motor / infra / collagen, 5 rounds */
    TEST_ASSERT_EQUAL_INT(1 + 3 * 5, n_frames);
    const uint8_t motor[4] = { 1, 2, 3, 4 }, infra[4] = { 0, 0, 5, 6 }, kolag[4] = { 0, 0, 0, 7 };
    TEST_ASSERT_EQUAL_UINT8_ARRAY(motor, frames[1], 4);
    TEST_ASSERT_EQUAL_UINT8_ARRAY(infra, frames[2], 4);
    TEST_ASSERT_EQUAL_UINT8_ARRAY(kolag, frames[3], 4);
    /* nothing was erased */
    TEST_ASSERT_EQUAL_UINT32(0, i2c_sim_eeprom_byte_writes());
}

/* ---------- pause_and_on_off ---------- */

static void test_pause_without_press_does_nothing(void)
{
    roller_driver(1, 0, 0, 'L', 3);
    pause_and_on_off();
    TEST_ASSERT_EQUAL(GPIO_PIN_SET, fake_gpio_get(ON_OFF_OUT_GPIO_Port, ON_OFF_OUT_Pin));
    TEST_ASSERT_FALSE(go_to_main_loop);
}

static void test_pause_then_long_press_stops_the_massage(void)
{
    HAL_TIM_Base_Start_IT(&htim16);
    roller_driver(1, 5, 1, 'L', 3);
    machine_stop = true;              /* set by the 5 ms ISR after 3 s of holding ON/OFF */
    fake_gpio_set_input(BUTTON_ON_OFF_GPIO_Port, BUTTON_ON_OFF_Pin, PRESSED);

    pause_and_on_off();

    TEST_ASSERT_TRUE(go_to_main_loop);
    TEST_ASSERT_EQUAL_UINT16(100 / 5, buzzer_timer);
    TEST_ASSERT_FALSE(fake_tim_base_running(TIM16));        /* stopwatch frozen */
    TEST_ASSERT_EQUAL(GPIO_PIN_RESET, fake_gpio_get(ON_OFF_OUT_GPIO_Port, ON_OFF_OUT_Pin));
    TEST_ASSERT_EQUAL(GPIO_PIN_RESET, fake_gpio_get(COLLAGEN_OUT_GPIO_Port, COLLAGEN_OUT_Pin));
    TEST_ASSERT_FALSE(fake_tim_pwm_running(TIM1, TIM_CHANNEL_3));
    TEST_ASSERT_EQUAL_UINT8(1, on_off_blink);
    TEST_ASSERT_EQUAL_UINT8('S', disp_0);
    TEST_ASSERT_EQUAL_UINT8('t', disp_1);
    TEST_ASSERT_EQUAL_UINT8('O', disp_2);
    TEST_ASSERT_EQUAL_UINT8('P', disp_3);
}

/* ON/OFF: pressed on the 1st read, released for 2500 reads, then pressed again */
static uint32_t on_off_reads;
static int on_off_script(GPIO_TypeDef *port, uint16_t pin, uint32_t unused)
{
    if (port != BUTTON_ON_OFF_GPIO_Port || pin != BUTTON_ON_OFF_Pin) return -1;
    uint32_t n = on_off_reads++;
    if (n == 0) return PRESSED;
    if (n < 2500) return NOT_PRESSED;
    return PRESSED;
}

static void test_pause_then_second_press_resumes(void)
{
    roller_driver(1, 5, 0, 'L', 3);
    on_off_reads = 0;
    fake_gpio_set_read_hook(on_off_script);

    pause_and_on_off();

    TEST_ASSERT_FALSE(go_to_main_loop);
    TEST_ASSERT_TRUE(fake_tim_base_running(TIM16));          /* stopwatch running again */
    TEST_ASSERT_EQUAL(GPIO_PIN_SET, fake_gpio_get(ON_OFF_OUT_GPIO_Port, ON_OFF_OUT_Pin));
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_roller_driver_full_start);
    RUN_TEST(test_roller_driver_full_stop);
    RUN_TEST(test_roller_driver_values_above_1_leave_relays_unchanged);
    RUN_TEST(test_roller_driver_unknown_direction_keeps_direction);
    RUN_TEST(test_roller_driver_speed_scales_pwm);
    RUN_TEST(test_time_factor_is_identity_for_middle_exercises);
    RUN_TEST(test_time_factor_boosts_last_two_exercises);
    RUN_TEST(test_parity_bit_matches_popcount);
    RUN_TEST(test_mtrh_eeprom_round_trip);
    RUN_TEST(test_mtrh_is_little_endian_in_motorhour_block);
    RUN_TEST(test_mtrh_counters_do_not_overlap);
    RUN_TEST(test_KNOWN_BUG_mtrh_write_touches_only_four_bytes);
    RUN_TEST(test_mtrh_time_update_load_count_store);
    RUN_TEST(test_mtrh_time_update_flags_more_than_one_counter_as_error);
    RUN_TEST(test_mtrh_measure_starts_and_stops_tim3_and_persists);
    RUN_TEST(test_big_value_scrolls_six_digits_through_the_display);
    RUN_TEST(test_mtrh_display_does_nothing_without_key_combo);
    RUN_TEST(test_mtrh_display_shows_hours_then_resets);
    RUN_TEST(test_pause_without_press_does_nothing);
    RUN_TEST(test_pause_then_long_press_stops_the_massage);
    RUN_TEST(test_pause_then_second_press_resumes);
    return UNITY_END();
}
