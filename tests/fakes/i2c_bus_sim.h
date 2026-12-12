/*
 * Bit-level simulator of the I2C bus on PC14 (SCL) / PC15 (SDA).
 *
 * It watches the GPIO writes made by the firmware's bit-banged I2C driver
 * (user_rtc.c) and behaves like the two slaves on the real board:
 *   - Microchip 24LC16B EEPROM (control byte 1010 B2 B1 B0 R/W, 8 x 256 B,
 *     16-byte write pages, ACK polling while "busy"),
 *   - DS1307-compatible RTC at 0xD0 (register pointer + auto-increment).
 * The slave can pull SDA low; HAL_GPIO_ReadPin(SDA) returns the wired-AND.
 */
#ifndef I2C_BUS_SIM_H
#define I2C_BUS_SIM_H

#include <stdbool.h>
#include <stdint.h>

#define I2C_SIM_EEPROM_SIZE 2048u

void    i2c_sim_reset(void);
void    i2c_sim_on_scl(uint8_t old_level, uint8_t new_level, uint8_t sda_master);
void    i2c_sim_on_sda(uint8_t old_level, uint8_t new_level, uint8_t scl);
uint8_t i2c_sim_slave_sda(void);

/* EEPROM backing store: index = block * 256 + address */
extern uint8_t i2c_sim_eeprom[I2C_SIM_EEPROM_SIZE];
uint8_t  i2c_sim_eeprom_get(uint8_t block, uint8_t address);
void     i2c_sim_eeprom_set(uint8_t block, uint8_t address, uint8_t value);
uint32_t i2c_sim_eeprom_byte_writes(void);
/* EEPROM NACKs its control byte this many times (internal write cycle busy). */
void     i2c_sim_eeprom_set_busy_polls(uint32_t n);
/* Remove the EEPROM from the bus (it never ACKs). */
void     i2c_sim_eeprom_set_present(bool present);

/* RTC registers (BCD, DS1307 layout: 0 = seconds, 1 = minutes, 2 = hours ...) */
extern uint8_t i2c_sim_rtc[64];

/* Protocol statistics */
uint32_t i2c_sim_start_count(void);
uint32_t i2c_sim_stop_count(void);
uint32_t i2c_sim_nack_count(void);

#endif
