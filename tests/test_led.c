/* led.c: LED state helpers (ON / OFF / BLINK) */
#include "test_support.h"
#include "led.h"

void setUp(void) { test_reset_all(); }
void tearDown(void) {}

typedef uint8_t (*led_fn_t)(uint8_t);

typedef struct {
    const char   *name;
    led_fn_t      fn;
    GPIO_TypeDef *port;
    uint16_t      pin;
    uint8_t      *blink_flag;
} led_case_t;

static const led_case_t leds[] = {
    { "infra",    led_infra_state,    LED3_GPIO_Port, LED3_Pin, &infra_blink },
    { "collagen", led_collagen_state, LED1_GPIO_Port, LED1_Pin, &collagen_blink },
    { "on_off",   led_on_off_state,   LED2_GPIO_Port, LED2_Pin, &on_off_blink },
};
#define N_LEDS (sizeof leds / sizeof leds[0])

static void test_state_1_turns_led_on_and_stops_blinking(void)
{
    for (unsigned i = 0; i < N_LEDS; i++) {
        *leds[i].blink_flag = 1;
        TEST_ASSERT_EQUAL_UINT8_MESSAGE(0, leds[i].fn(1), leds[i].name);
        TEST_ASSERT_EQUAL_MESSAGE(GPIO_PIN_SET, fake_gpio_get(leds[i].port, leds[i].pin), leds[i].name);
        TEST_ASSERT_EQUAL_UINT8_MESSAGE(0, *leds[i].blink_flag, leds[i].name);
    }
}

static void test_state_0_turns_led_off_and_stops_blinking(void)
{
    for (unsigned i = 0; i < N_LEDS; i++) {
        leds[i].fn(1);
        *leds[i].blink_flag = 1;
        TEST_ASSERT_EQUAL_UINT8_MESSAGE(0, leds[i].fn(0), leds[i].name);
        TEST_ASSERT_EQUAL_MESSAGE(GPIO_PIN_RESET, fake_gpio_get(leds[i].port, leds[i].pin), leds[i].name);
        TEST_ASSERT_EQUAL_UINT8_MESSAGE(0, *leds[i].blink_flag, leds[i].name);
    }
}

static void test_blink_sets_flag_without_touching_the_pin(void)
{
    for (unsigned i = 0; i < N_LEDS; i++) {
        uint32_t writes = fake_gpio_write_count(leds[i].port, leds[i].pin);
        TEST_ASSERT_EQUAL_UINT8_MESSAGE(1, leds[i].fn(BLINK), leds[i].name);
        TEST_ASSERT_EQUAL_UINT8_MESSAGE(1, *leds[i].blink_flag, leds[i].name);
        TEST_ASSERT_EQUAL_UINT32_MESSAGE(writes, fake_gpio_write_count(leds[i].port, leds[i].pin), leds[i].name);
    }
}

static void test_unknown_state_is_ignored(void)
{
    for (unsigned i = 0; i < N_LEDS; i++) {
        leds[i].fn(1);
        uint32_t writes = fake_gpio_write_count(leds[i].port, leds[i].pin);
        TEST_ASSERT_EQUAL_UINT8_MESSAGE(0, leds[i].fn(7), leds[i].name);
        TEST_ASSERT_EQUAL_MESSAGE(GPIO_PIN_SET, fake_gpio_get(leds[i].port, leds[i].pin), leds[i].name);
        TEST_ASSERT_EQUAL_UINT32_MESSAGE(writes, fake_gpio_write_count(leds[i].port, leds[i].pin), leds[i].name);

        leds[i].fn(BLINK);
        TEST_ASSERT_EQUAL_UINT8_MESSAGE(1, leds[i].fn(7), leds[i].name);   /* keeps blinking */
    }
}

static void test_leds_are_independent(void)
{
    led_infra_state(1);
    led_collagen_state(0);
    led_on_off_state(BLINK);
    TEST_ASSERT_EQUAL(GPIO_PIN_SET,   fake_gpio_get(LED3_GPIO_Port, LED3_Pin));
    TEST_ASSERT_EQUAL(GPIO_PIN_RESET, fake_gpio_get(LED1_GPIO_Port, LED1_Pin));
    TEST_ASSERT_EQUAL_UINT8(0, infra_blink);
    TEST_ASSERT_EQUAL_UINT8(0, collagen_blink);
    TEST_ASSERT_EQUAL_UINT8(1, on_off_blink);
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_state_1_turns_led_on_and_stops_blinking);
    RUN_TEST(test_state_0_turns_led_off_and_stops_blinking);
    RUN_TEST(test_blink_sets_flag_without_touching_the_pin);
    RUN_TEST(test_unknown_state_is_ignored);
    RUN_TEST(test_leds_are_independent);
    return UNITY_END();
}
