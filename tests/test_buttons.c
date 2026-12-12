/* buttons.c: edge detection + debounce of the seven front-panel buttons */
#include "test_support.h"
#include "buttons.h"

void setUp(void)
{
    test_reset_all();
    test_buttons_settle();
}
void tearDown(void) {}

typedef bool (*button_fn_t)(void);
typedef struct {
    const char   *name;
    button_fn_t   fn;
    GPIO_TypeDef *port;
    uint16_t      pin;
} button_case_t;

static const button_case_t buttons[] = {
    { "on_off",   on_off_button_state,   BUTTON_ON_OFF_GPIO_Port,   BUTTON_ON_OFF_Pin },
    { "infra",    infra_button_state,    BUTTON_INFRA_GPIO_Port,    BUTTON_INFRA_Pin },
    { "collagen", collagen_button_state, BUTTON_COLLAGEN_GPIO_Port, BUTTON_COLLAGEN_Pin },
    { "plus",     plus_button_state,     BUTTON_PLUS_GPIO_Port,     BUTTON_PLUS_Pin },
    { "minus",    minus_button_state,    BUTTON_MINUS_GPIO_Port,    BUTTON_MINUS_Pin },
    { "up",       up_button_state,       BUTTON_UP_GPIO_Port,       BUTTON_UP_Pin },
    { "down",     down_button_state,     BUTTON_DOWN_GPIO_Port,     BUTTON_DOWN_Pin },
};
#define N_BUTTONS (sizeof buttons / sizeof buttons[0])
#define RELEASE_CALLS_TO_REARM (65536 - DEBOUNCE_DELAY)   /* 2000 */

static void press(const button_case_t *b)   { fake_gpio_set_input(b->port, b->pin, PRESSED); }
static void release(const button_case_t *b) { fake_gpio_set_input(b->port, b->pin, NOT_PRESSED); }

static void test_released_button_reports_false(void)
{
    for (unsigned i = 0; i < N_BUTTONS; i++)
        TEST_ASSERT_FALSE_MESSAGE(buttons[i].fn(), buttons[i].name);
    TEST_ASSERT_EQUAL_UINT16(0, buzzer_timer);
}

static void test_press_reports_true_once_and_beeps(void)
{
    for (unsigned i = 0; i < N_BUTTONS; i++) {
        buzzer_timer = 0;
        press(&buttons[i]);
        TEST_ASSERT_TRUE_MESSAGE(buttons[i].fn(), buttons[i].name);
        TEST_ASSERT_EQUAL_UINT16_MESSAGE(100 / 5, buzzer_timer, buttons[i].name);
        /* holding the button does not repeat the event */
        for (int k = 0; k < 5000; k++)
            TEST_ASSERT_FALSE_MESSAGE(buttons[i].fn(), buttons[i].name);
        release(&buttons[i]);
    }
}

static void test_rearms_after_exactly_2000_released_calls(void)
{
    for (unsigned i = 0; i < N_BUTTONS; i++) {
        press(&buttons[i]);
        TEST_ASSERT_TRUE(buttons[i].fn());
        release(&buttons[i]);
        for (int k = 0; k < RELEASE_CALLS_TO_REARM - 1; k++)
            TEST_ASSERT_FALSE(buttons[i].fn());
        press(&buttons[i]);
        TEST_ASSERT_FALSE_MESSAGE(buttons[i].fn(), "re-armed one call too early");
        release(&buttons[i]);
        TEST_ASSERT_FALSE(buttons[i].fn());          /* 2000th released call */
        press(&buttons[i]);
        TEST_ASSERT_TRUE_MESSAGE(buttons[i].fn(), buttons[i].name);
        release(&buttons[i]);
        test_buttons_settle();
    }
}

static void test_bounce_while_pressed_does_not_rearm(void)
{
    const button_case_t *b = &buttons[0];
    press(b);
    TEST_ASSERT_TRUE(b->fn());
    /* contact bounce: short releases do not let a second press through */
    for (int k = 0; k < 50; k++) {
        release(b);
        TEST_ASSERT_FALSE(b->fn());
        press(b);
        TEST_ASSERT_FALSE(b->fn());
    }
}

static void test_buttons_are_debounced_independently(void)
{
    press(&buttons[1]);                 /* infra */
    TEST_ASSERT_TRUE(buttons[1].fn());
    press(&buttons[3]);                 /* plus, while infra is still locked */
    TEST_ASSERT_TRUE(buttons[3].fn());
    TEST_ASSERT_FALSE(buttons[1].fn());
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_released_button_reports_false);
    RUN_TEST(test_press_reports_true_once_and_beeps);
    RUN_TEST(test_rearms_after_exactly_2000_released_calls);
    RUN_TEST(test_bounce_while_pressed_does_not_rearm);
    RUN_TEST(test_buttons_are_debounced_independently);
    return UNITY_END();
}
