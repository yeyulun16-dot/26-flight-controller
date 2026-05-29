#ifndef __TJC_LCD_H__
#define __TJC_LCD_H__
#include "SysConfig.h"

void LCD_show_step_cun(int step_in);

void Send_speed(s16 x,s16 y,s16 z,s16 tar_x,s16 tar_y, s16 tar_z);
void Send_speed_source(u8 a);
void MY_TJC_GetOneByte(uint8_t data);
static void MY_TJC_Data(uint8_t *data, uint8_t len);
void Send_TJC_Speed(s16 x,s16 y,s16 z,s16 tar_x,s16 tar_y, s16 tar_z);
void TJC_Send(void);
void Send_s_time(void);
extern u8 tjc_led_override;
#endif
