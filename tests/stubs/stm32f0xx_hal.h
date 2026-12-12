/*
 * Host-side stand-in for the STM32F0 HAL.
 *
 * It provides just enough types, macros and prototypes for the firmware
 * sources in ROLLER_STM32_V01/Core/Src to compile on a PC. Peripheral
 * "registers" are plain structs in RAM and every HAL call is implemented by
 * the fake in tests/fakes/fake_hal.c, which records what the firmware did.
 */
#ifndef FAKE_STM32F0XX_HAL_H
#define FAKE_STM32F0XX_HAL_H

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---------- generic ---------- */
typedef enum { HAL_OK = 0, HAL_ERROR = 1, HAL_BUSY = 2, HAL_TIMEOUT = 3 } HAL_StatusTypeDef;
typedef enum { RESET = 0, SET = !RESET } FlagStatus, ITStatus;
typedef enum { DISABLE = 0, ENABLE = !DISABLE } FunctionalState;

#define __IO volatile
#define UNUSED(X) (void)(X)

/* ---------- GPIO ---------- */
typedef struct {
    __IO uint32_t MODER;
    __IO uint32_t OTYPER;
    __IO uint32_t OSPEEDR;
    __IO uint32_t PUPDR;
    __IO uint32_t IDR;
    __IO uint32_t ODR;
    __IO uint32_t BSRR;
    __IO uint32_t LCKR;
    __IO uint32_t AFR[2];
    __IO uint32_t BRR;
} GPIO_TypeDef;

typedef enum { GPIO_PIN_RESET = 0, GPIO_PIN_SET } GPIO_PinState;

typedef struct {
    uint32_t Pin;
    uint32_t Mode;
    uint32_t Pull;
    uint32_t Speed;
    uint32_t Alternate;
} GPIO_InitTypeDef;

#define FAKE_GPIO_PORT_COUNT 6
extern GPIO_TypeDef fake_gpio_ports[FAKE_GPIO_PORT_COUNT];
#define GPIOA (&fake_gpio_ports[0])
#define GPIOB (&fake_gpio_ports[1])
#define GPIOC (&fake_gpio_ports[2])
#define GPIOD (&fake_gpio_ports[3])
#define GPIOE (&fake_gpio_ports[4])
#define GPIOF (&fake_gpio_ports[5])

#define GPIO_PIN_0   ((uint16_t)0x0001U)
#define GPIO_PIN_1   ((uint16_t)0x0002U)
#define GPIO_PIN_2   ((uint16_t)0x0004U)
#define GPIO_PIN_3   ((uint16_t)0x0008U)
#define GPIO_PIN_4   ((uint16_t)0x0010U)
#define GPIO_PIN_5   ((uint16_t)0x0020U)
#define GPIO_PIN_6   ((uint16_t)0x0040U)
#define GPIO_PIN_7   ((uint16_t)0x0080U)
#define GPIO_PIN_8   ((uint16_t)0x0100U)
#define GPIO_PIN_9   ((uint16_t)0x0200U)
#define GPIO_PIN_10  ((uint16_t)0x0400U)
#define GPIO_PIN_11  ((uint16_t)0x0800U)
#define GPIO_PIN_12  ((uint16_t)0x1000U)
#define GPIO_PIN_13  ((uint16_t)0x2000U)
#define GPIO_PIN_14  ((uint16_t)0x4000U)
#define GPIO_PIN_15  ((uint16_t)0x8000U)
#define GPIO_PIN_All ((uint16_t)0xFFFFU)

#define GPIO_MODE_INPUT      0x00000000U
#define GPIO_MODE_OUTPUT_PP  0x00000001U
#define GPIO_MODE_OUTPUT_OD  0x00000011U
#define GPIO_MODE_AF_PP      0x00000002U
#define GPIO_NOPULL          0x00000000U
#define GPIO_PULLUP          0x00000001U
#define GPIO_PULLDOWN        0x00000002U
#define GPIO_SPEED_FREQ_LOW  0x00000000U
#define GPIO_AF2_TIM1        ((uint8_t)0x02U)

void          HAL_GPIO_Init(GPIO_TypeDef *GPIOx, GPIO_InitTypeDef *GPIO_Init);
GPIO_PinState HAL_GPIO_ReadPin(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin);
void          HAL_GPIO_WritePin(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin, GPIO_PinState PinState);
void          HAL_GPIO_TogglePin(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin);

/* ---------- TIM ---------- */
typedef struct {
    __IO uint32_t CR1;
    __IO uint32_t ARR;
    __IO uint32_t PSC;
    __IO uint32_t CCR1;
    __IO uint32_t CCR2;
    __IO uint32_t CCR3;
    __IO uint32_t CCR4;
} TIM_TypeDef;

#define FAKE_TIM_COUNT 5
extern TIM_TypeDef fake_tim_regs[FAKE_TIM_COUNT];
#define TIM1  (&fake_tim_regs[0])
#define TIM3  (&fake_tim_regs[1])
#define TIM14 (&fake_tim_regs[2])
#define TIM16 (&fake_tim_regs[3])
#define TIM17 (&fake_tim_regs[4])

typedef struct {
    uint32_t Prescaler;
    uint32_t CounterMode;
    uint32_t Period;
    uint32_t ClockDivision;
    uint32_t RepetitionCounter;
    uint32_t AutoReloadPreload;
} TIM_Base_InitTypeDef;

typedef struct {
    TIM_TypeDef          *Instance;
    TIM_Base_InitTypeDef  Init;
} TIM_HandleTypeDef;

typedef struct { uint32_t ClockSource; uint32_t ClockPolarity; uint32_t ClockPrescaler; uint32_t ClockFilter; } TIM_ClockConfigTypeDef;
typedef struct { uint32_t MasterOutputTrigger; uint32_t MasterSlaveMode; } TIM_MasterConfigTypeDef;
typedef struct {
    uint32_t OCMode; uint32_t Pulse; uint32_t OCPolarity; uint32_t OCNPolarity;
    uint32_t OCFastMode; uint32_t OCIdleState; uint32_t OCNIdleState;
} TIM_OC_InitTypeDef;
typedef struct {
    uint32_t OffStateRunMode; uint32_t OffStateIDLEMode; uint32_t LockLevel; uint32_t DeadTime;
    uint32_t BreakState; uint32_t BreakPolarity; uint32_t AutomaticOutput;
} TIM_BreakDeadTimeConfigTypeDef;

#define TIM_CHANNEL_1 0x00000000U
#define TIM_CHANNEL_2 0x00000004U
#define TIM_CHANNEL_3 0x00000008U
#define TIM_CHANNEL_4 0x0000000CU

#define TIM_COUNTERMODE_UP               0U
#define TIM_CLOCKDIVISION_DIV1           0U
#define TIM_AUTORELOAD_PRELOAD_DISABLE   0U
#define TIM_TRGO_RESET                   0U
#define TIM_MASTERSLAVEMODE_DISABLE      0U
#define TIM_OCMODE_PWM1                  0x60U
#define TIM_OCPOLARITY_HIGH              0U
#define TIM_OCNPOLARITY_HIGH             0U
#define TIM_OCFAST_DISABLE               0U
#define TIM_OCIDLESTATE_RESET            0U
#define TIM_OCNIDLESTATE_RESET           0U
#define TIM_OSSR_DISABLE                 0U
#define TIM_OSSI_DISABLE                 0U
#define TIM_LOCKLEVEL_OFF                0U
#define TIM_BREAK_DISABLE                0U
#define TIM_BREAKPOLARITY_HIGH           0U
#define TIM_AUTOMATICOUTPUT_DISABLE      0U
#define TIM_CLOCKSOURCE_INTERNAL         0U

HAL_StatusTypeDef HAL_TIM_Base_Init(TIM_HandleTypeDef *htim);
HAL_StatusTypeDef HAL_TIM_PWM_Init(TIM_HandleTypeDef *htim);
HAL_StatusTypeDef HAL_TIM_Base_Start_IT(TIM_HandleTypeDef *htim);
HAL_StatusTypeDef HAL_TIM_Base_Stop_IT(TIM_HandleTypeDef *htim);
HAL_StatusTypeDef HAL_TIM_PWM_Start(TIM_HandleTypeDef *htim, uint32_t Channel);
HAL_StatusTypeDef HAL_TIM_PWM_Stop(TIM_HandleTypeDef *htim, uint32_t Channel);
HAL_StatusTypeDef HAL_TIM_PWM_ConfigChannel(TIM_HandleTypeDef *htim, TIM_OC_InitTypeDef *sConfig, uint32_t Channel);
HAL_StatusTypeDef HAL_TIM_ConfigClockSource(TIM_HandleTypeDef *htim, TIM_ClockConfigTypeDef *sClockSourceConfig);
HAL_StatusTypeDef HAL_TIMEx_MasterConfigSynchronization(TIM_HandleTypeDef *htim, TIM_MasterConfigTypeDef *sMasterConfig);
HAL_StatusTypeDef HAL_TIMEx_ConfigBreakDeadTime(TIM_HandleTypeDef *htim, TIM_BreakDeadTimeConfigTypeDef *sBreakDeadTimeConfig);
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim);

/* ---------- NVIC / RCC / misc ---------- */
typedef enum { TIM3_IRQn = 16, TIM14_IRQn = 19, TIM16_IRQn = 21, TIM17_IRQn = 22 } IRQn_Type;
void HAL_NVIC_SetPriority(IRQn_Type IRQn, uint32_t PreemptPriority, uint32_t SubPriority);
void HAL_NVIC_EnableIRQ(IRQn_Type IRQn);
void HAL_NVIC_DisableIRQ(IRQn_Type IRQn);
void NVIC_SystemReset(void);

#define __HAL_RCC_TIM1_CLK_ENABLE()   do {} while (0)
#define __HAL_RCC_TIM3_CLK_ENABLE()   do {} while (0)
#define __HAL_RCC_TIM14_CLK_ENABLE()  do {} while (0)
#define __HAL_RCC_TIM16_CLK_ENABLE()  do {} while (0)
#define __HAL_RCC_TIM17_CLK_ENABLE()  do {} while (0)
#define __HAL_RCC_TIM1_CLK_DISABLE()  do {} while (0)
#define __HAL_RCC_TIM3_CLK_DISABLE()  do {} while (0)
#define __HAL_RCC_TIM14_CLK_DISABLE() do {} while (0)
#define __HAL_RCC_TIM16_CLK_DISABLE() do {} while (0)
#define __HAL_RCC_TIM17_CLK_DISABLE() do {} while (0)
#define __HAL_RCC_GPIOA_CLK_ENABLE()  do {} while (0)
#define __HAL_RCC_GPIOB_CLK_ENABLE()  do {} while (0)
#define __HAL_RCC_GPIOC_CLK_ENABLE()  do {} while (0)
#define __HAL_RCC_GPIOF_CLK_ENABLE()  do {} while (0)

void     HAL_Delay(uint32_t Delay);
uint32_t HAL_GetTick(void);

#ifdef __cplusplus
}
#endif

#endif /* FAKE_STM32F0XX_HAL_H */
