#include "headfile.h"



//.......所有函数初始化.....//
void All_Init(void)
{
	Beep=0;
	Angle_Target=0;
	Targetspeed[0]=0;
	Targetspeed[1]=0;                //1200pwm的时候为25
	Cotrl_Init();                   //电机初始化
	SpeedPID_Init();               //速度环初始化
	Turn_Init();                  //转向外环初始化
	ips114_init();               //液晶屏初始化
	ips114_clear(WHITE);
	imu660ra_init();            //陀螺仪初始化
	if(imu660ra_init())
	{
		while (imu660ra_init());
		ips114_showstr(60,0,"imu_error");
	}
	Dianci_ADC_Init();         //电磁adc初始化
	wireless_uart_init();     //无线串口初始化
	key_Init();              //按键初始化
	Turn_n_Init();          //转向内环初始化
	Beep_Init();           //蜂鸣器初始化
	dl1b_init();          //tof初始化
	if(dl1b_init())
	{
		while(dl1b_init());
		ips114_showstr(60,0,"tof_error");
	}
	iap_init();          //eeprom初始化
	canshu_Init();      //电磁数据初始化
	dianchi_csh();     //电池检测初始化
//	uart_init(UART_3, UART3_RX_P50, UART3_TX_P51, 230400,TIM_2);     //tof mini初始化
}

//............电机初始化.........//
void Cotrl_Init(void)
{
	gpio_mode(P6_4,GPO_PP);
	pwm_init(PWM_1, 17000, 0); 

	gpio_mode(P6_0,GPO_PP);
	pwm_init(PWM_2, 17000, 0);
	Encor_Init();      //编码器初始化
	
}
void Beep_Init(void)
{
	gpio_mode(P3_3,GPO_PP);
}

//............编码器初始化.......//
void Encor_Init(void)
{
	ctimer_count_init(CTIM0_P34);        //用定时器来进行脉冲计数
	ctimer_count_init(CTIM3_P04);
	
}

//.......速度增量式pid初始化....//
void SpeedPID_Init(void)
{
	Pid_Init(&Speed1pid);
	Pid_Init(&Speed2pid);	

	
	Speed1pid.kp           =  pid_canshu[0];
	Speed1pid.ki           =  pid_canshu[1];
	Speed1pid.kd           =  pid_canshu[2];
	Speed1pid.output_limit =  pid_canshu[3];
	
	Speed2pid.kp           =  pid_canshu[0];
	Speed2pid.ki           =  pid_canshu[1];
	Speed2pid.kd           =  pid_canshu[2];
	Speed2pid.output_limit =  pid_canshu[3];
}

//......转向外环初始化.....//
void Turn_Init(void)
{
	Pid_Init(&turn_pid);
	
	turn_pid.kp            =  pid_turn_canshu[0];
	turn_pid.ki            =  pid_turn_canshu[1];
	turn_pid.kd            =  pid_turn_canshu[2];
	turn_pid.out_i_limit   =  pid_turn_canshu[3];
	turn_pid.output_limit  =  pid_turn_canshu[4];
}

//......转向内环初始化....//
void Turn_n_Init(void)
{
	Pid_Init(&turn_n_pid);
	
	turn_n_pid.kp            =  turn_n_pid_canshu[0];
	turn_n_pid.ki            =  turn_n_pid_canshu[1];
	turn_n_pid.kd            =  turn_n_pid_canshu[2];
	turn_n_pid.out_i_limit   =  turn_n_pid_canshu[3];
	turn_n_pid.output_limit  =  turn_n_pid_canshu[4];
}

//.......按键初始化.....//
void key_Init(void)
{
	gpio_mode(P7_0,GPIO);
	gpio_mode(P7_1,GPIO);
	gpio_mode(P7_2,GPIO);
	gpio_mode(P7_3,GPIO);
	gpio_mode(P7_5,GPIO);
	gpio_mode(P7_6,GPIO);
}

void isp_xshi(void)
{

		ips114_showint16(0,0,adc_num[0]);     ips114_showint16(60,0,adc_num[8]);   
		ips114_showint16(0,1,adc_num[1]);     ips114_showint16(60,1,adc_num[9]);   
		ips114_showint16(0,2,adc_num[4]);     
		ips114_showint16(0,3,adc_num[5]);     
		ips114_showint16(0,4,adc_num[2]);     
		ips114_showint16(0,5,adc_num[3]);        
		ips114_showint16(0,6,adc_num[6]);     
		ips114_showint16(0,7,adc_num[7]); 
//		if(boma2==0)
//		{
//			ips114_showstr(60,7,"right");
//		}
//		else
//		{
//			ips114_showstr(60,7,"left");
//		}
}


//.........电感参数初始化........//
void canshu_Init(void)
{
	static uint8 dz=0,i=0;
	uint8 sj[2]={0};
	if(boma2==1&&cc_gx_flag==0)
	{
		cc_gx_flag=1;
		for(i=0;i<34;i++)
		{
			if(i<20)
			{
				iap_read_bytes(i*2,sj,2);
				if(i<10)
				{
					adc_num_min[i]=ui8_turn_ui16(sj[0],sj[1]);
				}
				else 
				{
					adc_num_max[i-10]=ui8_turn_ui16(sj[0],sj[1]);
				}
				
				sj[0]=0;
				sj[1]=0;
			}
			else if(i<34)
			{
				if((i+20)<44)
				{
					iap_read_bytes(40,pid_sj_cg,4);
					pid_sj_ck[i-20]=pid_sj_cg[i-20];
					pid_canshu[i-20]+=(pid_sj_ck[i-20]-128);
					
				}
				else if((i+20)<49)
				{
					iap_read_bytes(44,turn_n_cc,5);
					turn_n_ck[i-24]=turn_n_cc[i-24];
					switch (i-24)
					{
						case 0  :  cs_flag=10;      break;
						case 1  :  cs_flag=100;     break;
						case 2  :  cs_flag=1000;    break;
						default :  cs_flag=1;       break;    
					}
				pid_turn_canshu[i-24]+=(turn_n_ck[i-24]-128)/cs_flag;
				}
				else if((i+20)<54)
				{
					iap_read_bytes(49,turn_cc,5);
					pid_ck[i-29]=turn_cc[i-29];
					switch (i-29)
					{
						case 0  :  cs_flag=0.2;       break;
						case 1  :  cs_flag=0;         break;
						case 2  :  cs_flag=0.0001;    break;
						case 3  :  cs_flag=0;         break;  
						default	:  cs_flag=1;         break;					
					}
					turn_n_pid_canshu[i-29]+=(pid_ck[i-29]-128)*cs_flag;
				}
				
			}
		}
		iap_read_bytes(54,zy_bz_flag,1);
		iap_read_bytes(55,speed_cc,7);
		for(i=0;i<7;i++)
		{
			speed_cotrl[i]=(int16)(speed_cotrl[i]+speed_cc[i])-128;
		}
		iap_read_bytes(62,bz_pd,4);
		for(i=0;i<3;i++)
		{
			iap_read_bytes(2*i+66,sj,2);
			zhijiao_num[i]=ui8_turn_ui16(sj[0],sj[1]);
			sj[0]=0;
			sj[1]=0;
		}
		for(i=0;i<9;i++)
		{
			iap_read_bytes(2*i+72,sj,2);
			bz_cs[i]=ui8_turn_ui16(sj[0],sj[1]);
			sj[0]=0;
			sj[1]=0;
		}
			iap_read_bytes(90,pd_cc,4);
			iap_read_bytes(94,cricle_sj,4);
			iap_read_bytes(99,flag_bz_1,2);
	}
}