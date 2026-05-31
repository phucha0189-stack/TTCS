/*******************************************************************************
 * Description: Assignment1 - Fixed Unused Functions
 * Project name: TouchSwitch_MCU_V1.0.0
 ******************************************************************************/

#include <stdint.h>
#include <stm32f401re_rcc.h>
#include <stm32f401re_tim.h>
#include <stm32f401re_gpio.h>

// --- Định nghĩa Macro ---
#define LED_GREEN_PORT							GPIOA
#define LED_GREEN_PIN							GPIO_Pin_5
#define LED_GREEN                               5
#define GPIO_PIN_SET                                             1
#define GPIO_PIN_RESET                                           0

// --- Khai báo Prototype các hàm ---
static void AppInitCommont(void);
void Led_Init(void);
void Timer_init(void);
void Delay_ms(uint32_t ms);
void LedControl_SetState(GPIO_TypeDef* GPIOx, uint8_t GPIO_PIN, uint8_t Status);

// --- Hàm MAIN duy nhất của hệ thống ---
int main(void)
{
	AppInitCommont(); // Đã gọi -> Hết lỗi unused cho AppInitCommont

	while(1)
	{
		// Đã gọi -> Hết lỗi unused cho LedControl_SetState và Delay_ms
		LedControl_SetState(LED_GREEN_PORT, LED_GREEN, GPIO_PIN_SET);   // Bật LED
		Delay_ms(500);                                                  // Chờ 500ms

		LedControl_SetState(LED_GREEN_PORT, LED_GREEN, GPIO_PIN_RESET); // Tắt LED
		Delay_ms(500);                                                  // Chờ 500ms
	}
}

// --- Hàm khởi tạo chung ---
static void AppInitCommont(void)
{
	SystemCoreClockUpdate();
	Led_Init();     // Đã gọi -> Hết lỗi unused cho Led_Init
	Timer_init();   // Đã gọi -> Hết lỗi unused cho Timer_init
}

// --- Hàm cấu hình chân LED ---
void Led_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;

	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);

	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_OUT;
	GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_DOWN;

	GPIO_InitStruct.GPIO_Pin = LED_GREEN_PIN;
	GPIO_Init(LED_GREEN_PORT, &GPIO_InitStruct);
}

// --- Hàm điều khiển Led (Thanh ghi BSRR) ---
void LedControl_SetState(GPIO_TypeDef* GPIOx, uint8_t GPIO_PIN, uint8_t Status)
{
	if (Status == GPIO_PIN_SET)
	{
		GPIOx->BSRRL = 1 << GPIO_PIN;
	}
	else
	{
		GPIOx->BSRRH = 1 << GPIO_PIN;
	}
}

// --- Hàm khởi tạo Timer Base ---
void Timer_init(void)
{
	TIM_TimeBaseInitTypeDef Timer_InitStructure;

	RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1, ENABLE);

	Timer_InitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
	Timer_InitStructure.TIM_CounterMode = TIM_CounterMode_Up;
	Timer_InitStructure.TIM_Period = 999;
	Timer_InitStructure.TIM_Prescaler = 83;
	Timer_InitStructure.TIM_RepetitionCounter = 0;

	TIM_TimeBaseInit(TIM1, &Timer_InitStructure);
	TIM_Cmd(TIM1, ENABLE);
}

// --- Hàm tạo delay bằng Timer 1 ---
void Delay_ms(uint32_t ms)
{
	while(ms != 0)
	{
		TIM_SetCounter(TIM1, 0);
		while(TIM_GetCounter(TIM1) < 999){};
		ms--;
	}
}
