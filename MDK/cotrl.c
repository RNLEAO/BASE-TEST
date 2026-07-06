#include "headfile.h"

int16 Encor[2]={0};       //编码器存储数据数组   数组默认0是左轮，1是右轮
int16 Targetspeed[2]={0}; //目标速度
uint8 speed_ctrl_flag=1;  //1为基础速度，2为准备出入环速度，3为圆环速度，4为坡道速度  5为直角速度 6为十字速度  7为障碍  8为直道速度
int16 shur[2]={0};    //200    1.6                  //60*0.3  8*0.6 
//在跟不上的时候可以将p减小到420
//180   8      0.36
float pid_canshu[4]={280,6,0,6000};  //增量式速度环pid参数220,32,0,220,32,0    400,45,0,400,45,0      240,48                400   54
//                     3.6     7.2     0.6
//                        5.4   0.66
//                        6.4  1.8
//int16 speed_cotrl[7]={70,65,70,55,50,55,75};
int16 speed_cotrl[7]={50,40,50,50,60,55,75};
int16 speed_flag_cg=0;
//基础速度、出入环速度、圆环速度、坡道速度、直角速度、障碍速度、直道速度
//1.592,0.216,4.484        1.62,0.36,3.84
// 0.32,0.42,5.2/1    0.96,0.26,4.92/1    1.8,0.62,4.2/2    2.8,0.6,4.2/2   1.54,0.26,4.54/1
float pid_turn_canshu[5]={1.24,0.32,4.324,0,720};       // 75    kd是kp的几倍0.25  0   1.2      2.5 0 4.8    3.6  0  -6
float turn_n_pid_canshu[5]={0.148,0.00,0.0,15,90};         //转向内环（角速度环）参数  0.35        0.5
//float turn_n_pid_canshu[5]={0.268,0.00,0.0,15,90};
float turn_mh_canshu[3]={0,0,0};
float Angle_Target=0;
float Last_error=0;
int16 lv_sz[5]={0};
int16 turn_error=0;
int16 count12=0;          //中断处理
uint16 count_isr=0;
int16 a,b; 
uint8 flag_dZ=0;
int16 qk_turn=0;

//.......电机控制函数........//
void Cotrl_pwm(int16 duty1,int16 duty2)
{
	if(duty1>0)   
	{
		DIR_2=1;
		pwm_duty(PWM_2,duty1);
	}
	else
	{
		DIR_2=0;
		pwm_duty(PWM_2,-duty1);
	}
	if(duty2>0)
	{
		DIR_1=1;
		pwm_duty(PWM_1,duty2);
	}
	else
	{
		DIR_1=0;
		pwm_duty(PWM_1,-duty2);
	}
}



//..........编码器采集.............//
void Encor_Get(void)
{
	
	a=ctimer_count_read(EncorL);
	b=ctimer_count_read(EncorR);
	
	ctimer_count_clean(EncorL);
	ctimer_count_clean(EncorR);
	
	if(DIR_L==0)     //方向引脚，如果为负就处理，为正数不处理，此时因为安转的问题，当
	{                //正转的时候编码器的数值为负，所以此时提前对编码器器进行了处理
		a=-a;
	}

	if(DIR_R==1)
	{
		b=-b;
	}
	
	Encor[0]=(a+b)/2;
	Encor[1]=(a+b)/2;
	
}

//..........编码器滤波.........//
int16 Encor_lvbo(int16 num,uint8 cs)
{
	uint8 i=0;
	int16 result = 0;
	
	for(i=0;i<cs;i++)
	{
		result+=num;
	}
	
	result/=cs;
	
	return result;
}
//.......串口发送函数......//
void Uart_Sendnum(int a,int b,int c,int d,int e,int f)
{
	char string_for_sent[30];
	sprintf(string_for_sent,"d: %d,%d,%d,%d,%d,%d\n",(int)a,(int)b,(int)c,(int)d,(int)e,(int)f);  //将数字转换为字符串
	wireless_uart_send_buff(string_for_sent,30);
	memset(string_for_sent,0,30);
}
//........z转向外环.......//
float chabih=0;
float Turn_cotrl(int16 num1,int16 num2,int16 num3,int16 num4)  //num1和num2是两个电感的数值
{

	float testoutput;
	
	chabih=Dianci_cbh(num1,num2,num3,num4,100);
	
	testoutput=Turn_js_pid(&turn_pid,chabih,0)+qk_turn*chabih;
	
	return testoutput;
}

//.......转向内环........//
float Turn_n_cotrl(int16 target)  //误差是转向外环输出的值
{
	float output=0;

	output=Pid_weizhi_ctrl(&turn_n_pid,target,gyro_z);
	
	return output;
}

//........防止堵转........//
void avoid_dz(void)
{
	if((shur[0]+shur[1])!=0&&(a<2&&a>-2)&&(b<2&&b>-2)&&flag_dZ==0&&yuansu_flag!=4)
	{
		flag_dZ=1;
	}
	
	if(flag_dZ==2&&(shur[0]+shur[1])!=0&&Encor[0]==0)
	{
		flag_dZ=3;
	}
	if(flag_dZ==3)
	{
		shur[0]=shur[1]=0;
	}
	
}
//.......出界检测.......//  出现了问题
void che_protect(void)
{
	if((((adc_guiyi_num[4]<5&&adc_guiyi_num[5]<5)&&(adc_guiyi_num[1]<5)&&(adc_guiyi_num[6]<5)&&(adc_guiyi_num[0]<5))||(lp_jishu_flag==1))) //在计算完零漂之前和在感应不到电感时停止
	{
			zj_flag_jf=1;
			
			
	 if(yuansu_flag==6)
		{
			zj_flag_jf=1;
			if(zj_jf_flag>280)
			{
				shur[0]=0;
				shur[1]=0;
			}
		}
		else if(zj_jf_flag>30)
		{
			shur[0]=0;
			shur[1]=0;
		}
		
	}
	else 
	{
		zj_flag_jf=0;
		
	}
}

//......停车.......//
//利用编码器积分来实现
void tiche_stop(void)
{
		if((uint16)bm_jf>1410)  //1410
		{
			shur[0]=shur[1]=0;
//			Encor[0]=Encor[1]=0;
		}
}


//...速度环和转向内环融合....//
void Motor_turn_Ctrl(void)
{
	speed_ctrl();                //用来控制速度决策
	
	shur[0]=Targetspeed[0]-turn_error;
	shur[1]=Targetspeed[1]+turn_error;

	che_protect();
//	tiche_stop();
	avoid_dz();
	
	Pid_more_ctrl(&Speed1pid,shur[0],Encor[0]);
	Pid_more_ctrl(&Speed2pid,shur[1],Encor[1]);
	
	Cotrl_pwm(Speed1pid.output+Speed1pid.qkoutput,Speed2pid.output+Speed2pid.qkoutput);
}

//........速度决策函数........//
void speed_ctrl(void)
{
	if(speed_ctrl_flag==1)    //基础速度
	{
			Targetspeed[0]=speed_cotrl[0];
			Targetspeed[1]=speed_cotrl[0];
	}
	if(speed_ctrl_flag==2)    //准备入环
	{
			Targetspeed[0]=speed_cotrl[1];
			Targetspeed[1]=speed_cotrl[1];
	}
	if(speed_ctrl_flag==3)    //在圆环中
	{
			Targetspeed[0]=speed_cotrl[2];
			Targetspeed[1]=speed_cotrl[2];
	}
	if(speed_ctrl_flag==4)    //在坡道
	{
			Targetspeed[0]=speed_cotrl[3];
			Targetspeed[1]=speed_cotrl[3];
	}
	if(speed_ctrl_flag==5)    //在直角
	{
			Targetspeed[0]=speed_cotrl[4];
			Targetspeed[1]=speed_cotrl[4];
	}
	if(speed_ctrl_flag==7)    //在障碍
	{
			Targetspeed[0]=speed_cotrl[5];
			Targetspeed[1]=speed_cotrl[5];
	}
	if(speed_ctrl_flag==8)    //在直道
	{
			Targetspeed[0]=speed_cotrl[6];
			Targetspeed[1]=speed_cotrl[6];
	}
}


//.......元素处理函数......//
void yuansu_deal(void)
{
	
	pand_yuamsu();
	if(yuansu_flag!=2)
	{
		if(yuansu_flag==6)
		{
			bizhang_cl();
		}
		else if(yuansu_flag==4)
		{
		 zhijiao_cl();
		}
		else
		{
			Angle_Target=Turn_cotrl(adc_guiyi_num[0],adc_guiyi_num[4],adc_guiyi_num[1],adc_guiyi_num[5]);
		}
	}

	if(yuansu_flag==2)         //遇到圆环进行处理
	{
		cricle_cl();
	}
}

int16 smooth_speed_realtime(int16 current_speed, uint8 cs) 
{
	int16 sum = 0;
	uint8 i;
	int16 average_speed=0;
	
	for (i = 0; i < cs - 1; i++) 
	{
			lv_sz[i] = lv_sz[i + 1];
	}
	lv_sz[cs - 1] = current_speed;
	for (i = 0; i < cs; i++) 
	{
			sum += lv_sz[i];
	}
	average_speed = sum / cs;
	return average_speed;
}


	
//.........中断控制函数..........//
void ISR_cotrl(void)
{
	
	ICM_getnum();	
	ICM_jifen();              //陀螺仪积分
	
	if(lp_jishu_flag==2)    //在采集完零漂之后在执行   2
	{
		count_isr++;
		count12++;
		if(count_isr%2==0)
		{
			Encor_Get();  //...只能在这里,不然程序会卡死.....//
			Encor_jifen(); //编码器积分
			           
			if(count_isr%12==0)
			{
				Dianci_Num();              //电磁数据采集
				Dianci_Guiyi();            //电磁归一化处理
				
				yuansu_deal();
//				Angle_Target=Turn_cotrl(adc_guiyi_num[0],adc_guiyi_num[4],adc_guiyi_num[1],adc_guiyi_num[5]);
				if(flag_dZ==1)
				{
					count12++;
					if(count12>=200)
					{
						flag_dZ=2;
						count12=0;
					}
					else if((shur[0]+shur[1])!=0&&Encor[0]!=0)
					{
						count12=0;
						flag_dZ=1;
					}
				}
				count_isr=0;
			}
			if(count_isr%6==0)
			{
				turn_error=Turn_n_cotrl(Angle_Target);
//				turn_error=0;
			}
			Motor_turn_Ctrl();
		}
//		if(count12%2000==0)
//		{
////				Targetspeed[0]=70;
////				Targetspeed[1]=70; 
//					Angle_Target=640;
//			if(count12%4000==0)
//			{
//				Targetspeed[0]=0;
//				Targetspeed[1]=0; 
//					Angle_Target=0;				
//			}
//		}	
	}
}


