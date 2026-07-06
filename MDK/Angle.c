#include "headfile.h"

float Icm_Value=0;  //积分之后的数
float gyro_z=0;     //y轴角速度
float gyro_z_lp=0;   //y轴角速度零漂
uint8 lp_jishu_flag=0;
uint8 jif_flag=0;   //陀螺仪积分标志位，为1才积分
float tly_jf_flag=0;
uint8 jif_enc_flag=0;   //编码器积分标志位，为1才积分
uint8 jif_enc_flag1=0;
float Encor_jf_num[2]={0};
float bm_jf=0;
float cricle_jf_flag11=0;
uint8 cc_yh_flag=0;
uint8 zd_flag=0;
float zd_en_jf=0;
float zj_jf_flag=0;
uint8 zj_flag_jf=0;
uint8 pd_flag=0;
float pd_jf_num=0;




//........陀螺仪积分......//积分是用来计算角度的//
void ICM_jifen(void)
{
	
	if(cc_yh_flag==1)
	{
		cricle_jf_flag11+=gyro_z*0.001;
	}
	else
	{
		cricle_jf_flag11=0;
	}
	if(jif_flag==1)
	{
		tly_jf_flag+=gyro_z*0.001;
		Icm_Value+=fabs(gyro_z*0.001);    //此处的0.001是根据采样时间来决定的
	}
	else
	{
		Icm_Value=0;
		tly_jf_flag=0;
	}
	
}
//........获取陀螺仪数据.......//
void ICM_getnum(void)
{
	static uint16 i=0,count0=0;
	imu660ra_get_gyro();
	if(boma==1&&lp_jishu_flag==0)
	{
		lp_jishu_flag=1;
	}
	if(lp_jishu_flag==1)
	{
		
		gyro_z_lp+=imu660ra_gyro_transition(imu660ra_gyro_z);
		if(count0==2000)
		{
			gyro_z_lp/=2000.0;
			lp_jishu_flag=2;
		}
		count0++;
	}
	else if(lp_jishu_flag==2)
	{
		
		gyro_z=imu660ra_gyro_transition(imu660ra_gyro_z)-gyro_z_lp;
	}
	
	

}


//.......编码器积分.......//
void Encor_jifen(void)
{
	if(zj_flag_jf==1)
	{
		zj_jf_flag+=Encor[0]*0.002;
	}
	else
	{
		zj_jf_flag=0;
	}
	bm_jf+=Encor[0]*0.002;
	
	if(pd_flag==1)
	{
		pd_jf_num+=Encor[0]*0.002;
	}
	else
	{
		pd_jf_num=0;
	}
	if(zd_flag==1)
	{
		zd_en_jf+=Encor[0]*0.002;
	}
	else
	{
		zd_en_jf=0;
	}
	
	if(jif_enc_flag==1)
	{
		Encor_jf_num[0]+=Encor[0]*0.002;
		
	}
	else
	{
		Encor_jf_num[0]=0;
		
	}
	if(jif_enc_flag1==1)
	{
		Encor_jf_num[1]+=Encor[1]*0.002;
	}
	else
	{
		Encor_jf_num[1]=0;
	}

}

float Icm_lvbo(float num,float xishu)
{
	static float Last_num=0;
	float result=0;
	
	result=num*xishu+(1-xishu)*Last_num;
	return result;
}





