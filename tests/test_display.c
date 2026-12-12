/* display.c: 4-digit 7-segment multiplexing, glyph table, spinner animation */
#include "test_support.h"
#include "display.h"
#include <stdio.h>

void setUp(void) { test_reset_all(); }
void tearDown(void) {}

/* The display handler in tim.c drives it like this: digit active low, segments active high. */
static const disp_level_type_t TRIG = { .digit = LOW, .value = HIGH };

static uint8_t render(uint8_t value)
{
    display(TRIG, 0, value);
    return test_segments_lit();
}

typedef struct { uint8_t value; uint8_t segments; } glyph_t;

static const glyph_t glyphs[] = {
    { 0,   SEG_A | SEG_B | SEG_C | SEG_D | SEG_E | SEG_F },
    { 1,   SEG_B | SEG_C },
    { 2,   SEG_A | SEG_B | SEG_D | SEG_E | SEG_G },
    { 3,   SEG_A | SEG_B | SEG_C | SEG_D | SEG_G },
    { 4,   SEG_B | SEG_C | SEG_F | SEG_G },
    { 5,   SEG_A | SEG_C | SEG_D | SEG_F | SEG_G },
    { 6,   SEG_A | SEG_C | SEG_D | SEG_E | SEG_F | SEG_G },
    { 7,   SEG_A | SEG_B | SEG_C },
    { 8,   SEG_A | SEG_B | SEG_C | SEG_D | SEG_E | SEG_F | SEG_G },
    { 9,   SEG_A | SEG_B | SEG_C | SEG_D | SEG_F | SEG_G },
    { 't', SEG_D | SEG_E | SEG_F | SEG_G },
    { 'C', SEG_A | SEG_D | SEG_E | SEG_F },
    { 'O', SEG_A | SEG_B | SEG_C | SEG_D | SEG_E | SEG_F },
    { 'o', SEG_C | SEG_D | SEG_E | SEG_G },
    { 'F', SEG_A | SEG_E | SEG_F | SEG_G },
    { 'P', SEG_A | SEG_B | SEG_E | SEG_F | SEG_G },
    { 'n', SEG_C | SEG_E | SEG_G },
    { 'r', SEG_E | SEG_G },
    { 'S', SEG_A | SEG_C | SEG_D | SEG_F | SEG_G },
    { 'l', SEG_E | SEG_F },
    { 'L', SEG_D | SEG_E | SEG_F },
    { 'E', SEG_A | SEG_D | SEG_E | SEG_F | SEG_G },
    { 'b', SEG_C | SEG_D | SEG_E | SEG_F | SEG_G },
    { '-', SEG_G },
    { ' ', 0 },
    { 33,  SEG_D },                     /* progress bar 1/3 */
    { 66,  SEG_D | SEG_G },             /* progress bar 2/3 */
    { 100, SEG_A | SEG_D | SEG_G },     /* progress bar 3/3 */
    { 201, SEG_C },                     /* spinner frames */
    { 202, SEG_D },
    { 203, SEG_E },
    { 204, SEG_G },
};

static void test_every_glyph_lights_the_expected_segments(void)
{
    char msg[32];
    for (unsigned i = 0; i < sizeof glyphs / sizeof glyphs[0]; i++) {
        snprintf(msg, sizeof msg, "glyph value %u", glyphs[i].value);
        TEST_ASSERT_EQUAL_HEX8_MESSAGE(glyphs[i].segments, render(glyphs[i].value), msg);
    }
}

static void test_unknown_value_blanks_the_digit(void)
{
    render(8);
    TEST_ASSERT_EQUAL_HEX8(0, render('Z'));
    TEST_ASSERT_EQUAL_HEX8(0, render(10));
}

static void test_inverted_polarity_inverts_every_segment(void)
{
    const disp_level_type_t inv = { .digit = HIGH, .value = LOW };
    display(inv, 0, 1);
    TEST_ASSERT_EQUAL_HEX8((uint8_t)~(SEG_B | SEG_C), test_segments_lit());
}

static uint8_t active_low_digits(void)
{
    uint8_t d = 0;
    if (!fake_gpio_get(CY_1_GPIO_Port, CY_1_Pin)) d |= 1;
    if (!fake_gpio_get(CY_2_GPIO_Port, CY_2_Pin)) d |= 2;
    if (!fake_gpio_get(CY_3_GPIO_Port, CY_3_Pin)) d |= 4;
    if (!fake_gpio_get(CY_4_GPIO_Port, CY_4_Pin)) d |= 8;
    return d;
}

static void test_exactly_one_digit_is_enabled_per_call(void)
{
    for (uint8_t digit = 0; digit < 4; digit++) {
        display(TRIG, digit, 8);
        TEST_ASSERT_EQUAL_HEX8(1u << digit, active_low_digits());
    }
}

static void test_digit_select_clear_disables_all_digits(void)
{
    display(TRIG, 2, 8);
    digit_select_clear(TRIG.digit);
    TEST_ASSERT_EQUAL_HEX8(0, active_low_digits());
}

static void test_put_on_display_only_stores_the_frame(void)
{
    put_on_display('P', ' ', true, 1, 7);
    TEST_ASSERT_EQUAL_UINT8('P', disp_0);
    TEST_ASSERT_EQUAL_UINT8(' ', disp_1);
    TEST_ASSERT_EQUAL_UINT8(1, disp_2);
    TEST_ASSERT_EQUAL_UINT8(7, disp_3);
    TEST_ASSERT_TRUE(colon_var);
}

static void test_dot_follows_requested_level(void)
{
    dot(true);
    TEST_ASSERT_EQUAL(GPIO_PIN_SET, fake_gpio_get(SEG_DOT_GPIO_Port, SEG_DOT_Pin));
    dot(false);
    TEST_ASSERT_EQUAL(GPIO_PIN_RESET, fake_gpio_get(SEG_DOT_GPIO_Port, SEG_DOT_Pin));
}

/* ROTATION_DIRECTION_ANIMATION: '*' spins C->D->E->G, '+' spins G->E->D->C,
 * each frame is held for 8 refreshes (j = 2, 4*j). */
static void check_spinner(uint8_t symbol, const uint8_t order[4])
{
    uint8_t seq[96];
    for (int k = 0; k < 96; k++) seq[k] = render(symbol);

    /* align on the first frame change */
    int start = 1;
    while (seq[start] == seq[start - 1]) start++;

    int frame = -1;
    for (int f = 0; f < 4; f++) if (seq[start] == order[f]) frame = f;
    TEST_ASSERT_TRUE_MESSAGE(frame >= 0, "unexpected spinner frame");

    for (int k = start; k + 8 <= 96; k += 8) {
        for (int h = 0; h < 8; h++)
            TEST_ASSERT_EQUAL_HEX8(order[frame], seq[k + h]);
        frame = (frame + 1) % 4;
    }
}

static void test_star_spins_clockwise(void)
{
    const uint8_t order[4] = { SEG_C, SEG_D, SEG_E, SEG_G };
    check_spinner('*', order);
}

static void test_plus_spins_counter_clockwise(void)
{
    const uint8_t order[4] = { SEG_G, SEG_E, SEG_D, SEG_C };
    check_spinner('+', order);
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_every_glyph_lights_the_expected_segments);
    RUN_TEST(test_unknown_value_blanks_the_digit);
    RUN_TEST(test_inverted_polarity_inverts_every_segment);
    RUN_TEST(test_exactly_one_digit_is_enabled_per_call);
    RUN_TEST(test_digit_select_clear_disables_all_digits);
    RUN_TEST(test_put_on_display_only_stores_the_frame);
    RUN_TEST(test_dot_follows_requested_level);
    RUN_TEST(test_star_spins_clockwise);
    RUN_TEST(test_plus_spins_counter_clockwise);
    return UNITY_END();
}
