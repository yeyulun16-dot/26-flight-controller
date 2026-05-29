#include "User_Task.h"
#include "Drv_RcIn.h"
#include "LX_FC_Fun.h"
#include "Drv_Uart.h"
#include "Drv_AnoOf.h"
#include "LX_FC_EXT_Sensor.h"
#include "Others.h"
#include "AnoDTRasp.h"
#include "TJC_lcd.h"
#include "ANO_LX.h"
int takeoff_if=0;   //是否要起飞的重要标志位
extern s16 m_speed_z;
extern int my_fly_flag;

u8 time_yes = 0;

/**
  * @brief 任务函数
  * @Param 
  * @retval 
  **/


void UserTask_OneKeyCmd(void)
{
    //////////////////////////////////////////////////////////////////////
    //一键起飞/降落例程
    //////////////////////////////////////////////////////////////////////
    //用静态变量记录一键起飞/降落指令已经执行。
    static u8 one_key_mission_f=0,mission_step;
    //判断有遥控信号才执行
    if (rc_in.no_signal == 0)
    {
        //判断第6通道拨杆位置 1700<CH_6<2200
        if(rc_in.rc_ch.st_data.ch_[ch_6_aux2]>1700 && rc_in.rc_ch.st_data.ch_[ch_6_aux2]<2200)
        {
				
					
					time_yes = 1;

                if(one_key_mission_f ==0)
                {

                    one_key_mission_f = 1;

                    mission_step = 1;
                }

        }
        else
        {
					
					time_yes = 0;
            one_key_mission_f = 0;
        }
        if(one_key_mission_f==1)
        {
            static u16 time_dly_cnt_ms=0;
            switch(mission_step)
            {
                case 0:
                {
                    //reset
                    time_dly_cnt_ms = 0;
                }
                break;
                case 1:
                {
                        my_fly_flag=1;
                        mission_step += LX_Change_Mode(2);        
                }
                break;
                case 2:
                {
                    //解锁
                    mission_step += FC_Unlock();
                    
                }
                break;
                case 3:
                {
                    //等2秒
                    if(time_dly_cnt_ms<2000)
                    {
                        time_dly_cnt_ms+=20;//ms
                    }
                    else
                    {
                        time_dly_cnt_ms = 0;
                        mission_step += 1;
                    }
                }
                break;
                case 4:
                {
                    takeoff_if=1;
                    mission_step += 1;
                }
                break;
                case 5:
                {


                }
                break; 
            }
        }
        else
        {
            mission_step=0;   
        }
        if (rc_in.rc_ch.st_data.ch_[ch_6_aux2] > 800 && rc_in.rc_ch.st_data.ch_[ch_6_aux2] < 1200)
        {
            //还没有执行
            takeoff_if=0;
        }
        else
        {	
        }
	}

}
