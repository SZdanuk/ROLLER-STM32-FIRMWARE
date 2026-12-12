/*
 * Fake HAL used by the host-side tests.
 *
 * - GPIO: every pin has a level. Writes by the firmware change it, tests can
 *   force input pins (e.g. buttons: 0 = PRESSED, 1 = released).
 * - RTC_SCL/RTC_SDA (PC14/PC15) are routed to the I2C bus simulator, which
 *   emulates the 24LC16 EEPROM and the DS1307-style RTC at the bit level.
 * - TIM: tracks which timers / PWM channels are running.
 * - HAL_Delay advances a fake clock and can call a test hook.
 * - NVIC_SystemReset can longjmp back to the test (see FAKE_EXPECT_RESET).
 */
#ifndef FAKE_HAL_H
#define FAKE_HAL_H

#include <setjmp.h>
#include <stdbool.h>
#include <stdint.h>
#include "stm32f0xx_hal.h"

void fake_hal_reset(void);

/* GPIO */
int           fake_gpio_port_index(GPIO_TypeDef *port);
int           fake_gpio_pin_index(uint16_t pin_mask);
GPIO_PinState fake_gpio_get(GPIO_TypeDef *port, uint16_t pin);
void          fake_gpio_set_input(GPIO_TypeDef *port, uint16_t pin, GPIO_PinState level);
uint32_t      fake_gpio_write_count(GPIO_TypeDef *port, uint16_t pin);
uint32_t      fake_gpio_toggle_count(GPIO_TypeDef *port, uint16_t pin);

/* Optional hook called on every HAL_GPIO_ReadPin. Return -1 to fall back to the
 * stored level, 0/1 to override it. `n` counts reads of that pin since reset. */
typedef int (*fake_gpio_read_hook_t)(GPIO_TypeDef *port, uint16_t pin, uint32_t n);
void fake_gpio_set_read_hook(fake_gpio_read_hook_t hook);

/* TIM */
bool     fake_tim_base_running(TIM_TypeDef *instance);
bool     fake_tim_pwm_running(TIM_TypeDef *instance, uint32_t channel);

/* HAL_Delay */
typedef void (*fake_delay_hook_t)(uint32_t ms);
void     fake_delay_set_hook(fake_delay_hook_t hook);
uint32_t fake_delay_total_ms(void);
uint32_t fake_delay_calls(void);

/* NVIC_SystemReset */
extern jmp_buf  fake_reset_jmp;
extern bool     fake_reset_armed;
uint32_t        fake_reset_count(void);
/* Usage:
 *   fake_reset_armed = true;
 *   if (setjmp(fake_reset_jmp) == 0) { code that should reset; TEST_FAIL(); }
 *   // NVIC_SystemReset() jumped here
 */

/* Error_Handler (defined in main.c on target) */
uint32_t fake_error_handler_count(void);

#endif
