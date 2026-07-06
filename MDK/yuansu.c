#include "headfile.h"

uint8 flag0[1]={0};   //坡道标志位 0为判断坡道标志位  1为在坡道标志位
uint8 flag_shizi[1]={0};  //十字标志位 0为判断十字标志位  1为在十字标志位
uint8 flag_zhijiao=0;  //直角标志位 0为判断直角标志位  1为在直角标志位
uint8 cricle_jf_flag=0;
uint8 flag=0;
uint8 cricle_flag1[3]={0};   //出入圆环标志位  0为预备出入环标志位
														//1为出入环标志位  2为是否在圆环内标志位
uint8 flag_r_c=0;
int16 flag_pd_speed=0;
uint8 zj_flag=0;
uint8 sz_zj=0;
uint8 crl_yh=0;
uint8 zj_flag_1=0;
uint8 cricle_sj[4]={5,5,10,2};     //第一个是入环比例，准备出环比例，出环比例，出环后循迹比例
uint8 pd_cc[4]={100,20,30,160};    //距离    上坡积分   下坡速度    总积分
uint16 flag_c=0;
//uint8 yh_cricle[10]={0};
uint16 zhijiao_num[3]={640,560,280};        //第一位是小于30度，二位是小于六十度，三位是大于60度，第四位是竖电感
uint8 yuansu_flag=1;     //各元素标志位
//1为基础，2为圆环，3为坡道  4为直角 5为十字  6为障碍   7为直道
uint8 zj_cl_flag1=0;
void pand_yuamsu(void)
{
	bizhang_find();
//	zhijiao_pd();   //直角判断
	bizhang_jc();   //避障判断
	podao_pd();     //坡道判断
	Cricle_pd();    //圆环判断
//	zhidao_pd();
	if(yuansu_flag==1)
	{
		Beep=0;
	}
	else
	{
		Beep=1;
	}
}


//..........判断坡道.....//
void podao_pd(void)
{
	//检测到坡道
	if(bizhang_flag==2&&yuansu_flag==1&&flag0[0]==0)
	{
		pd_flag=1;
		flag0[0]=1;
		speed_ctrl_flag=4;
	}
	//再次判断坡道
	if(flag0[0]==1)
	{
		if(adc_guiyi_num[6]>40)
		{
			flag0[0]=2;
			yuansu_flag=3;
		}
	}
	if(pd_jf_num>25&&flag0[0]==1)
	{
		flag0[0]=0;
		pd_flag=0;
		pd_jf_num=0;
		bizhang_flag=0;
		speed_ctrl_flag=1;
		sb_num--;
	}
	if(pd_jf_num>20&&flag0[0]==2)
	{
		flag0[0]=3;
		pd_flag=0;
	}
	if(flag0[0]==3&&adc_guiyi_num[6]>20)
	{
		flag0[0]=4;
	}
	if(adc_guiyi_num[6]<20&&flag0[0]==4)
	{
		pd_flag=1;
		flag0[0]=5;
	}
	if(yuansu_flag==3)
	{
		speed_ctrl_flag=4;
	}
	if((pd_jf_num>10&&flag0[0]==5))
	{
		yuansu_flag=1;
		pd_flag=0;
		flag0[0]=0;
		speed_ctrl_flag=1;
		bizhang_flag=0;
	}

}


//........圆环判断........//
void Cricle_pd(void)
{
	//检测到圆环
	if(yuansu_flag==1&&cricle_flag1[0]==0&&(adc_guiyi_num[6]>80||(((adc_guiyi_num[0]+adc_guiyi_num[1])>360)&&adc_guiyi_num[6]>40))) 
	{
		cricle_flag1[0]=1;
		jif_enc_flag=1;
		speed_ctrl_flag=2;
		yuansu_flag=2;
		
	}
//	if(yuansu_flag==2&&crl_yh==0)
//	{
//		if(gyro_z<20&&gyro_z>-20)
//		{
//			crl_yh=1;
//			cc_yh_flag=1;
//		}
//	}
	//入环
	if(cricle_flag1[0]==1&&Encor_jf_num[0]>5)
	{
		cricle_flag1[0]=2;
		cc_yh_flag=1;
	}
	//圆环内
	if(cricle_flag1[0]==2&&(Encor_jf_num[0]>30))
	{
		if(((cricle_jf_flag11<-35)||(cricle_jf_flag11>35)))
		{
			cricle_flag1[0]=3;
			jif_enc_flag=0;
			speed_ctrl_flag=3;
		}
		else if(((cricle_jf_flag11>-30)||(cricle_jf_flag11<30))&&(Encor_jf_num[0]>60)&&(jif_enc_flag==1))
		{
			cricle_flag1[0]=0;
			yuansu_flag=1;
			speed_ctrl_flag=1;
			jif_enc_flag=0;
			cc_yh_flag=0;
		}
		
	}
	//准备出环
	if((cricle_flag1[0]==3)&&((cricle_jf_flag11<-240)||(cricle_jf_flag11>240)))
	{
		cricle_flag1[0]=4;
	}
	//出环
	if(cricle_flag1[0]==4&&((cricle_jf_flag11<-280)||(cricle_jf_flag11>280)))
	{
		cricle_flag1[0]=5;
		jif_enc_flag=1;
		speed_ctrl_flag=2;
	}
	//出环成功
	if((cricle_flag1[0]==5)&&((cricle_jf_flag11<-330)||(cricle_jf_flag11>330))&&(Encor_jf_num[0]>30))
	{
		cricle_flag1[0]=6;
		speed_ctrl_flag=3;
	}
	if((cricle_flag1[0]==6)&&(Encor_jf_num[0]>50))
	{
		cc_yh_flag=0;
		cricle_flag1[0]=0;
		yuansu_flag=1;
		speed_ctrl_flag=1;
		jif_enc_flag=0;
	}
}

//........十字判断...........//
void shizi_pd(void)
{
	if(sz_zj==0&&(
		(adc_guiyi_num[4]>30&&adc_guiyi_num[5]>30))&&(adc_guiyi_num[0]>70&&adc_guiyi_num[1]>70)
		&&(yuansu_flag==1||yuansu_flag==4))
	{
		sz_zj=1;
		jif_enc_flag1=1;
	}
	if(Encor_jf_num[1]>10&&sz_zj==1)
	{
		sz_zj=0;
		jif_enc_flag1=0;
	}
}

//直角判断
void zhijiao_pd(void)
{
	shizi_pd();
	if(cricle_flag1[2]==0&&(yuansu_flag==1)&&(adc_guiyi_num[6]<20&&(adc_guiyi_num[0]<100&&adc_guiyi_num[1]<100)
		&&((((adc_guiyi_num[4]-adc_guiyi_num[5])>100)&&(adc_guiyi_num[5]<20))
		||(((adc_guiyi_num[5]-adc_guiyi_num[4])>100)&&(adc_guiyi_num[4]<20)))
		&&flag_zhijiao==0&&sz_zj==0))
	{
//		if((adc_guiyi_num[0]>adc_guiyi_num[1]&&zj_flag_1==0)||zj_flag_1==1)
//		{
//			zj_flag_1=1;
//			if((adc_guiyi_num[0]-adc_guiyi_num[1])<50)
//			{
//				jif_enc_flag=1;
//				flag_zhijiao=1;	
//			}
////			else
////			{
////				
////			}
//		}
//		else if(zj_flag_1==0||zj_flag_1==2)
//		{
//			zj_flag_1=2;
//			if((adc_guiyi_num[1]-adc_guiyi_num[0])<50)
//			{
		if(((adc_guiyi_num[0]-adc_guiyi_num[1])<20)&&((adc_guiyi_num[0]-adc_guiyi_num[1])>-20))
		{
			flag_zhijiao=1;	
		}
//			}
//		}
			
	}
	if(flag_zhijiao==1)  //入直角
	{
		Beep=1;
//		jif_enc_flag=0;
		speed_ctrl_flag=5;
		yuansu_flag=4;
		jif_flag=1;
	}
	if(flag_zhijiao==1&&((adc_guiyi_num[0]>60&&adc_guiyi_num[1]>60&&adc_guiyi_num[4]<40&&adc_guiyi_num[5]<40)
		||(Icm_Value>100)))
	{
//		jif_enc_flag=1;
		flag_zhijiao=2; 
	}
	if(flag_zhijiao==2)
	{
		zj_flag=0;
		flag_zhijiao=0;
	}
	if((flag_zhijiao==0||sz_zj!=0)&&yuansu_flag==4)    //出直角
	{
		Beep=0;
		speed_ctrl_flag=1;
		yuansu_flag=1;
		jif_flag=0;
		jif_enc_flag=0;
		zj_flag_1=0;
		flag_zhijiao=0;
	}
}

//........直道判断.........//
void zhidao_pd(void)
{
 if(yuansu_flag==1&&(adc_guiyi_num[4]<10)&&(adc_guiyi_num[5]<10)&&(adc_guiyi_num[6]<20))
	{
		zd_flag=1;
		if(zd_en_jf>10)
		{
			if((adc_guiyi_num[4]<10)&&(adc_guiyi_num[5]<10)&&(adc_guiyi_num[6]<20))
			{
				speed_ctrl_flag=8;
			}
			else
			{
				zd_flag=0;
				speed_ctrl_flag=1;
			}
			
		}
	}
	else if((speed_ctrl_flag==8)&&(((adc_guiyi_num[4]>30)||(adc_guiyi_num[5]>30))||speed_ctrl_flag!=1||speed_ctrl_flag!=8||yuansu_flag!=1))
	{
		zd_flag=0;
		speed_ctrl_flag=1;
		yuansu_flag=1;
	}
}

//直角处理
void zhijiao_cl(void)
{
	if(flag_zhijiao==1)
	{
		if((((chabih>0)&&zj_flag==0)||zj_flag==1))
		{
			zj_flag=1;
			if(Icm_Value<30)
			{
				Angle_Target=zhijiao_num[0];
			}
			else if(Icm_Value<60)
			{
				Angle_Target=zhijiao_num[1];
			}
			else
			{
				Angle_Target=zhijiao_num[2];
			}
		}
		else if((((chabih<0)&&zj_flag==0)||zj_flag==2))
		{
			zj_flag=2;
			if(Icm_Value<30)
			{
				Angle_Target=-(int16)zhijiao_num[0];
			}
			else if(Icm_Value<60)
			{
				Angle_Target=-(int16)zhijiao_num[1];
			}
			else
			{
				Angle_Target=-(int16)zhijiao_num[2];
			}
		}
	}
	else if(flag_zhijiao==2)
	{
			Angle_Target=Turn_cotrl(adc_guiyi_num[0]*0.2,adc_guiyi_num[4]*4,adc_guiyi_num[1]*0.2,adc_guiyi_num[5]*4);
	}
	if(Icm_Value>720)
	{
		Angle_Target=0;
		Targetspeed[0]=Targetspeed[1]=0;
	}

}
//........圆环处理...........//
void cricle_cl(void)
{
	if(cricle_flag1[0]==1)
	{
		Angle_Target=Turn_cotrl(adc_guiyi_num[0],adc_guiyi_num[4],adc_guiyi_num[1],adc_guiyi_num[5]);
	}
	if(cricle_flag1[0]==2)
	{
		Angle_Target=60;
	}
	if(cricle_flag1[0]==3)
	{
		Angle_Target=Turn_cotrl(adc_guiyi_num[0],adc_guiyi_num[4],adc_guiyi_num[1],adc_guiyi_num[5]);
	}
	if(cricle_flag1[0]==4)
	{
		Angle_Target=Turn_cotrl(adc_guiyi_num[0]*0.2,adc_guiyi_num[4]*2,adc_guiyi_num[1]*0.2,adc_guiyi_num[5]*2);
	}
	if(cricle_flag1[0]==5)
	{
		Angle_Target=0.1*cricle_sj[2]*Turn_cotrl(adc_guiyi_num[0],adc_guiyi_num[4]/2,adc_guiyi_num[1],adc_guiyi_num[5]/2);
	}
	if(cricle_flag1[0]==6)
	{
		if(((cricle_jf_flag11>=360)||(cricle_jf_flag11<=-360))&&Encor_jf_num[0]<50)
		{
			if(cricle_jf_flag11>0)
			{
				Angle_Target=(360-cricle_jf_flag11)*20;
			}
			else
			{
				Angle_Target=(-360-cricle_jf_flag11)*20;
			}
		}
		else
		{
			Angle_Target=0.1*cricle_sj[3]*Turn_cotrl(adc_guiyi_num[0],0,adc_guiyi_num[1],0);
		}
		
	}
}
