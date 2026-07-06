/*********************************************************************************************************************
 * COPYRIGHT NOTICE
 * Copyright (c) 2020,逐飞科技
 * All rights reserved.
 * 技术讨论QQ群：一群：179029047(已满)  二群：244861897(已满)  三群：824575535
 *
 * 以下所有内容版权均属逐飞科技所有，未经允许不得用于商业用途，
 * 欢迎各位使用并传播本程序，修改内容时必须保留逐飞科技的版权声明。
 *
 * @file       		main
 * @company	   		成都逐飞科技有限公司
 * @author     		逐飞科技(QQ790875685)
 * @version    		查看doc内version文件 版本说明
 * @Software 		MDK FOR C251 V5.60
 * @Target core		STC32G12K128
 * @Taobao   		https://seekfree.taobao.com/
 * @date       		2020-12-18
 ********************************************************************************************************************/

#include "headfile.h"


/*
 * 系统频率，可查看board.h中的 FOSC 宏定义修改。
 * board.h文件中FOSC的值设置为0,则程序自动设置系统频率为33.1776MHZ
 * 在board_init中,已经将P54引脚设置为复位
 * 如果需要使用P54引脚,可以在board.c文件中的board_init()函数中删除SET_P54_RESRT即可
 */
void main()
{
	WTST=0;                //设置为0的时候处理速度最快
	DisableGlobalIRQ();    //禁止全局中断
	board_init();			// 初始化寄存器,勿删除此句代码。
	All_Init();
	pit_timer_ms(TIM_4,1);
	EnableGlobalIRQ();    //允许全局中断
  while(1)
	{
//		cc_yh_flag=1;
//		dl1b_get_distance(); 
		dianchi_jc();
//		dl1b_get_distance();       //获取tof数据
//		Cotrl_pwm(2000,2000);
		Uart_Sendnum(flag_zhijiao,Encor[0],flag0[0],speed_ctrl_flag,yuansu_flag,cricle_flag1[0]);
		if(boma==0)
		{
			Dianci_Num();              //电磁数据采集
			Dianci_Guiyi();            //电磁归一化处理
//			isp_xshi();
			dianci_eprom();
		}
		else if(boma==1&&lp_jishu_flag!=2)
		{
			ips114_clear(YELLOW);
		}
//		isp_xshi();
//		ips114_showfloat(0,0,Dianci_cbh(10,80,5,20,100),3,4);
//		ips114_showfloat(0,1,Dianci_cbh(20,5,10,8,100),3,4);
//		ips114_showfloat(0,2,chabih,5,2);
//		ips114_showfloat(80,3,dl1b_distance_mm,5,2);
//		ips114_showfloat(0,4,adc_guiyi_num[1],5,2);
//		ips114_showfloat(0,5,adc_guiyi_num[4],5,2);
//		ips114_showfloat(0,6,adc_guiyi_num[5],5,2);
//		ips114_showfloat(0,7,Dianci_cbh(adc_guiyi_num[0]*0.5,adc_guiyi_num[4]*1.5,adc_guiyi_num[5]*1.5,adc_guiyi_num[1]*0.5,100),5,2);
//		isp_xshi();
  }
}

