#ifndef TEST_SUPPORT_H
#define TEST_SUPPORT_H

#include "unity.h"
#include "fake_hal.h"
#include "i2c_bus_sim.h"
#include "main.h"

/*
 * Tests that describe the behaviour the firmware *should* have but currently
 * does not. They are reported as IGNORED by default so the suite stays green;
 * build with `make test KNOWN_BUGS=1` to run them (they will fail until the
 * bug is fixed, then the KNOWN_BUG line can be removed).
 */
#ifdef RUN_KNOWN_BUGS
#define KNOWN_BUG(msg) do { } while (0)
#else
#define KNOWN_BUG(msg) TEST_IGNORE_MESSAGE("KNOWN BUG: " msg)
#endif

/* Reset the fake HAL, the I2C simulator and every global from main.h. */
void test_reset_all(void);

/* Bring the debounce state of every button back to "ready" (buttons released). */
void test_buttons_settle(void);

/* Seven-segment helpers: bit 0 = A ... bit 6 = G, bit 7 = DP (1 = lit). */
uint8_t test_segments_lit(void);
#define SEG_A  0x01
#define SEG_B  0x02
#define SEG_C  0x04
#define SEG_D  0x08
#define SEG_E  0x10
#define SEG_F  0x20
#define SEG_G  0x40
#define SEG_DP 0x80

#endif
