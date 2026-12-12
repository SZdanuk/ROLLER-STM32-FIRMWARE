/* user_rtc.c: bit-banged I2C master + RTC helpers, checked against the bus simulator */
#include "test_support.h"
#include "user_rtc.h"

void setUp(void) { test_reset_all(); }
void tearDown(void) {}

static void test_tx_returns_ack_for_present_device(void)
{
    i2c_start();
    TEST_ASSERT_EQUAL(0, i2c_tx(RTC_I2C_ADDRESS));
    i2c_stop();
    TEST_ASSERT_EQUAL_UINT32(1, i2c_sim_start_count());
    TEST_ASSERT_EQUAL_UINT32(1, i2c_sim_stop_count());
}

static void test_tx_returns_nack_for_absent_device(void)
{
    i2c_start();
    TEST_ASSERT_EQUAL(1, i2c_tx(0x90));
    i2c_stop();
    TEST_ASSERT_EQUAL_UINT32(1, i2c_sim_nack_count());
}

static void test_bus_is_released_after_stop(void)
{
    i2c_start();
    i2c_tx(RTC_I2C_ADDRESS);
    i2c_tx(0x05);
    i2c_stop();
    TEST_ASSERT_EQUAL(GPIO_PIN_SET, HAL_GPIO_ReadPin(RTC_SDA_GPIO_Port, RTC_SDA_Pin));
    TEST_ASSERT_EQUAL(GPIO_PIN_SET, HAL_GPIO_ReadPin(RTC_SCL_GPIO_Port, RTC_SCL_Pin));
}

static void test_rx_reads_bytes_msb_first(void)
{
    i2c_sim_rtc[0] = 0xA5;
    i2c_sim_rtc[1] = 0x3C;
    i2c_start(); i2c_tx(RTC_I2C_ADDRESS); i2c_tx(0x00);
    i2c_start(); i2c_tx(RTC_I2C_ADDRESS + 1);
    TEST_ASSERT_EQUAL_HEX8(0xA5, i2c_rx(1));      /* ACK: keep reading */
    TEST_ASSERT_EQUAL_HEX8(0x3C, i2c_rx(0));      /* NACK: last byte */
    i2c_stop();
}

static void test_rtc_set_writes_bcd_time_and_restarts_oscillator(void)
{
    i2c_sim_rtc[0] = 0x80;                        /* clock halted */
    rtc_set(12, 34);
    TEST_ASSERT_EQUAL_HEX8(0x00, i2c_sim_rtc[0]); /* CH bit cleared, seconds = 0 */
    TEST_ASSERT_EQUAL_HEX8(0x34, i2c_sim_rtc[1]);
    TEST_ASSERT_EQUAL_HEX8(0x12, i2c_sim_rtc[2]);
}

static void test_rtc_set_bcd_edge_values(void)
{
    const uint8_t h[] = { 0, 9, 10, 19, 23 };
    const uint8_t m[] = { 0, 9, 10, 45, 59 };
    for (unsigned i = 0; i < sizeof h; i++) {
        rtc_set(h[i], m[i]);
        TEST_ASSERT_EQUAL_HEX8(((h[i] / 10) << 4) | (h[i] % 10), i2c_sim_rtc[2]);
        TEST_ASSERT_EQUAL_HEX8(((m[i] / 10) << 4) | (m[i] % 10), i2c_sim_rtc[1]);
    }
}

static void test_rtc_get_and_display_shows_hh_colon_mm(void)
{
    i2c_sim_rtc[0] = 0x17;    /* seconds */
    i2c_sim_rtc[1] = 0x59;    /* minutes */
    i2c_sim_rtc[2] = 0x23;    /* hours, 24h mode */
    rtc_get_and_display();
    TEST_ASSERT_EQUAL_UINT8(2, disp_0);
    TEST_ASSERT_EQUAL_UINT8(3, disp_1);
    TEST_ASSERT_TRUE(colon_var);
    TEST_ASSERT_EQUAL_UINT8(5, disp_2);
    TEST_ASSERT_EQUAL_UINT8(9, disp_3);
}

static void test_rtc_get_and_display_leaves_bus_usable(void)
{
    i2c_sim_rtc[1] = 0x59;
    i2c_sim_rtc[2] = 0x23;
    i2c_sim_rtc[3] = 0x05;    /* day of week: bit 7 = 0 */
    rtc_get_and_display();
    uint32_t stops = i2c_sim_stop_count();
    TEST_ASSERT_EQUAL(GPIO_PIN_SET, HAL_GPIO_ReadPin(RTC_SDA_GPIO_Port, RTC_SDA_Pin));
    TEST_ASSERT_EQUAL_UINT32(1, stops);
}

static void test_KNOWN_BUG_rtc_read_returns_current_time(void)
{
    KNOWN_BUG("rtc_read() never sets the register pointer and NACKs every byte "
              "(the source itself says it does not work); rtc_get_and_display() is the working path");
    i2c_sim_rtc[1] = 0x42;
    i2c_sim_rtc[2] = 0x07;
    rtc_time_t t = rtc_read();
    TEST_ASSERT_EQUAL_UINT8(7, t.hours);
    TEST_ASSERT_EQUAL_UINT8(42, t.minutes);
}

static void test_scl_to_output_sets_moder14_to_general_output(void)
{
    RTC_SCL_GPIO_Port->MODER = 0xFFFFFFFFu;
    i2c_scl_to_output();
    TEST_ASSERT_EQUAL_HEX32(0x1u, (RTC_SCL_GPIO_Port->MODER >> 28) & 0x3u);
    i2c_scl_to_input();
    TEST_ASSERT_EQUAL_HEX32(0x0u, (RTC_SCL_GPIO_Port->MODER >> 28) & 0x3u);
}

static void test_KNOWN_BUG_sda_to_output_sets_moder15_to_output(void)
{
    KNOWN_BUG("i2c_sda_to_output() clears both MODER15 bits, i.e. configures SDA as INPUT "
              "(currently unused, but would break the bus if called)");
    RTC_SDA_GPIO_Port->MODER = 0;
    i2c_sda_to_output();
    TEST_ASSERT_EQUAL_HEX32(0x1u, (RTC_SDA_GPIO_Port->MODER >> 30) & 0x3u);
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_tx_returns_ack_for_present_device);
    RUN_TEST(test_tx_returns_nack_for_absent_device);
    RUN_TEST(test_bus_is_released_after_stop);
    RUN_TEST(test_rx_reads_bytes_msb_first);
    RUN_TEST(test_rtc_set_writes_bcd_time_and_restarts_oscillator);
    RUN_TEST(test_rtc_set_bcd_edge_values);
    RUN_TEST(test_rtc_get_and_display_shows_hh_colon_mm);
    RUN_TEST(test_rtc_get_and_display_leaves_bus_usable);
    RUN_TEST(test_KNOWN_BUG_rtc_read_returns_current_time);
    RUN_TEST(test_scl_to_output_sets_moder14_to_general_output);
    RUN_TEST(test_KNOWN_BUG_sda_to_output_sets_moder15_to_output);
    return UNITY_END();
}
