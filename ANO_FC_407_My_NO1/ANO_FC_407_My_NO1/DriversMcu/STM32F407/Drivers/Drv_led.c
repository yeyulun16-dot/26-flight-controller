/******************** (C) COPYRIGHT 2017 ANO Tech ********************************
 * 浣滆€�    锛氬尶鍚嶇鍒�
 * 瀹樼綉    锛歸ww.anotc.com
 * 娣樺疂    锛歛notc.taobao.com
 * 鎶€鏈疩缇� 锛�190169595
 * 鎻忚堪    锛歀ED椹卞姩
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

    // 开启 GPIOD 时钟
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOD, ENABLE);

    // 配置 PD13 PD14 PD15 为普通推挽输出
    GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_13 | GPIO_Pin_15;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_PuPd  = GPIO_PuPd_NOPULL;
    GPIO_Init(GPIOD, &GPIO_InitStructure);

    // 默认输出低电平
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

//LED鐨�1ms椹卞姩锛屽湪1ms瀹氭椂涓柇閲岃皟鐢ㄣ€�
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

#define WS2812_H()         GPIO_SetBits(WS2812_PORT, WS2812_PIN)
#define WS2812_L()         GPIO_ResetBits(WS2812_PORT, WS2812_PIN)

// =====================================================
// 下面这些延时要根据你的主频微调
// 你是F407，常见主频168MHz，这套一般能先点亮
// 如果不亮/颜色乱，就微调这几个数
// =====================================================

// 发送“0”：高电平短，低电平长
static void WS2812_SendBit0(void)
{
    WS2812_H();
    __nop();__nop();__nop();__nop();__nop();__nop();__nop();__nop();
    __nop();__nop();__nop();__nop();__nop();__nop();

    WS2812_L();
    __nop();__nop();__nop();__nop();__nop();__nop();__nop();__nop();
    __nop();__nop();__nop();__nop();__nop();__nop();__nop();__nop();
    __nop();__nop();__nop();__nop();__nop();__nop();__nop();__nop();
    __nop();__nop();__nop();__nop();__nop();__nop();
}

// 发送“1”：高电平长，低电平短
static void WS2812_SendBit1(void)
{
    WS2812_H();
    __nop();__nop();__nop();__nop();__nop();__nop();__nop();__nop();
    __nop();__nop();__nop();__nop();__nop();__nop();__nop();__nop();
    __nop();__nop();__nop();__nop();__nop();__nop();__nop();__nop();
    __nop();__nop();__nop();__nop();__nop();__nop();

    WS2812_L();
    __nop();__nop();__nop();__nop();__nop();__nop();__nop();__nop();
    __nop();__nop();__nop();__nop();
}

// 复位：低电平保持 >280us
void WS2812_Reset(void)
{
    u16 i;

    WS2812_L();

    // 粗略延时，确保 >280us
    for(i = 0; i < 6000; i++)
    {
        __nop();
    }
}

void WS2812_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOD, ENABLE);

    GPIO_InitStructure.GPIO_Pin   = WS2812_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_PuPd  = GPIO_PuPd_NOPULL;
    GPIO_Init(WS2812_PORT, &GPIO_InitStructure);

    WS2812_Reset();
}

// 发1个字节，高位先发
void WS2812_SendByte(u8 byte)
{
    u8 i;

    for(i = 0; i < 8; i++)
    {
        if(byte & 0x80)
        {
            WS2812_SendBit1();
        }
        else
        {
            WS2812_SendBit0();
        }

        byte <<= 1;
    }
}

// 发24bit：注意这个型号是 GRB 顺序
void WS2812_Send24Bits(u8 green, u8 red, u8 blue)
{
    WS2812_SendByte(green);
    WS2812_SendByte(red);
    WS2812_SendByte(blue);
}

// 设置单个LED颜色
void WS2812_SetColor(u8 r, u8 g, u8 b)
{
    __disable_irq();

    WS2812_Send24Bits(g, r, b);

    __enable_irq();

    WS2812_Reset();
}

// 熄灭
void WS2812_Off(void)
{
    WS2812_SetColor(0, 0, 0);
}
/******************* (C) COPYRIGHT 2016 ANO TECH *****END OF FILE************/
