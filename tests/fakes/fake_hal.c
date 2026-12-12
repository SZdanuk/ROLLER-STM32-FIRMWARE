#include "fake_hal.h"
#include "i2c_bus_sim.h"
#include "main.h"

#include <string.h>

GPIO_TypeDef fake_gpio_ports[FAKE_GPIO_PORT_COUNT];
TIM_TypeDef  fake_tim_regs[FAKE_TIM_COUNT];

static uint8_t  gpio_level[FAKE_GPIO_PORT_COUNT][16];
static uint32_t gpio_writes[FAKE_GPIO_PORT_COUNT][16];
static uint32_t gpio_toggles[FAKE_GPIO_PORT_COUNT][16];
static uint32_t gpio_reads[FAKE_GPIO_PORT_COUNT][16];
static fake_gpio_read_hook_t read_hook;

static bool     tim_base_running[FAKE_TIM_COUNT];
static bool     tim_pwm_running[FAKE_TIM_COUNT][4];

static fake_delay_hook_t delay_hook;
static uint32_t delay_total;
static uint32_t delay_calls;
static uint32_t tick;

jmp_buf  fake_reset_jmp;
bool     fake_reset_armed;
static uint32_t reset_count;
static uint32_t error_handler_count;

/* Buttons are wired active-low with pull-ups: idle level is 1. */
static void release_all_buttons(void)
{
    fake_gpio_set_input(BUTTON_COLLAGEN_GPIO_Port, BUTTON_COLLAGEN_Pin, GPIO_PIN_SET);
    fake_gpio_set_input(BUTTON_INFRA_GPIO_Port,    BUTTON_INFRA_Pin,    GPIO_PIN_SET);
    fake_gpio_set_input(BUTTON_MINUS_GPIO_Port,    BUTTON_MINUS_Pin,    GPIO_PIN_SET);
    fake_gpio_set_input(BUTTON_UP_GPIO_Port,       BUTTON_UP_Pin,       GPIO_PIN_SET);
    fake_gpio_set_input(BUTTON_PLUS_GPIO_Port,     BUTTON_PLUS_Pin,     GPIO_PIN_SET);
    fake_gpio_set_input(BUTTON_DOWN_GPIO_Port,     BUTTON_DOWN_Pin,     GPIO_PIN_SET);
    fake_gpio_set_input(BUTTON_ON_OFF_GPIO_Port,   BUTTON_ON_OFF_Pin,   GPIO_PIN_SET);
}

void fake_hal_reset(void)
{
    memset(fake_gpio_ports, 0, sizeof fake_gpio_ports);
    memset(fake_tim_regs, 0, sizeof fake_tim_regs);
    memset(gpio_level, 0, sizeof gpio_level);
    memset(gpio_writes, 0, sizeof gpio_writes);
    memset(gpio_toggles, 0, sizeof gpio_toggles);
    memset(gpio_reads, 0, sizeof gpio_reads);
    memset(tim_base_running, 0, sizeof tim_base_running);
    memset(tim_pwm_running, 0, sizeof tim_pwm_running);
    read_hook = NULL;
    delay_hook = NULL;
    delay_total = delay_calls = tick = 0;
    fake_reset_armed = false;
    reset_count = 0;
    error_handler_count = 0;
    release_all_buttons();
    /* I2C lines idle high (MX_GPIO_Init does the same). */
    gpio_level[2][14] = 1;
    gpio_level[2][15] = 1;
    i2c_sim_reset();
}

int fake_gpio_port_index(GPIO_TypeDef *port)
{
    return (int)(port - fake_gpio_ports);
}

int fake_gpio_pin_index(uint16_t pin_mask)
{
    for (int i = 0; i < 16; i++)
        if (pin_mask == (1u << i)) return i;
    return -1;
}

static bool is_i2c_pin(int p, int i)
{
    return p == 2 && (i == 14 || i == 15);
}

GPIO_PinState fake_gpio_get(GPIO_TypeDef *port, uint16_t pin)
{
    return (GPIO_PinState)gpio_level[fake_gpio_port_index(port)][fake_gpio_pin_index(pin)];
}

void fake_gpio_set_input(GPIO_TypeDef *port, uint16_t pin, GPIO_PinState level)
{
    gpio_level[fake_gpio_port_index(port)][fake_gpio_pin_index(pin)] = (uint8_t)(level ? 1 : 0);
}

uint32_t fake_gpio_write_count(GPIO_TypeDef *port, uint16_t pin)
{
    return gpio_writes[fake_gpio_port_index(port)][fake_gpio_pin_index(pin)];
}

uint32_t fake_gpio_toggle_count(GPIO_TypeDef *port, uint16_t pin)
{
    return gpio_toggles[fake_gpio_port_index(port)][fake_gpio_pin_index(pin)];
}

void fake_gpio_set_read_hook(fake_gpio_read_hook_t hook) { read_hook = hook; }

void HAL_GPIO_Init(GPIO_TypeDef *GPIOx, GPIO_InitTypeDef *GPIO_Init)
{
    (void)GPIOx; (void)GPIO_Init;
}

GPIO_PinState HAL_GPIO_ReadPin(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin)
{
    int p = fake_gpio_port_index(GPIOx);
    int i = fake_gpio_pin_index(GPIO_Pin);
    uint32_t n = gpio_reads[p][i]++;

    if (read_hook) {
        int v = read_hook(GPIOx, GPIO_Pin, n);
        if (v >= 0) return v ? GPIO_PIN_SET : GPIO_PIN_RESET;
    }
    if (is_i2c_pin(p, i)) {
        /* Open-drain bus: the line is low if anybody pulls it low. */
        if (i == 15) return (GPIO_PinState)(gpio_level[p][i] & i2c_sim_slave_sda());
        return (GPIO_PinState)gpio_level[p][i];
    }
    return (GPIO_PinState)gpio_level[p][i];
}

static void write_one(int p, int i, uint8_t level)
{
    uint8_t old = gpio_level[p][i];
    gpio_level[p][i] = level;
    gpio_writes[p][i]++;
    if (is_i2c_pin(p, i)) {
        uint8_t scl = gpio_level[2][14];
        uint8_t sda = gpio_level[2][15];
        if (i == 14) i2c_sim_on_scl(old, level, sda);
        else         i2c_sim_on_sda(old, level, scl);
    }
}

void HAL_GPIO_WritePin(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin, GPIO_PinState PinState)
{
    int p = fake_gpio_port_index(GPIOx);
    for (int i = 0; i < 16; i++)
        if (GPIO_Pin & (1u << i)) write_one(p, i, PinState ? 1 : 0);
}

void HAL_GPIO_TogglePin(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin)
{
    int p = fake_gpio_port_index(GPIOx);
    for (int i = 0; i < 16; i++) {
        if (GPIO_Pin & (1u << i)) {
            gpio_toggles[p][i]++;
            write_one(p, i, gpio_level[p][i] ? 0 : 1);
        }
    }
}

/* ---------- TIM ---------- */
static int tim_index(TIM_TypeDef *t) { return (int)(t - fake_tim_regs); }

bool fake_tim_base_running(TIM_TypeDef *instance) { return tim_base_running[tim_index(instance)]; }
bool fake_tim_pwm_running(TIM_TypeDef *instance, uint32_t channel)
{
    return tim_pwm_running[tim_index(instance)][channel / 4];
}

HAL_StatusTypeDef HAL_TIM_Base_Init(TIM_HandleTypeDef *htim) { (void)htim; return HAL_OK; }
HAL_StatusTypeDef HAL_TIM_PWM_Init(TIM_HandleTypeDef *htim)  { (void)htim; return HAL_OK; }
HAL_StatusTypeDef HAL_TIM_Base_Start_IT(TIM_HandleTypeDef *htim)
{
    if (htim->Instance) tim_base_running[tim_index(htim->Instance)] = true;
    return HAL_OK;
}
HAL_StatusTypeDef HAL_TIM_Base_Stop_IT(TIM_HandleTypeDef *htim)
{
    if (htim->Instance) tim_base_running[tim_index(htim->Instance)] = false;
    return HAL_OK;
}
HAL_StatusTypeDef HAL_TIM_PWM_Start(TIM_HandleTypeDef *htim, uint32_t Channel)
{
    if (htim->Instance) tim_pwm_running[tim_index(htim->Instance)][Channel / 4] = true;
    return HAL_OK;
}
HAL_StatusTypeDef HAL_TIM_PWM_Stop(TIM_HandleTypeDef *htim, uint32_t Channel)
{
    if (htim->Instance) tim_pwm_running[tim_index(htim->Instance)][Channel / 4] = false;
    return HAL_OK;
}
HAL_StatusTypeDef HAL_TIM_PWM_ConfigChannel(TIM_HandleTypeDef *h, TIM_OC_InitTypeDef *c, uint32_t ch)
{ (void)h; (void)c; (void)ch; return HAL_OK; }
HAL_StatusTypeDef HAL_TIM_ConfigClockSource(TIM_HandleTypeDef *h, TIM_ClockConfigTypeDef *c)
{ (void)h; (void)c; return HAL_OK; }
HAL_StatusTypeDef HAL_TIMEx_MasterConfigSynchronization(TIM_HandleTypeDef *h, TIM_MasterConfigTypeDef *c)
{ (void)h; (void)c; return HAL_OK; }
HAL_StatusTypeDef HAL_TIMEx_ConfigBreakDeadTime(TIM_HandleTypeDef *h, TIM_BreakDeadTimeConfigTypeDef *c)
{ (void)h; (void)c; return HAL_OK; }

/* ---------- NVIC / misc ---------- */
void HAL_NVIC_SetPriority(IRQn_Type IRQn, uint32_t p, uint32_t s) { (void)IRQn; (void)p; (void)s; }
void HAL_NVIC_EnableIRQ(IRQn_Type IRQn)  { (void)IRQn; }
void HAL_NVIC_DisableIRQ(IRQn_Type IRQn) { (void)IRQn; }

void NVIC_SystemReset(void)
{
    reset_count++;
    if (fake_reset_armed) {
        fake_reset_armed = false;
        longjmp(fake_reset_jmp, 1);
    }
}
uint32_t fake_reset_count(void) { return reset_count; }

void fake_delay_set_hook(fake_delay_hook_t hook) { delay_hook = hook; }
uint32_t fake_delay_total_ms(void) { return delay_total; }
uint32_t fake_delay_calls(void) { return delay_calls; }

void HAL_Delay(uint32_t Delay)
{
    delay_total += Delay;
    delay_calls++;
    tick += Delay;
    if (delay_hook) delay_hook(Delay);
}

uint32_t HAL_GetTick(void) { return tick; }

/* main.c is not linked into the tests (it owns main()), so provide its helpers. */
void Error_Handler(void) { error_handler_count++; }
uint32_t fake_error_handler_count(void) { return error_handler_count; }
