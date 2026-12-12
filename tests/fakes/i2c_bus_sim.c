#include "i2c_bus_sim.h"

#include <string.h>

uint8_t i2c_sim_eeprom[I2C_SIM_EEPROM_SIZE];
uint8_t i2c_sim_rtc[64];

typedef enum { ST_IDLE, ST_ADDR, ST_WRITE, ST_READ, ST_IGNORE } state_t;
typedef enum { DEV_NONE, DEV_EEPROM, DEV_RTC } dev_t_;

static state_t  state;
static dev_t_   dev;
static uint8_t  bit_cnt;      /* bits clocked in the current byte */
static uint8_t  shift;        /* byte being received */
static bool     ack_phase;    /* receiving: slave is driving the ACK bit */
static bool     pending_nack; /* the byte in the ACK phase was NACKed */
static uint8_t  tx_byte;      /* transmitting: current byte */
static uint8_t  master_ack;   /* transmitting: level sampled on the 9th clock */
static uint8_t  slave_sda;    /* 1 = released, 0 = pulling low */

static uint16_t ee_addr;      /* 11-bit internal address counter */
static bool     ee_word_set;
static uint32_t ee_busy_polls;
static bool     ee_present;
static uint32_t ee_byte_writes;

static uint8_t  rtc_ptr;
static bool     rtc_ptr_set;

static uint32_t starts, stops, nacks;

void i2c_sim_reset(void)
{
    memset(i2c_sim_eeprom, 0xFF, sizeof i2c_sim_eeprom);
    memset(i2c_sim_rtc, 0, sizeof i2c_sim_rtc);
    state = ST_IDLE;
    dev = DEV_NONE;
    bit_cnt = shift = 0;
    ack_phase = false;
    pending_nack = false;
    tx_byte = 0;
    master_ack = 1;
    slave_sda = 1;
    ee_addr = 0;
    ee_word_set = false;
    ee_busy_polls = 0;
    ee_present = true;
    ee_byte_writes = 0;
    rtc_ptr = 0;
    rtc_ptr_set = false;
    starts = stops = nacks = 0;
}

uint8_t i2c_sim_slave_sda(void) { return slave_sda; }

uint8_t i2c_sim_eeprom_get(uint8_t block, uint8_t address)
{
    return i2c_sim_eeprom[((block & 7u) << 8) | address];
}
void i2c_sim_eeprom_set(uint8_t block, uint8_t address, uint8_t value)
{
    i2c_sim_eeprom[((block & 7u) << 8) | address] = value;
}
uint32_t i2c_sim_eeprom_byte_writes(void) { return ee_byte_writes; }
void i2c_sim_eeprom_set_busy_polls(uint32_t n) { ee_busy_polls = n; }
void i2c_sim_eeprom_set_present(bool present) { ee_present = present; }
uint32_t i2c_sim_start_count(void) { return starts; }
uint32_t i2c_sim_stop_count(void) { return stops; }
uint32_t i2c_sim_nack_count(void) { return nacks; }

static uint8_t next_read_byte(void)
{
    uint8_t b;
    if (dev == DEV_EEPROM) {
        b = i2c_sim_eeprom[ee_addr];
        ee_addr = (uint16_t)((ee_addr + 1u) % I2C_SIM_EEPROM_SIZE);
    } else {
        b = i2c_sim_rtc[rtc_ptr];
        rtc_ptr = (uint8_t)((rtc_ptr + 1u) & 0x3Fu);
    }
    return b;
}

/* Returns true to ACK the byte. */
static bool handle_received_byte(uint8_t b)
{
    if (state == ST_ADDR) {
        bool read = (b & 1u) != 0;
        if ((b & 0xF0u) == 0xA0u) {
            if (!ee_present) return false;
            if (ee_busy_polls > 0) { ee_busy_polls--; return false; }
            dev = DEV_EEPROM;
            uint8_t block = (uint8_t)((b >> 1) & 7u);
            ee_addr = (uint16_t)((block << 8) | (ee_addr & 0xFFu));
            ee_word_set = false;
        } else if ((b & 0xFEu) == 0xD0u) {
            dev = DEV_RTC;
            rtc_ptr_set = false;
        } else {
            return false;
        }
        state = read ? ST_READ : ST_WRITE;
        return true;
    }

    /* ST_WRITE */
    if (dev == DEV_EEPROM) {
        if (!ee_word_set) {
            ee_addr = (uint16_t)((ee_addr & 0x700u) | b);
            ee_word_set = true;
        } else {
            i2c_sim_eeprom[ee_addr] = b;
            ee_byte_writes++;
            /* page write: only the low 4 bits roll over */
            ee_addr = (uint16_t)((ee_addr & ~0x0Fu) | ((ee_addr + 1u) & 0x0Fu));
        }
    } else {
        if (!rtc_ptr_set) {
            rtc_ptr = b & 0x3Fu;
            rtc_ptr_set = true;
        } else {
            i2c_sim_rtc[rtc_ptr] = b;
            rtc_ptr = (uint8_t)((rtc_ptr + 1u) & 0x3Fu);
        }
    }
    return true;
}

void i2c_sim_on_sda(uint8_t old_level, uint8_t new_level, uint8_t scl)
{
    uint8_t line_old = old_level & slave_sda;
    uint8_t line_new = new_level & slave_sda;
    if (!scl || line_old == line_new) return;

    if (line_new == 0) {            /* START or repeated START */
        starts++;
        state = ST_ADDR;
        bit_cnt = 0;
        shift = 0;
        ack_phase = false;
        pending_nack = false;
        slave_sda = 1;
    } else {                        /* STOP */
        stops++;
        state = ST_IDLE;
        slave_sda = 1;
    }
}

void i2c_sim_on_scl(uint8_t old_level, uint8_t new_level, uint8_t sda)
{
    if (old_level == new_level) return;
    uint8_t line = sda & slave_sda;

    if (new_level) {                                   /* rising edge: sample */
        if ((state == ST_ADDR || state == ST_WRITE) && !ack_phase && bit_cnt < 8) {
            shift = (uint8_t)((shift << 1) | line);
            bit_cnt++;
        } else if (state == ST_READ && bit_cnt == 8) {
            master_ack = line;
        }
        return;
    }

    /* falling edge: change what the slave drives */
    if (ack_phase) {                                   /* end of the 9th clock */
        ack_phase = false;
        bit_cnt = 0;
        shift = 0;
        slave_sda = 1;
        if (pending_nack) {
            state = ST_IGNORE;
        } else if (state == ST_READ) {                 /* address+R acked: start sending */
            tx_byte = next_read_byte();
            slave_sda = (uint8_t)((tx_byte >> 7) & 1u);
        }
        return;
    }

    switch (state) {
    case ST_ADDR:
    case ST_WRITE:
        if (bit_cnt == 8) {
            bool ack = handle_received_byte(shift);
            if (!ack) nacks++;
            pending_nack = !ack;
            slave_sda = ack ? 0 : 1;
            ack_phase = true;
        }
        break;
    case ST_READ:
        if (bit_cnt < 8) {
            bit_cnt++;
            slave_sda = (bit_cnt < 8) ? (uint8_t)((tx_byte >> (7 - bit_cnt)) & 1u) : 1u;
        } else if (master_ack == 0) {                  /* master wants another byte */
            tx_byte = next_read_byte();
            bit_cnt = 0;
            slave_sda = (uint8_t)((tx_byte >> 7) & 1u);
        } else {                                       /* NACK: release the bus */
            state = ST_IGNORE;
            slave_sda = 1;
        }
        break;
    default:
        break;
    }
}
