/*
 * eeprom.c on top of the real bit-banged I2C driver (user_rtc.c), talking to
 * the simulated 24LC16B on the I2C bus simulator.
 */
#include "test_support.h"
#include "eeprom.h"
#include "massage.h"
#include <string.h>

void setUp(void) { test_reset_all(); test_buttons_settle(); }
void tearDown(void) {}

static void test_write_then_read_single_byte(void)
{
    TEST_ASSERT_EQUAL_UINT8(0, eeprom_write(0x42, TIME_MEMBLOCK, 0x5A));
    TEST_ASSERT_EQUAL_HEX8(0x5A, i2c_sim_eeprom_get(TIME_MEMBLOCK, 0x42));
    TEST_ASSERT_EQUAL_HEX8(0x5A, eeprom_read(0x42, TIME_MEMBLOCK));
    TEST_ASSERT_EQUAL_UINT32(1, i2c_sim_eeprom_byte_writes());
}

static void test_memory_block_selects_upper_address_bits(void)
{
    for (uint8_t block = 0; block < 8; block++)
        TEST_ASSERT_EQUAL_UINT8(0, eeprom_write(0x10, block, (uint8_t)(0xB0 + block)));
    for (uint8_t block = 0; block < 8; block++) {
        TEST_ASSERT_EQUAL_HEX8(0xB0 + block, i2c_sim_eeprom_get(block, 0x10));
        TEST_ASSERT_EQUAL_HEX8(0xB0 + block, eeprom_read(0x10, block));
    }
}

static void test_all_byte_values_round_trip(void)
{
    for (int v = 0; v < 256; v++) {
        eeprom_write((uint8_t)v, ERRS_MEMBLOCK, (uint8_t)v);
    }
    for (int v = 0; v < 256; v++)
        TEST_ASSERT_EQUAL_HEX8(v, eeprom_read((uint8_t)v, ERRS_MEMBLOCK));
}

static void test_every_transfer_is_properly_framed(void)
{
    eeprom_write(1, 0, 1);
    eeprom_read(1, 0);
    /* write: probe + transfer = 2 START/2 STOP, read: probe + transfer + repeated START */
    TEST_ASSERT_EQUAL_UINT32(5, i2c_sim_start_count());
    TEST_ASSERT_EQUAL_UINT32(4, i2c_sim_stop_count());
    TEST_ASSERT_EQUAL_UINT32(0, i2c_sim_nack_count());
}

static void test_ack_polling_waits_while_eeprom_is_busy(void)
{
    i2c_sim_eeprom_set_busy_polls(20);    /* internal write cycle still running */
    TEST_ASSERT_EQUAL_UINT8(0, eeprom_write(7, DIRS_MEMBLOCK, 'P'));
    TEST_ASSERT_EQUAL_HEX8('P', i2c_sim_eeprom_get(DIRS_MEMBLOCK, 7));
    TEST_ASSERT_EQUAL_UINT32(20, i2c_sim_nack_count());
}

static void test_write_reports_timeout_when_eeprom_never_answers(void)
{
    i2c_sim_eeprom_set_present(false);
    TEST_ASSERT_NOT_EQUAL(0, eeprom_write(7, DIRS_MEMBLOCK, 'P'));
}

static void test_KNOWN_BUG_write_timeout_uses_write_error_code(void)
{
    KNOWN_BUG("eeprom_write() returns ERROR_READ_TIMEOUT instead of ERROR_WRITE_TIMEOUT");
    i2c_sim_eeprom_set_present(false);
    TEST_ASSERT_EQUAL_UINT8(ERROR_WRITE_TIMEOUT, eeprom_write(7, DIRS_MEMBLOCK, 'P'));
}

/* ---------- memory slots (user programs) ---------- */

static void fill_program(uint8_t prog[NUMBER_OF_EXERCISES][2], uint8_t seed)
{
    for (int i = 0; i < NUMBER_OF_EXERCISES; i++) {
        prog[i][POSITION_OF_MASSAGE_TIME] = (uint8_t)(1 + (i + seed) % MAX_TIME_OF_ONE_MASSAGE_MINUTES);
        prog[i][POSITION_OF_MASSAGE_TURNING_DIRECTION] = ((i + seed) % 3) ? 'L' : 'P';
    }
}

static void test_memory_slot_round_trip(void)
{
    uint8_t prog[NUMBER_OF_EXERCISES][2];
    uint8_t back[NUMBER_OF_EXERCISES][2];
    fill_program(prog, 3);

    write_to_memory_slot(12, *prog, 4);
    memset(back, 0, sizeof back);
    TEST_ASSERT_EQUAL_UINT8(12, read_from_memory_slot(*back, 4));
    TEST_ASSERT_EQUAL_UINT8_ARRAY(*prog, *back, sizeof prog);
}

static void test_memory_slot_layout_matches_memory_map(void)
{
    uint8_t prog[NUMBER_OF_EXERCISES][2];
    fill_program(prog, 0);
    const uint8_t slot = 2;
    const uint8_t base = slot * MEM_SLOT_SIZE;

    write_to_memory_slot(NUMBER_OF_EXERCISES, *prog, slot);

    TEST_ASSERT_EQUAL_UINT8(NUMBER_OF_EXERCISES, i2c_sim_eeprom_get(TIME_MEMBLOCK, base + EXERCISES_NUM));
    for (int i = 0; i < NUMBER_OF_EXERCISES; i++) {
        TEST_ASSERT_EQUAL_UINT8(prog[i][0], i2c_sim_eeprom_get(TIME_MEMBLOCK, base + EXERCISE_1 + i));
        TEST_ASSERT_EQUAL_UINT8(prog[i][1], i2c_sim_eeprom_get(DIRS_MEMBLOCK, base + i));
    }
}

static void test_all_memory_slots_are_independent(void)
{
    uint8_t prog[NUMBER_OF_EXERCISES][2];
    uint8_t back[NUMBER_OF_EXERCISES][2];

    for (uint8_t slot = 0; slot <= MEM_LAST_SLOT; slot++) {
        fill_program(prog, slot);
        write_to_memory_slot((uint8_t)(slot + 1), *prog, slot);
    }
    for (uint8_t slot = 0; slot <= MEM_LAST_SLOT; slot++) {
        fill_program(prog, slot);
        TEST_ASSERT_EQUAL_UINT8(slot + 1, read_from_memory_slot(*back, slot));
        TEST_ASSERT_EQUAL_UINT8_ARRAY(*prog, *back, sizeof prog);
    }
    /* the last slot still fits in one 256-byte block */
    TEST_ASSERT_TRUE(MEM_LAST_SLOT * MEM_SLOT_SIZE + MEM_SLOT_SIZE <= 256);
}

static void test_reset_memory_does_nothing_without_key_combo(void)
{
    reset_memory();
    TEST_ASSERT_EQUAL_UINT32(0, i2c_sim_eeprom_byte_writes());
}

/* ---------- error log ---------- */

static void test_KNOWN_BUG_write_error_stores_error_name(void)
{
    KNOWN_BUG("write_error(): the EEPROM write loop is inside the switch after `break` "
              "(never runs), `i` is uninitialised and `*name_e+i` should be `name_e[i]`");
    write_error(ERROR_HARD_FAULT);
    char stored[ERROR_SLOT_SIZE + 1] = { 0 };
    for (int i = 0; i < ERROR_SLOT_SIZE; i++)
        stored[i] = (char)i2c_sim_eeprom_get(ERRS_MEMBLOCK, ERROR_HARD_FAULT * ERROR_SLOT_SIZE + i);
    TEST_ASSERT_EQUAL_STRING("HardFault_", stored);
}

static void test_write_error_currently_writes_nothing(void)
{
    /* Characterisation of today's behaviour (see the KNOWN_BUG test above). */
    write_error(ERROR_MASSAGE_DIRS);
    TEST_ASSERT_EQUAL_UINT32(0, i2c_sim_eeprom_byte_writes());
}

static void test_KNOWN_BUG_corrupted_slot_is_logged(void)
{
    KNOWN_BUG("read_from_memory_slot() detects bad data but write_error() never stores it");
    uint8_t back[NUMBER_OF_EXERCISES][2];
    /* slot 0 erased (0xFF): too many exercises, bad times, bad directions */
    (void)read_from_memory_slot(*back, 0);
    TEST_ASSERT_NOT_EQUAL(0xFF, i2c_sim_eeprom_get(ERRS_MEMBLOCK, ERROR_EXERCISES_OVER_MAX * ERROR_SLOT_SIZE));
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_write_then_read_single_byte);
    RUN_TEST(test_memory_block_selects_upper_address_bits);
    RUN_TEST(test_all_byte_values_round_trip);
    RUN_TEST(test_every_transfer_is_properly_framed);
    RUN_TEST(test_ack_polling_waits_while_eeprom_is_busy);
    RUN_TEST(test_write_reports_timeout_when_eeprom_never_answers);
    RUN_TEST(test_KNOWN_BUG_write_timeout_uses_write_error_code);
    RUN_TEST(test_memory_slot_round_trip);
    RUN_TEST(test_memory_slot_layout_matches_memory_map);
    RUN_TEST(test_all_memory_slots_are_independent);
    RUN_TEST(test_reset_memory_does_nothing_without_key_combo);
    RUN_TEST(test_KNOWN_BUG_write_error_stores_error_name);
    RUN_TEST(test_write_error_currently_writes_nothing);
    RUN_TEST(test_KNOWN_BUG_corrupted_slot_is_logged);
    return UNITY_END();
}
