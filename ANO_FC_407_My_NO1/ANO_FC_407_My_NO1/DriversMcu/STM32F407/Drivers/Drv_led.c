/******************** (C) COPYRIGHT 2017 ANO Tech ********************************
 * ‰ΩúË¢„??    ÔºöÂåøÂêçÁßëÂà??
 * ÂÆòÁΩë    Ôºöwww.anotc.com
 * Ê∑òÂÆù    Ôºöanotc.taobao.com
 * Êä¢„ÊúØQÁæ?? Ôº??190169595
 * ÊèèËø∞    ÔºöLEDÈ©±Âä®
**********************************************************************************/
#include "Drv_led.h"

void DvrLedInit()
{
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_StructInit(&GPIO_InitStructure);

	RCC_AHB1PeriphClockCmd(ANO_RCC_LED, ENABLE);

	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Pin = ANO_Pin_LED1 | ANO_Pin_LED2 | ANO_Pin_LED3;
	GPIO_Init(ANO_GPIO_LED, &GPIO_InitStructure);

	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
	GPIO_InitStructure.GPIO_OType = GPIO_OType_OD;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Pin = ANO_Pin_LED4;
	GPIO_Init(ANO_GPIO_LED, &GPIO_InitStructure);

	GPIO_ResetBits(ANO_GPIO_LED, ANO_Pin_LED1);
	GPIO_ResetBits(ANO_GPIO_LED, ANO_Pin_LED2);
	GPIO_ResetBits(ANO_GPIO_LED, ANO_Pin_LED3);
	GPIO_ResetBits(ANO_GPIO_LED, ANO_Pin_LED4);
}



void GPIO_Task_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    // ø™∆Ù GPIOD  ±÷”
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOD, ENABLE);

    // ≈‰÷√ PD13 PD14 PD15 Œ™∆’Õ®Õ∆ÕÏ ‰≥ˆ
    GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_13 | GPIO_Pin_15;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_PuPd  = GPIO_PuPd_NOPULL;
    GPIO_Init(GPIOD, &GPIO_InitStructure);

    // ƒ¨»œ ‰≥ˆµÕµÁ∆Ω
    GPIO_ResetBits(GPIOD, GPIO_Pin_13 | GPIO_Pin_15);
}

void GPIO_PD13_Set(u8 state)
{
    if(state)
    {
        GPIO_SetBits(GPIOD, GPIO_Pin_13);
    }
    else
    {
        GPIO_ResetBits(GPIOD, GPIO_Pin_13);
    }
}


void GPIO_PD15_Set(u8 state)
{
    if(state)
    {
        GPIO_SetBits(GPIOD, GPIO_Pin_15);
    }
    else
    {
        GPIO_ResetBits(GPIOD, GPIO_Pin_15);
    }
}



void LED_On_Off(uint16_t leds)
{

	if (leds & LED_R_BIT)
	{
		LED1_ON;
	}
	else
	{
		LED1_OFF;
	}
	if (leds & LED_G_BIT)
	{
		LED2_ON;
	}
	else
	{
		LED2_OFF;
	}
	if (leds & LED_B_BIT)
	{
		LED3_ON;
	}
	else
	{
		LED3_OFF;
	}
	if (leds & LED_A_BIT)
	{
		LED4_ON;
	}
	else
	{
		LED4_OFF;
	}
}

//LEDÁö??1msÈ©±Âä®ÔºåÂú®1msÂÆöÊó∂‰∏≠Êñ≠ÈáåË∞ÉÁî®„¢„??
_led_st led;
void LED_1ms_DRV() //
{
	static u16 led_cnt[LED_NUM];
	u16 led_tmp;
	for (u8 i = 0; i < LED_NUM; i++)
	{

		if (led_cnt[i] < (s16)led.brightness[i])
		{
			//ON
			led_tmp |= (1 << i);
		}
		else
		{
			//OFF
			led_tmp &= ~(1 << i);
		}

		if (++led_cnt[i] >= 20)
		{
			led_cnt[i] = 0;
		}
	}
	//
	LED_On_Off(led_tmp);
}





// =========================
// PD14 -> WS2812 DIN
// =========================
#define WS2812_PORT        GPIOD
#define WS2812_PIN         GPIO_Pin_14

#define WS2812_H()         (WS2812_PORT->BSRRL = WS2812_PIN)
#define WS2812_L()         (WS2812_PORT->BSRRH = WS2812_PIN)

#define DEMCR              (*(volatile uint32_t *)0xE000EDFC)
#define DWT_CTRL_REG       (*(volatile uint32_t *)0xE0001000)
#define DWT_CYCCNT_REG     (*(volatile uint32_t *)0xE0001004)

#define DEMCR_TRCENA       (1UL << 24)
#define DWT_CYCCNTENA      (1UL << 0)

static uint32_t ws2812_t0h_cycles;
static uint32_t ws2812_t1h_cycles;
static uint32_t ws2812_bit_cycles;

static uint32_t WS2812_NS_ToCycles(uint32_t ns)
{
    return (uint32_t)(((uint64_t)SystemCoreClock * ns) / 1000000000ULL);
}

static void WS2812_CycleCounterInit(void)
{
    DEMCR |= DEMCR_TRCENA;
    DWT_CYCCNT_REG = 0;
    DWT_CTRL_REG |= DWT_CYCCNTENA;
}

void WS2812_Reset(void)
{
    volatile uint32_t i;

    WS2812_L();

    for (i = 0; i < 100000; i++)
    {
        __nop();
    }
}

static void WS2812_SendBit(uint8_t bit)
{
    uint32_t start;

    start = DWT_CYCCNT_REG;

    WS2812_H();

    if (bit)
    {
        while ((DWT_CYCCNT_REG - start) < ws2812_t1h_cycles)
        {
            __nop();
        }
    }
    else
    {
        while ((DWT_CYCCNT_REG - start) < ws2812_t0h_cycles)
        {
            __nop();
        }
    }

    WS2812_L();

    while ((DWT_CYCCNT_REG - start) < ws2812_bit_cycles)
    {
        __nop();
    }
}

void WS2812_SendByte(u8 byte)
{
    u8 i;

    for (i = 0; i < 8; i++)
    {
        if (byte & 0x80)
        {
            WS2812_SendBit(1);
        }
        else
        {
            WS2812_SendBit(0);
        }

        byte <<= 1;
    }
}

void WS2812_Send24Bits(u8 green, u8 red, u8 blue)
{
    WS2812_SendByte(green);
    WS2812_SendByte(red);
    WS2812_SendByte(blue);
}

void WS2812_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    SystemCoreClockUpdate();
    WS2812_CycleCounterInit();

    ws2812_t0h_cycles = WS2812_NS_ToCycles(350);
    ws2812_t1h_cycles = WS2812_NS_ToCycles(700);
    ws2812_bit_cycles = WS2812_NS_ToCycles(1250);

    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOD, ENABLE);

    GPIO_InitStructure.GPIO_Pin   = WS2812_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_PuPd  = GPIO_PuPd_NOPULL;
    GPIO_Init(WS2812_PORT, &GPIO_InitStructure);

    WS2812_L();
    WS2812_Reset();
}

void WS2812_SetColor(u8 r, u8 g, u8 b)
{
    u8 i;

    __disable_irq();

    for (i = 0; i < WS2812_LED_NUM; i++)
    {
        WS2812_Send24Bits(g, r, b);
    }

    WS2812_Reset();

    __enable_irq();
}

void WS2812_Off(void)
{
    WS2812_SetColor(0, 0, 0);
}
/******************* (C) COPYRIGHT 2016 ANO TECH *****END OF FILE************/


