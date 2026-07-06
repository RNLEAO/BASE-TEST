#include "headfile.h"

uint8 bz_flag=0;
uint8 sb_num=0;
uint8 zy_bz_flag[1]={0};
uint16 Last_distance=0;
uint8 bizhang_flag=0;          //为1时是避障，为2时是坡道
uint8 bz_pd[4]={1,2,3,3};      //初始为1是避障，为2时坡道
uint16 bz_cs[9]={790,50,540,420,360,420,20,580,60};  //识别距离，角度
//uint16 bz_cs[9]={780,50,560,480,360,480,20,580,60};  //识别距离，角度
uint8 flag_bz_1[3]={1,1,0};
uint8 fg_bz=0;

//..........距离检测.........//
void bizhang_find(void)
{
	if((yuansu_flag==flag_bz_1[0])||flag_bz_1[0]==0)
		{
			flag_bz_1[2]=1;
		}
	if(flag_bz_1[2]==1&&yuansu_flag==1)
	{
		flag_bz_1[2]=2;
	}
	if((yuansu_flag==flag_bz_1[1])&&flag_bz_1[2]==2)
	{
		flag_bz_1[2]=3;
	}
	if(yuansu_flag==1&&cricle_flag1[2]==0                //只能在非元素的情况下才进行距离采集，不然程序会紊乱（问题还没有找到）
		&&(adc_guiyi_num[4]<40&&adc_guiyi_num[5]<40)
		&&((adc_guiyi_num[0]+adc_guiyi_num[1]+adc_guiyi_num[4]+adc_guiyi_num[5])>60))  
	{
		if((bz_pd[sb_num]==1&&flag_bz_1[2]==3)||bz_pd[sb_num]==2)
		{
			dl1b_get_distance();       //获取tof数据
		}
	}
	else
	{
		dl1b_distance_mm=8000;
	}
	if((Last_distance-dl1b_distance_mm)>0&&bizhang_flag==0)
	{
		fg_bz++;
	}
	else
	{
		fg_bz=0;
	}
	if(((fg_bz>8)||((fg_bz>2)&&(dl1b_distance_mm<(bz_cs[0]-40))))&&(dl1b_distance_mm<bz_cs[0]))
	{
		pd_bz_outside();
		fg_bz=0;
	}
	Last_distance=dl1b_distance_mm;
}

void bizhang_jc(void)       //避障检测
{
	if(bz_pd[sb_num]==1&&dl1b_distance_mm<1300&&bizhang_flag==0&&(yuansu_flag==1)&&(Last_distance-dl1b_distance_mm)>0
		&&(speed_ctrl_flag==1||speed_ctrl_flag==7))
	{
		speed_ctrl_flag=7;
		jif_enc_flag1=1;
		if(Encor_jf_num[1]>15)
		{
			speed_ctrl_flag=1;
		}
		
	}
	else if((bizhang_flag!=1)&&yuansu_flag==1)
	{
		speed_ctrl_flag=1;
	}
	if(adc_guiyi_num[4]<30&&adc_guiyi_num[5]<30&&(Encor_jf_num[1]>25)&&yuansu_flag==6&&bz_flag==0)
	{
		yuansu_flag=1;
		jif_enc_flag1=0;
	}
	if(bizhang_flag==1&&bz_flag==0&&(yuansu_flag==1||yuansu_flag==8))
	{
	
		jif_enc_flag1=1;
		jif_flag=1;        //陀螺仪开始积分
		bz_flag=1;         //检测到障碍
		
	}

	if(zy_bz_flag[0]==0)
	{
		if(bz_flag==1&&Encor_jf_num[1]>=9&&(tly_jf_flag<-(int16)bz_cs[1]))
		{
			bz_flag=2;        //达到障碍侧面
		}
		if(bz_flag==2&&Encor_jf_num[1]>=11&&(tly_jf_flag>-5))
		{
			bz_flag=3;        //准备回到赛道
		}
	}
	if(zy_bz_flag[0]==1)
	{
		if(bz_flag==1&&Encor_jf_num[1]>=9&&(tly_jf_flag>bz_cs[1]))
		{
			bz_flag=2;        //达到障碍侧面
		}
		if(bz_flag==2&&Encor_jf_num[1]>=11&&(tly_jf_flag<5))
		{
			speed_ctrl_flag=1;
			bz_flag=3;        //准备回到赛道
		}
	}

	if(bz_flag==3&&(adc_guiyi_num[0]>25||adc_guiyi_num[1]>25||adc_guiyi_num[4]>40||adc_guiyi_num[5]>40)&&((tly_jf_flag<-15)||(tly_jf_flag>15)))
	{
		bz_flag=4;        //回到赛道
	}
//	if(bz_flag==4&&(adc_guiyi_num[1]>40||adc_guiyi_num[0]>40||adc_guiyi_num[4]>40))
	if(bz_flag==4)
	{
		bz_flag=0;
		jif_flag=0;
		bizhang_flag=0;
		

	}
	if(bz_flag!=0)
	{
		yuansu_flag=6;
		speed_ctrl_flag=7;
		Beep=1;
	}
	else if(yuansu_flag==6&&bz_flag==0)
	{
		Beep=0;
		speed_ctrl_flag=1;
	}

}

void bizhang_cl(void)
{
	if(zy_bz_flag[0]==0)
	{
		if(bz_flag==1)
		{
			if(tly_jf_flag>(-(int16)bz_cs[1]+25))
			{
				Angle_Target = -(int16)bz_cs[2];
			}
			else
			{
				Angle_Target=-(int16)bz_cs[3];
			}
				
		}
		if(bz_flag==2)
		{
			if(tly_jf_flag<-15)
			{
				Angle_Target = bz_cs[4];
			}
			else
			{
				Angle_Target=bz_cs[5];
			}
		}
		if(bz_flag==3)
		{
				if(tly_jf_flag<bz_cs[6])
				{
					Angle_Target = bz_cs[7];
				}
				else
				{
					Angle_Target=-(int16)bz_cs[8];
				}	
		}
		if(bz_flag==4||(bz_flag==0&&yuansu_flag==6))
		{
			if(bz_flag==4)
			{
				Angle_Target=-(int16)bz_cs[8];
			}
			else if(bz_flag==0)
			{
				Angle_Target=Turn_cotrl(adc_guiyi_num[0],adc_guiyi_num[4],adc_guiyi_num[1],adc_guiyi_num[5])-120;
			}
		}
	}
	if(zy_bz_flag[0]==1)
	{
		if(bz_flag==1)
		{
			if(tly_jf_flag<(bz_cs[1]+25))
			{
				Angle_Target = bz_cs[2];
			}
			else
			{
				Angle_Target=bz_cs[3];
			}
				
		}
		if(bz_flag==2)
		{
			if(tly_jf_flag>15)
			{
				Angle_Target = -(int16)bz_cs[4];
			}
			else
			{
				Angle_Target=-(int16)bz_cs[5];
			}
		}
		if(bz_flag==3)
		{
				if(tly_jf_flag>(-(int16)bz_cs[6]))
				{
					Angle_Target = -(int16)bz_cs[7];
				}
				else
				{
					Angle_Target=bz_cs[8];
				}	
		}
		if(bz_flag==4||(bz_flag==0&&yuansu_flag==6))
		{
			if(bz_flag==4)
			{
				Angle_Target=bz_cs[8];
			}
			else if(bz_flag==0)
			{
				Angle_Target=Turn_cotrl(adc_guiyi_num[0],adc_guiyi_num[4],adc_guiyi_num[1],adc_guiyi_num[5])-120;
			}
		}
	}
}





/*
坡道和避障的区分，当标志位为1的时候，此时是避障，当标志位为2的时候，此时为坡道
*/
void pd_bz_outside(void)
{
	if(bizhang_flag==0)
	{
		sb_num++;
		bizhang_flag=bz_pd[sb_num-1];
	}
	
	
}
