#include "TJC_lcd.h"
#include "LX_FC_EXT_Sensor.h"
#include "Drv_Uart.h"
#include "User_Task.h"
#include "AnoDTRasp.h"
#include "ANO_LX.h"
#include "Drv_Adc.h"
#include "Drv_led.h"
#include <stdio.h>
#include "User_Task.h"

extern int takeoff_if;
u8 tjc_led_override = 0;
s16 x_cun=0,y_cun=0,z_cun=0,x_tar_cun=0,y_tar_cun=0,z_tar_cun=0;

float task_time_s = 0;

/**
  * @brief 发速度给串口屏
  * @Param flag=0为发实时速度，flag=1为发目标速度
  * @retval 
  **/

void Send_speed(s16 x,s16 y,s16 z,s16 tar_x,s16 tar_y, s16 tar_z)
{
    u8 buf_st0[20],buf_st1[20],buf_st2[20],buf_st3[20],buf_st4[20],buf_st5[20];

    sprintf(buf_st0,"v0.txt=\"%+.5d\"",x);
    sprintf(buf_st1,"v1.txt=\"%+.5d\"",y);
    sprintf(buf_st2,"v2.txt=\"%+.5d\"",z);
    sprintf(buf_st3,"tv0.txt=\"%+.5d\"",tar_x);
    sprintf(buf_st4,"tv1.txt=\"%+.5d\"",tar_y);
    sprintf(buf_st5,"tv2.txt=\"%+.5d\"",tar_z);
    
	

    buf_st0[15]=0xff;
    buf_st0[16]=0xff;
    buf_st0[17]=0xff;
	
    buf_st1[15]=0xff;
    buf_st1[16]=0xff;
    buf_st1[17]=0xff;
	
	  buf_st2[15]=0xff;
    buf_st2[16]=0xff;
    buf_st2[17]=0xff;
	
    buf_st3[16]=0xff;
    buf_st3[17]=0xff;
    buf_st3[18]=0xff;
    buf_st4[16]=0xff;
    buf_st4[17]=0xff;
    buf_st4[18]=0xff;
	  buf_st5[16]=0xff;
    buf_st5[17]=0xff;
    buf_st5[18]=0xff;
	
    DrvUart1SendBuf(buf_st0,18);
    DrvUart1SendBuf(buf_st1,18);
			
    DrvUart1SendBuf(buf_st2,18);
		
	  DrvUart1SendBuf(buf_st3,19);
    DrvUart1SendBuf(buf_st4,19);
			
    DrvUart1SendBuf(buf_st5,19);
}



/**
  * @brief 串口屏接收一�?
  * @Param 
  * @retval 
  **/

void MY_TJC_GetOneByte(uint8_t data)
{
    static u8 _data_len = 0, _data_cnt = 0;
    static u8 rxstate = 0;
    static uint8_t _datatemp2[50];

    if (rxstate == 0 && data == 0xAA)//帧头
    {
        
        rxstate = 1;
        _datatemp2[0] = data;
        _data_cnt = 0;
    }
    else if (rxstate == 1)//长度
    {
        _data_len=data;
        _datatemp2[1] = data;
        rxstate = 2;
    }
    else if (rxstate == 2 && _data_len > 0)//数据
    {
        _data_len--;
        _datatemp2[2 + _data_cnt++] = data;
        if (_data_len == 0)
            rxstate = 3;
    }
    else if (rxstate == 3)//校验
    {
        
        rxstate = 4;
        _datatemp2[2 + _data_cnt++] = data;
    }
    else if (rxstate == 4&& data == 0xFF)//帧尾
    {
        
        rxstate = 0;
        _datatemp2[2 + _data_cnt++] = data;
        MY_TJC_Data(_datatemp2, _data_cnt + 2); 
    }
    else
    {
        rxstate = 0;
    }
}

/**
  * @brief 串口屏数据包解析
  * @Param 
  * @retval 
  **/

static void MY_TJC_Data(uint8_t *data, uint8_t len)
{
        if (len < 4)
        {
            return;
        }
        if (data[0] != 0xAA || data[len - 1] != 0xFF)
        {
            return;
        }

        if(data[1] == 0X02)
        {
            switch (data[2])
            {
                case 1:
                {
                    tjc_led_override = 1;
                    WS2812_SetColor(100, 55, 0);
                }
                break;
                case 2:
                {
                    tjc_led_override = 1;
                    WS2812_Off();
                }
                break;
                case 3:
                {
                    ServoSetTargetSlow(1900);
                }
                break;
                case 4:
                {
                    ServoSetTargetSlow(650);
                }
                break;
                case 5:
                {
                    GPIO_SetBits(GPIOD, GPIO_Pin_13);
                }
                break;
                case 6:
                {
                    GPIO_ResetBits(GPIOD, GPIO_Pin_13);
                }
                break;
            }
        }
}
void TJC_Send(void)//50ms执行一次，用来发送循环发送的显示�?
{
	  u8 buf1[25];
		static int TJC_cnt=0;
    TJC_cnt++;
	      if(TJC_cnt%10==3)
    {
        Send_speed(x_cun,y_cun,z_cun,x_tar_cun,y_tar_cun,z_tar_cun);
    }
		else if(TJC_cnt%10==5)
		{
			sprintf((char*)buf1, "t6.txt=\"%.4d\"", fc_bat.st_data.voltage_100);
			u16 len1 = strlen((char*)buf1);

			buf1[len1++] = 0xFF;
			buf1[len1++] = 0xFF;
			buf1[len1++] = 0xFF;
			DrvUart1SendBuf(buf1, len1);
		}

    if(TJC_cnt>=49999)
    {
        TJC_cnt=0;
    }
		
		
}


void Send_s_time(void)   //运行时间显示
{
    task_time_s += 0.5f;

    u8 buf[30];

    sprintf((char*)buf, "t1.txt=\"%.1f\"", task_time_s);

    u16 len = strlen((char*)buf);

    buf[len++] = 0xFF;
    buf[len++] = 0xFF;
    buf[len++] = 0xFF;

    DrvUart1SendBuf(buf, len);
}


void Send_TJC_Speed(s16 x,s16 y,s16 z,s16 tar_x,s16 tar_y, s16 tar_z)
{
        x_cun=x;
        y_cun=y;
	      z_cun=z;      
	
	      x_tar_cun = tar_x;
	      y_tar_cun = tar_y;
	      z_tar_cun = tar_z;
}
