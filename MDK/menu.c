#include "headfile.h"

/*
key1是行数/数值的减    key2是行数/数值的增   key3是状态的转变   key4是确认按钮,当遇到esc是，直接跳转到上个界面
state_flag是状态标识符  当为1时，是进入界面   当为2时，是数据的改变
caidan_js表示的是菜单的级数，用来进和出界面的标志符
hs_flag表示的是此时箭头指向的行数
gb_flag表示的是箭头的指向
在编写菜单时，第一步是要在主界面中显示增加的菜单的名称，然后就是得进入此界面
在进入界面之后，就可以写一个参数的修改函数来实现参数的修改
在运行中，改参数之前拨码开关至0当所有参数改完之后拨码开关至1，然后关电
开电之前先打开拨码开关，显示字符之后关掉拨码开关
*/
uint8 jm_flag=0;          //菜单标志位
uint8 gb_flag=0;          //光标标志位
uint8 caidan_js=1;        //菜单的级数
uint8 cc_qr_flag=0;       //数据修改确认标志位
uint8 cc_gx_flag=0;       //判断是否是第一次进入菜单
float cs_flag=0;
uint8 dianci_jm_flag=0;
int16 pid_sj_ck[4]={0};                   //速度pid正反操作数组              
uint8 pid_sj_cg[4]={128,128,128,128};   //速度pid数据改变量存储
int16 turn_n_ck[5]={0};
uint8 turn_n_cc[5]={128,128,128,128,128};   //转向内环pid数据改变量存储
int16 pid_ck[5]={0};
uint8 turn_cc[5]={128,128,128,128,128};     //转向外环pid数据改变量存储
uint8 speed_cc[7]={128,128,128,128,128,128,128};     //速度决策该变量存储
uint8 yuansu_cd_flag=0;        //元素菜单标志位
uint8 hs_flag=0;          //行数标志位
uint8 ax_flag=0;          //按键是否按下标志位
uint8 state_flag=0;       //状态标志位
uint8 yuansu_jm_cg_flag=0;   //元素界面切换标志位
uint8 dc_cc_flag=0;              //电磁数据存储标志位
uint8 ui_turn_char[2]={0};       //将uint16转换为uint8存储数据    其中0代表低位，1代表高位
uint16 ui_turn_int=0;            //将uint8转换为uint16存储数据
uint8 i=0; 

void dianci_eprom(void)
{
		gb_move();
		cd_js();
		switch (caidan_js)         //进入到不同的界面
		{
			case 1 :
			caidan_zjm();       break;  //主界面
			case 2 :
			dianci_zx();        break;  //电感最小值
			case 3 :
			dianci_zd();        break;	//电感最大值
			case 4 :
			Sp_xs_jm();         break;  //速度环显示界面
			case 5 :
			turn_n_xs_jm();     break;  //转向内环
			case 6 :
			turn_xs_jm();       break;  //转向外环
			case 7 :
			yuansu_jm_chang();  break;  //元素处理存储函数
			case 8 :
			sudu_xs_jm();       break;  //速度变换
			default:            break;
		}
		xs_tzhuang();              //画面的跳转
		dc_sj_cg();                //存储修改之后的数据
}

//......菜单级数.......//
void cd_js(void)
{
	if(caidan_js==1)
		{
			jm_flag=1;
		}
		else 
		{
			if(yuansu_jm_cg_flag==0)
			{
				jm_flag=2;
			}
			else
			{
				jm_flag=3;
			}
			
		}
}
//..........光标的移动.......//
void gb_move(void)
{
	static uint8 Last_caidan_js=1;
	static uint8 Last_gb_flag=0;
	Last_caidan_js=caidan_js;
	if(key2==0&&state_flag==0)
	{
		ax_flag=1;               //按键按下的标志
		while(key2==0);
		gb_flag++;               //光标的位置
		hs_flag++;               //实际的行数
		if(caidan_js==1)
		{
			if(gb_flag>=6)    //主界面
			{
				gb_flag=6;
			}
		}
	}
	else 
	{
		ax_flag=0;
	}
	if(caidan_js==2||caidan_js==3||caidan_js==8||caidan_js==7)
	{
		if(gb_flag>=9)    //电感界面 //速度控制界面
			{
				gb_flag=9;
			}
	}
	if(caidan_js==4)
	{
		if(gb_flag>=4)    //速度环界面
			{
				gb_flag=4;
			}
	}
	if(caidan_js==5||caidan_js==6)
	{
				if(gb_flag>=5)    //转向内/外环/元素界面
				{
					gb_flag=5;
				}
		
	}

	
	if(key1==0&&state_flag==0)
	{
		while(key1==0);
		if(gb_flag==0)
		{
			gb_flag=0;
			hs_flag=0;
		}
		else
		{
			gb_flag--;
			hs_flag--;
		}
		
	}
		gb_xs(gb_flag);      //光标显示
}


//........显示画面的跳转.........//
void xs_tzhuang(void)
{
	zt_xs();                //状态标识显示
	if(caidan_js==1)        //在主界面
	{
		if(key3==0)
		{
			while (key3==0);
			state_flag++;
			if(state_flag>2)
			{
				state_flag=0;
			}
		}
		if(state_flag==1)           //进入子界面
		{
			if(key4==0)
			{
				while (key4==0);
				if(hs_flag==0)
				{
					caidan_js=2;
				}
				else if(hs_flag==1)
				{
					caidan_js=3;
				}
				else if(hs_flag==2)
				{
					caidan_js=4;
				}
				else if(hs_flag==3)
				{
					caidan_js=5;
				}
				else if(hs_flag==4)
				{
					caidan_js=6;
				}
				else if(hs_flag==5)
				{
					caidan_js=7;
				}
				else if(hs_flag==6)
				{
					caidan_js=8;
				}
				
				ips114_clear(WHITE);
				gb_flag=0;
				hs_flag=0;
				state_flag=0;    //表明上次状态已经执行，清零防止干扰下个界面判断
			}
		}
		if(state_flag==2)   //进入改变的状态中
		{
			state_flag=0;
		}
	}
	if(caidan_js==2)         //修改电感参数
	{
		switch (hs_flag)
		{
			case 0 :adc_num_min[0]=sz_cg(adc_num_min[0]); break;
			case 1 :adc_num_min[1]=sz_cg(adc_num_min[1]); break;
			case 2 :adc_num_min[2]=sz_cg(adc_num_min[2]); break;
			case 3 :adc_num_min[3]=sz_cg(adc_num_min[3]); break;
			case 4 :adc_num_min[4]=sz_cg(adc_num_min[4]); break;
			case 5 :adc_num_min[5]=sz_cg(adc_num_min[5]); break;
			case 6 :adc_num_min[6]=sz_cg(adc_num_min[6]); break;
			case 7 :adc_num_min[7]=sz_cg(adc_num_min[7]); break;
			case 8 :adc_num_min[8]=sz_cg(adc_num_min[8]); break;
			case 9 :adc_num_min[9]=sz_cg(adc_num_min[9]); break;
			case 10:jm_return(); break;
			default : break;
		}
	}
	if(caidan_js==3)
		switch (hs_flag)
		{
			case 0 :adc_num_max[0]=sz_cg(adc_num_max[0]); break;
			case 1 :adc_num_max[1]=sz_cg(adc_num_max[1]); break;
			case 2 :adc_num_max[2]=sz_cg(adc_num_max[2]); break;
			case 3 :adc_num_max[3]=sz_cg(adc_num_max[3]); break;
			case 4 :adc_num_max[4]=sz_cg(adc_num_max[4]); break;
			case 5 :adc_num_max[5]=sz_cg(adc_num_max[5]); break;
			case 6 :adc_num_max[6]=sz_cg(adc_num_max[6]); break;
			case 7 :adc_num_max[7]=sz_cg(adc_num_max[7]); break;
			case 8 :adc_num_max[8]=sz_cg(adc_num_max[8]); break;
			case 9 :adc_num_max[9]=sz_cg(adc_num_max[9]); break;
			case 10:jm_return(); break;
			default : break;
		}
	if(caidan_js==4)     //数据的存储以及界面的返回
	{
		switch (hs_flag)
		{
			case 4 :jm_return(); break;
			default :pid_cc_cg();break;
		}
	}
	if(caidan_js==5||caidan_js==6)
	{
		switch (hs_flag)
		{
			case 5 :jm_return(); break;
			default :pid_cc_cg();break;
		}
	}
	if(caidan_js==7)       //元素界面 
	{
		if(yuansu_jm_cg_flag==0)
		{
			switch (hs_flag)
			{
				case 5  : jm_return();          break;
				default :                       break;
			}
		}
		else
		{
			if(yuansu_jm_cg_flag==4)
			{
				switch (hs_flag)
				{
					case 10 :jm_return();          break;
					default :                     break;
				}
			}
			else if(yuansu_jm_cg_flag==5)
			{
				switch (hs_flag)
				{
					case 6 :jm_return();          break;
					default :                     break;
				}
			}
			else
			{
				switch (hs_flag)
				{
					case 4 :jm_return();          break;
					default :                     break;
				}
			}
			
		}
		if(yuansu_jm_cg_flag==1)
		{
			switch (hs_flag)
			{
				case 0  :cricle_sj[0]=speed_chang(cricle_sj[0]);   break;
				case 1  :cricle_sj[1]=speed_chang(cricle_sj[1]);   break;
				case 2  :cricle_sj[2]=speed_chang(cricle_sj[2]);   break;
				case 3  :cricle_sj[3]=speed_chang(cricle_sj[3]);   break;
				default :                                         break;
			}
		}
		if(yuansu_jm_cg_flag==2) 
		{
			switch (hs_flag)
			{
				case 0  :zhijiao_num[0]=zhijiao_sj_chang(zhijiao_num[0]);   break;
				case 1  :zhijiao_num[1]=zhijiao_sj_chang(zhijiao_num[1]);   break;
				case 2  :zhijiao_num[2]=zhijiao_sj_chang(zhijiao_num[2]);   break;
				default :                                         break;
			}
		}
		if(yuansu_jm_cg_flag==3) 
		{
			switch (hs_flag)
			{
				case 0  :pd_cc[0]=pd_sj_cg(pd_cc[0]);   break;
				case 1  :pd_cc[1]=pd_sj_cg(pd_cc[1]);   break;
				case 2  :pd_cc[2]=pd_sj_cg(pd_cc[2]);   break;
				case 3  :pd_cc[3]=pd_sj_cg(pd_cc[3]);   break;
				default :                                         break;
			}
		}
		if(yuansu_jm_cg_flag==4)
		{
			switch (hs_flag)
			{
				case 0 :zy_bz_flag[0]=bz_sj_cg(zy_bz_flag[0]);  break;
				case 1 :bz_cs[0]=bz_sj_cg(bz_cs[0]);  break;
				case 2 :bz_cs[1]=bz_sj_cg(bz_cs[1]);  break;
				case 3 :bz_cs[2]=bz_sj_cg(bz_cs[2]);  break;
				case 4 :bz_cs[3]=bz_sj_cg(bz_cs[3]);  break;
				case 5 :bz_cs[4]=bz_sj_cg(bz_cs[4]);  break;
				case 6 :bz_cs[5]=bz_sj_cg(bz_cs[5]);  break;
				case 7 :bz_cs[6]=bz_sj_cg(bz_cs[6]);  break;
				case 8 :bz_cs[7]=bz_sj_cg(bz_cs[7]);  break;
				case 9 :bz_cs[8]=bz_sj_cg(bz_cs[8]);  break;
				default :                                       break;
			}
		}
		if(yuansu_jm_cg_flag==5)
		{
			switch (hs_flag)
			{
				case 0  :bz_pd[0]=sx_cg(bz_pd[0]);   break;
				case 1  :bz_pd[1]=sx_cg(bz_pd[1]);   break;
				case 2  :bz_pd[2]=sx_cg(bz_pd[2]);   break;
				case 3  :bz_pd[3]=sx_cg(bz_pd[3]);   break;
				case 4  :flag_bz_1[0]=speed_chang(flag_bz_1[0]);
				case 5  :flag_bz_1[1]=speed_chang(flag_bz_1[1]);
				default :                            break;
			}
		}
		
	}
	if(caidan_js==8)    //速度界面修改参数
	{
		switch (hs_flag)
		{
			case 0 :speed_cc[0]=speed_chang(speed_cc[0]); break;
			case 1 :speed_cc[1]=speed_chang(speed_cc[1]); break;
			case 2 :speed_cc[2]=speed_chang(speed_cc[2]); break;
			case 3 :speed_cc[3]=speed_chang(speed_cc[3]); break;
			case 4 :speed_cc[4]=speed_chang(speed_cc[4]); break;
			case 5 :speed_cc[5]=speed_chang(speed_cc[5]); break;
			case 6 :speed_cc[6]=speed_chang(speed_cc[6]); break;
			case 7 :jm_return();          break;
			default :                     break;
		}

	}
}

//........修改速度数据......//
int16 speed_chang(int16 speed_num)
{
	if(key3==0)
	{
		while(key3==0);
		state_flag++;
		if(state_flag>3)
		{
			state_flag=0;
		}
	}
	if(state_flag==2)
	{
		if(key1==0)
		{
			while (key1==0);
			speed_num-=1;
		}
		if(key2==0)
		{
			while(key2==0);
			speed_num+=1;
		}
		if(key4==0)
		{
			while(key4==0);
			ips114_clear(WHITE);
			state_flag=0;
		}
	}
	return speed_num;
}

//........修改电磁数值.......//
uint16 sz_cg(uint16 num)
{
	if(key3==0)
	{
		while(key3==0);
		state_flag++;
		if(state_flag>3)
		{
			state_flag=0;
		}
	}
	if(state_flag==2)
	{
		if(key1==0)
		{
			while (key1==0);
			num-=100;
		}
		if(key2==0)
		{
			while(key2==0);
			num+=100;
		}
		if(key4==0)
		{
			while(key4==0);
			ips114_clear(WHITE);
			state_flag=0;
		}
	}
	return num;
}

//........直角数据的修改......//
uint16 zhijiao_sj_chang(uint16 zj_num1)
{
	if(key3==0)
	{
		while(key3==0);
		state_flag++;
		if(state_flag>3)
		{
			state_flag=0;
		}
	}
	if(state_flag==2)
	{
		if(key1==0)
		{
			while (key1==0);
			zj_num1-=10;
		}
		if(key2==0)
		{
			while(key2==0);
			zj_num1+=10;
		}
		if(key4==0)
		{
			while(key4==0);
			ips114_clear(WHITE);
			state_flag=0;
		}
	}
	return zj_num1;
}

//........坡道数据修改.......//
uint8 pd_sj_cg(uint8 num_pd)
{
	if(key3==0)
	{
		while(key3==0);
		state_flag++;
		if(state_flag>3)
		{
			state_flag=0;
		}
	}
	if(state_flag==2)
	{
		if(hs_flag==0)
		{
			if(key1==0)
			{
				while(key1==0);
				num_pd+=50;
			}
			if(key2==0)
			{
				while(key2==0);
				num_pd-=50;
			}
		}
		else
		{
			if(key1==0)
			{
				while(key1==0);
				num_pd+=5;
			}
			if(key2==0)
			{
				while(key2==0);
				num_pd-=5;
			}
		}
		if(key4==0)
		{
			while(key4==0);
			ips114_clear(WHITE);
			state_flag=0;
		}
	}
	return num_pd;
}

//........避障数据修改.......//
uint16 bz_sj_cg(uint16 bz_num)
{
	
	if(key3==0)
			{
				while(key3==0);
				state_flag++;
				if(state_flag>3)
				{
					state_flag=0;
				}
			}
			if(state_flag==2)
			{
				if(hs_flag==0)
				{
					if(key1==0)
					{
						while(key1==0);
						bz_num=0;
					}
					if(key2==0)
					{
						while(key2==0);
						bz_num=1;
					}
				}
				else
				{
					if(key1==0)
					{
						while(key1==0);
						bz_num+=5;
					}
					if(key2==0)
					{
						while(key2==0);
						bz_num-=5;
					}
				}
				if(key4==0)
				{
					while(key4==0);
					ips114_clear(WHITE);
					state_flag=0;
				}
			}
	return bz_num;
}


//.........pid数据修改........//
void pid_cc_cg(void)
{
	if(key3==0)
	{
		while(key3==0);
		state_flag++;
		if(state_flag>3)
		{
			state_flag=0;
		}
	}
	if(state_flag==2)         //表明可以修改参数 
	{
		switch (caidan_js)      //速度pid
		{
			case 4 :
			{
				switch (hs_flag)
				{
					case 0 :                    //speed_kp
					{
						if(key1==0)
						{
							while (key1==0);
							pid_sj_cg[0]-=10;
						}
						if(key2==0)
						{
							while(key2==0);
							pid_sj_cg[0]+=10;
						}
					}
					break;
					case 1 :                   //speed_ki
					{
						if(key1==0)
						{
							while (key1==0);
							pid_sj_cg[1]-=2;
						}
						if(key2==0)
						{
							while(key2==0);
							pid_sj_cg[1]+=2;
						}
					}
					break;
					case 2 :                  //speed_kd
					{
						if(key1==0)
						{
							while (key1==0);
							pid_sj_cg[2]-=20;
						}
						if(key2==0)
						{
							while(key2==0);
							pid_sj_cg[2]+=20;
						}
					}
					break;
					case 3 :                 //speed_out_limit
					{
						if(key1==0)
						{
							while (key1==0);
							pid_sj_cg[3]-=100;
						}
						if(key2==0)
						{
							while(key2==0);
							pid_sj_cg[3]+=100;
						}
					}
					break;
					default : break;
				}
			}
			break;
			case 5 :                                //转向pid                   
			{
				switch (hs_flag)
				{
					case 0 :                            //turn_n_kp
					{
						if(key1==0)
						{
							while (key1==0);
							turn_n_cc[0]-=1;
						}
						if(key2==0)
						{
							while(key2==0);
							turn_n_cc[0]+=1;
						}
					}
					break;
					case 1 :                             //turn_n_ki
					{
						if(key1==0)
						{
							while (key1==0);
							turn_n_cc[1]-=1;
						}
						if(key2==0)
						{
							while(key2==0);
							turn_n_cc[1]+=1;
						}
					}
					break;
					case 2 :                             //turn_n_kd
					{
						if(key1==0)
						{
							while (key1==0);
							turn_n_cc[2]-=2;
						}
						if(key2==0)
						{
							while(key2==0);
							turn_n_cc[2]+=2;
						}
					}
					break;
					case 3 :                           //turn_n_ki_limit
					{
						if(key1==0)
						{
							while (key1==0);
							turn_n_cc[3]-=5;
						}
						if(key2==0)
						{
							while(key2==0);
							turn_n_cc[3]+=5;
						}
					}
					break; 
					case 4 :                           //turn_n_out_limit
					{
						if(key1==0)
						{
							while (key1==0);
							turn_n_cc[4]-=10;
						}
						if(key2==0)
						{
							while(key2==0);
							turn_n_cc[4]+=10;
						}
					}
					default : break;
				}
			}
			break;
			case 6 :                              //转向外环
			{
				switch (hs_flag)
				{
					case 0 :                          //turn_kp
					{
						if(key1==0)
						{
							while (key1==0);
							turn_cc[0]-=1;
						}
						if(key2==0)
						{
							while(key2==0);
							turn_cc[0]+=1;
						}
					}
					break;
					case 1 :                         //turn_ki
					{
						if(key1==0)
						{
							while (key1==0);
							turn_cc[1]-=2;
						}
						if(key2==0)
						{
							while(key2==0);
							turn_cc[1]+=2;
						}
					}
					break;
					case 2 :                          //turn_kd
					{
						if(key1==0)
						{
							while (key1==0);
							turn_cc[2]-=5;
						}
						if(key2==0)
						{
							while(key2==0);
							turn_cc[2]+=5;
						}
					}
					break;
					case 3 :                         //turn_ki_limit
					{
						if(key1==0)
						{
							while (key1==0);
							turn_cc[3]-=5;
						}
						if(key2==0)
						{
							while(key2==0);
							turn_cc[3]+=5;
						}
					}
					break;
					case 4 :                          //turn_out_limit
					{
						if(key1==0)
						{
							while (key1==0);
							turn_cc[4]-=10;
						}
						if(key2==0)
						{
							while(key2==0);
							turn_cc[4]+=10;
						}
					}
					default : break;
				}
			}
			break;
			default : break;
		}
		if(key4==0)                           //确定修改之后的参数
		{
			while(key4==0);
			ips114_clear(WHITE);
			state_flag=0;
		}
	}
}

//.........存储修改之后的数据......//
void dc_sj_cg(void)
{
	static uint8 i=0;
	static uint8 ad=0;
	
	if(boma2==1)          //表明所有数据均已修改完毕
	{
		ips114_showstr(100,7,"again :");
		if(key4==0)
		{
			while(key4==0);
			ips114_showstr(160,7,"yes :");
			cc_qr_flag=1;
		}
		if(cc_qr_flag==1)
		{
			for(i=0;i<=63;i++)
			{
				if(i==0)          //存储数据之前清除flash区
				{
					iap_erase_page(0x64);
				}
				if(i<10)
				{
					sj_turn_xg(adc_num_min[i],i);
				}
				else if(i<20)
				{
					sj_turn_xg(adc_num_max[i-10],i);
				}
				else if(i<34)          //pid数据从0x28开始存储
				{
					sj_turn(i);
				}
				else if(i==34)
				{
					iap_write_bytes(54,zy_bz_flag,1);
				}
				else if(i<=41)
				{
					iap_write_bytes(55,speed_cc,7);
				}
				else if(i<=45)
				{
					iap_write_bytes(62,bz_pd,4);
				}
				else if(i<=48)
				{
					if(i==46)
					{
						sj_turn_xg(zhijiao_num[0],33);
					}
					if(i==47)
					{
						sj_turn_xg(zhijiao_num[1],34);
					}
					if(i==48)
					{
						sj_turn_xg(zhijiao_num[2],35);
					}
				}
				else if(i<=57)
				{
					sj_turn_xg(bz_cs[(i-49)],(uint8)(i-13));
				}
				else if(i<=61)
				{
					iap_write_bytes(90,pd_cc,4);
				}
				else if(i==62)
				{
					iap_write_bytes(94,cricle_sj,4);
				}
				else if(i==63)
				{
					iap_write_bytes(99,flag_bz_1,2);
				}
			}
			
		}
		
		
	}
	if(boma2!=ad)
	{
		cc_qr_flag=0;
		ips114_showstr(100,7,"                  ");
		
	}
	ad=boma2;
}
//..........数据的转换与修改.........//
void sj_turn_xg(uint16 num,uint8 dz)
{
	ui16_turn_ui8(num);
	iap_write_bytes(dz*2,ui_turn_char,2);
	ui_turn_char[0]=0;
	ui_turn_char[1]=0;
	
}

//..........数据的修改.............//
void sj_turn(uint8 dz)
{
	if(dz+20<44)
	{
		iap_write_bytes(40,pid_sj_cg,4);
	}
	else if(dz+20<49)
	
	{
		iap_write_bytes(44,turn_n_cc,5);
	}
	else if(dz+20<54)
	{
		iap_write_bytes(49,turn_cc,5);
	}
}


//........速度环显示界面......//
void Sp_xs_jm(void)
{
	
	for(i=0;i<4;i++)           //pid_sj_cg是无符号的整型，没有正负
	{
		if(cc_gx_flag==1)
		{
			pid_sj_cg[i]=128;
		}
		pid_sj_ck[i]=pid_sj_cg[i];
	}
	cc_gx_flag=0;
	ips114_showstr(0,0,"err_kp :");       ips114_showfloat(60,0,pid_canshu[0]+(pid_sj_ck[0]-128),3,3);     
	ips114_showstr(0,1,"er_kd :");       ips114_showfloat(60,1,pid_canshu[1]+(pid_sj_ck[1]-128),3,3);  
	ips114_showstr(0,2,"er_kp :");       ips114_showfloat(60,2,pid_canshu[2]+(pid_sj_ck[2]-128),3,3);  
	ips114_showstr(0,3,"out_l :");    ips114_showfloat(60,3,pid_canshu[3]+(pid_sj_ck[3]-128),4,3);  
	ips114_showstr(0,4,"Esc :");
}
//........转向内环显示界面....//
void turn_n_xs_jm(void)
{
	for(i=0;i<5;i++)
	{
		if(cc_gx_flag==1)
		{
			turn_n_cc[i]=128;
		}
		turn_n_ck[i]=turn_n_cc[i];
	}
	cc_gx_flag=0;
	ips114_showstr(0,0,"kp :");       ips114_showfloat(60,0,turn_n_pid_canshu[0]+(turn_n_ck[0]-128)/10.0,3,3);     
	ips114_showstr(0,1,"ki :");       ips114_showfloat(60,1,turn_n_pid_canshu[1]+(turn_n_ck[1]-128)/100.0,3,3);  
	ips114_showstr(0,2,"kd :");       ips114_showfloat(60,2,turn_n_pid_canshu[2]+(turn_n_ck[2]-128)/1000.0,3,3);  
	ips114_showstr(0,3,"i_l :");      ips114_showfloat(60,3,turn_n_pid_canshu[3]+(turn_n_ck[3]-128),3,3);
	ips114_showstr(0,4,"out_l :");    ips114_showfloat(60,4,turn_n_pid_canshu[4]+(turn_n_ck[4]-128),3,3); 
	ips114_showstr(0,5,"Esc :");	
}
//........转向外环显示界面....//
void turn_xs_jm(void)
{
	for(i=0;i<5;i++)
	{
		if(cc_gx_flag==1)
		{
			turn_cc[i]=128;
		}
		pid_ck[i]=turn_cc[i];
	}
	cc_gx_flag=0;
	ips114_showstr(0,0,"kp :");       ips114_showfloat(60,0,pid_turn_canshu[0]+(pid_ck[0]-128)/5.0,3,3);     
	ips114_showstr(0,1,"ki :");       ips114_showfloat(60,1,pid_turn_canshu[1]+(pid_ck[1]-128)*0,3,3);  
	ips114_showstr(0,2,"kd :");       ips114_showfloat(60,2,pid_turn_canshu[2]+(pid_ck[2]-128)/100.0,3,3);  
	ips114_showstr(0,3,"i_l :");      ips114_showfloat(60,3,pid_turn_canshu[3]+(pid_ck[3]-128)*0,3,3);
	ips114_showstr(0,4,"out_l :");    ips114_showfloat(60,4,pid_turn_canshu[4]+(pid_ck[4]-128),3,3); 
	ips114_showstr(0,5,"Esc :");	
}
//........返回上一个界面......//
void jm_return(void)
{     
	if(key4==0)            //面对返回上一级时，按下key4就直接返回
	{
		while(key4==0);
		ips114_clear(WHITE);
		if(caidan_js!=7)
		{
			caidan_js=1;
		}
		else
		{
			if(jm_flag==3)
			{
//				caidan_js=7;
				yuansu_jm_cg_flag=0;
			}
			else if(jm_flag==2)
			{
				caidan_js=1;
			}
		}
		
		gb_flag=0;
		hs_flag=0;
	}
}
//...........状态标识符......//
void zt_xs(void)
{
	if(state_flag==0)
	{
		ips114_showstr(200,0,"  ");
	}
	if(state_flag==1)
	{
		ips114_showstr(200,0,"in");
	}
	if(state_flag==2)
	{
		ips114_showstr(200,0,"cg");
	}
}
//.......光标显示.......//
void gb_xs(uint8 x)
{
	static uint8 Last_x=0;
	if (Last_x!=x)
	{
		gb_fresh();
		ips114_showstr(180,x,"<-");
		Last_x=x;
	}
	else
	{
			ips114_showstr(180,x,"<-");
	}
}
	

//.........主界面菜单..........//
void caidan_zjm(void)
{
	ips114_showstr(0,0,"dianci min:");
	ips114_showstr(0,1,"dianci max:");
	ips114_showstr(0,2,"speed_pid:");
	ips114_showstr(0,3,"turn_nei_pid:");
	ips114_showstr(0,4,"error_pid:");
	ips114_showstr(0,5,"yuansu:");
	ips114_showstr(0,6,"Speed:");
	
}

//.......速度显示界面..........//
void sudu_xs_jm(void)
{
	if(cc_gx_flag==1)
	{
		for(i=0;i<7;i++)
		{
			speed_cc[i]=128;
		}
	}
	cc_gx_flag=0;
	
	ips114_showstr(0,0,"normal");            ips114_showint16(80,0,(int16)(speed_cotrl[0]+speed_cc[0])-128);
	ips114_showstr(0,1,"crcrice");           ips114_showint16(80,1,(int16)(speed_cotrl[1]+speed_cc[1])-128);
	ips114_showstr(0,2,"cricle");            ips114_showint16(80,2,(int16)(speed_cotrl[2]+speed_cc[2])-128);
	ips114_showstr(0,3,"podao");             ips114_showint16(80,3,(int16)(speed_cotrl[3]+speed_cc[3])-128);
	ips114_showstr(0,4,"zhijiao");           ips114_showint16(80,4,(int16)(speed_cotrl[4]+speed_cc[4])-128);
	ips114_showstr(0,5,"bizhang");           ips114_showint16(80,5,(int16)(speed_cotrl[5]+speed_cc[5])-128);
	ips114_showstr(0,6,"acclce");            ips114_showint16(80,6,(int16)(speed_cotrl[6]+speed_cc[6])-128);
	ips114_showstr(0,7,"Esc:");
}

//........元素显示主界面...........//
void yuansu_xs_zjm(void)
{
	ips114_showstr(0,0,"cricle:");
	ips114_showstr(0,1,"zhijiao:");
	ips114_showstr(0,2,"podao:");
	ips114_showstr(0,3,"bizhang:");
	ips114_showstr(0,4,"biz_pod_sx:");
	ips114_showstr(0,5,"Esc:");
}

//.......圆环界面........//
void cricle_jm(void)
{
	ips114_showstr(0,0,"in bili");                ips114_showfloat(100,0,(float)cricle_sj[0],2,1);
	ips114_showstr(0,1,"read out bili");          ips114_showfloat(100,1,cricle_sj[1]*0.1,2,1);
	ips114_showstr(0,2,"out bili");               ips114_showfloat(100,2,cricle_sj[2]*0.1,2,1);
	ips114_showstr(0,3,"affter out bili");        ips114_showfloat(100,3,cricle_sj[3]*0.1,2,1);
	ips114_showstr(0,4,"Esc:");
}


//.......坡道界面.......//
void podao_jm(void)
{
	ips114_showstr(0,0,"juli");           ips114_showuint16(100,0,pd_cc[0]+300);
	ips114_showstr(0,1,"upjifen");        ips114_showuint16(100,1,pd_cc[1]);
	ips114_showstr(0,2,"downspeed");      ips114_showuint16(100,2,pd_cc[2]);
	ips114_showstr(0,3,"Alljifen");    	  ips114_showuint16(100,3,pd_cc[3]);
	ips114_showstr(0,4,"Esc:");
}

//.......直角界面.......//
void zhijiao_jm(void)
{
	ips114_showstr(0,0,"angle30");        ips114_showuint16(80,0,zhijiao_num[0]);
	ips114_showstr(0,1,"angle60");        ips114_showuint16(80,1,zhijiao_num[1]);
	ips114_showstr(0,2,"angle80");        ips114_showuint16(80,2,zhijiao_num[2]);
	ips114_showstr(0,4,"Esc:");
}

//.......避障——坡道顺序界面....//
void pd_bz_xs_jm(void)
{
	ips114_showstr(0,0,"first:");         ips114_showint8(80,0,bz_pd[0]);
	ips114_showstr(0,1,"secnod:");        ips114_showint8(80,1,bz_pd[1]);
	ips114_showstr(0,2,"thrist:");        ips114_showint8(80,2,bz_pd[2]);
	ips114_showstr(0,3,"forth:");         ips114_showint8(80,3,bz_pd[3]);
	ips114_showstr(0,4,"for_bz:");         ips114_showint8(80,4,flag_bz_1[0]);
	ips114_showstr(0,5,"for_for_bz:");         ips114_showint8(80,5,flag_bz_1[1]);
	if(flag_bz_1[0]==2||flag_bz_1[1]==2){ips114_showstr(80,6,"Cricle:");}
	if(flag_bz_1[0]==3||flag_bz_1[1]==3){ips114_showstr(80,6,"podao:");}
	if(flag_bz_1[0]==4||flag_bz_1[1]==4){ips114_showstr(80,6,"tangle:");}
	if(flag_bz_1[0]==1||flag_bz_1[1]==1){ips114_showstr(80,6,"normal:");}
	ips114_showstr(0,6,"Esc:");
	ips114_showstr(0,7,"1 is bizhang:");
	ips114_showstr(80,7,"2 is podao:");
}

//......顺序修改函数......//
uint8 sx_cg(uint8 sx_num)
{
	if(key3==0)
	{
		while(key3==0);
		state_flag++;
		if(state_flag>3)
		{
			state_flag=0;
		}
	}
	if(state_flag==2)
	{
		if(key1==0)
		{
			while (key1==0);
			sx_num=1;
		}
		if(key2==0)
		{
			while(key2==0);
			sx_num=2;
		}
		if(key4==0)
		{
			while(key4==0);
			ips114_clear(WHITE);
			state_flag=0;
		}
	}
	return sx_num;
}

//.......避障界面.......//
void bizhang_jm(void)
{
	static int8 hd_h=0,Last_hd_h=0;
	dianci_jm_flag=hs_flag;
		if(dianci_jm_flag<8)
		{
			hd_h=0;
		}
		else 
		{
			hd_h=7-dianci_jm_flag;
			
		}
		
		if(Last_hd_h>hd_h)             //正在往下调
		{
			if(ax_flag==1&&hd_h!=0)         //防止出现在没按下按键时也移动
			{
				gb_flag-=1;
				ips114_clear(WHITE);
			}
		}
		else if(gb_flag!=dianci_jm_flag)
		{
			gb_flag=7;
		}
		Last_hd_h=hd_h;
	ips114_showstr(0,hd_h+0,"bz_flag : ");         ips114_showint8(100,hd_h+0,zy_bz_flag[0]);
	ips114_showstr(0,hd_h+1,"distance : ");        ips114_showint16(100,hd_h+1,bz_cs[0]);
	ips114_showstr(0,hd_h+2,"fir_angle : ");       ips114_showint16(100,hd_h+2,bz_cs[1]);
	ips114_showstr(0,hd_h+3,"fir_err : ");         ips114_showint16(100,hd_h+3,bz_cs[2]);
	ips114_showstr(0,hd_h+4,"sec_error : ");       ips114_showint16(100,hd_h+4,bz_cs[3]);
	ips114_showstr(0,hd_h+5,"san_error : ");       ips114_showint16(100,hd_h+5,bz_cs[4]);
	ips114_showstr(0,hd_h+6,"for_error : ");       ips114_showint16(100,hd_h+6,bz_cs[5]);
	ips114_showstr(0,hd_h+7,"Last_angle : ");      ips114_showint16(100,hd_h+7,bz_cs[6]);
	ips114_showstr(0,hd_h+8,"last_error : ");      ips114_showint16(100,hd_h+8,bz_cs[7]);
	ips114_showstr(0,hd_h+9,"Last_t_error : ");    ips114_showint16(100,hd_h+9,bz_cs[8]);
	
	if(zy_bz_flag[0]==0)
	{
		ips114_showstr(160,0,"r ");
	}
	else
	{
		ips114_showstr(160,0,"l ");
	}
	ips114_showstr(0,hd_h+10,"Esc:");
}
//.......元素界面切换...........//
void yuansu_jm_chang(void)
{
	
//为0时在主界面，为1时，在圆环界面，为2时，在直角界面，为3时，在坡道界面
//为4时，在避障界面
	
	gb_move();              //光标的移动
	zt_xs();                //状态标识显示
	
	if(caidan_js==7&&jm_flag==2)
	{
		yuansu_jm_cg_flag=0;
	}
	if(key3==0)
	{
		while(key3==0);
		state_flag++;
		if(state_flag>3)
		{
			state_flag=0;
		}
	}
	if(state_flag==1)   //进入新的界面 
	{
		if(key4==0)
		{
			while(key4==0);
			jm_flag=3;
			if(hs_flag==0)
			{
				yuansu_jm_cg_flag=1;
			}
			else if(hs_flag==1)
			{
				yuansu_jm_cg_flag=2;
			}
			else if(hs_flag==2)
			{
				yuansu_jm_cg_flag=3;
			}
			else if(hs_flag==3)
			{
				yuansu_jm_cg_flag=4;
			}
			else if(hs_flag==4)
			{
				yuansu_jm_cg_flag=5;
			}
			ips114_clear(WHITE);
			gb_flag=0;
			hs_flag=0;
			state_flag=0;    //表明上次状态已经执行，清零防止干扰下个界面判断
		}
	}
	switch (yuansu_jm_cg_flag)
	{
		case 0  :yuansu_xs_zjm(); break;
		case 1  :cricle_jm();     break;
		case 2  :zhijiao_jm();    break;
		case 3  :podao_jm();      break;
		case 4  :bizhang_jm();    break;
		case 5  :pd_bz_xs_jm();   break;
		default :                 break;
	}
}

//........电磁最大值显示界面.......//
void dianci_zd(void)
{
	static int8 hd_h=0,Last_hd_h=0;
	dianci_jm_flag=hs_flag;
		if(dianci_jm_flag<8)
		{
			hd_h=0;
		}
		else 
		{
			hd_h=7-dianci_jm_flag;
			
		}
		
		if(Last_hd_h>hd_h)             //正在往下调
		{
			if(ax_flag==1&&hd_h!=0)         //防止出现在没按下按键时也移动
			{
				gb_flag-=1;
				ips114_clear(WHITE);
			}
		}
		else if(gb_flag!=dianci_jm_flag)
		{
			gb_flag=7;
		}
		Last_hd_h=hd_h;
		 
			ips114_showint16(0,hd_h+0,adc_num_max[0]);     ips114_showstr(60,hd_h+0,"0");				ips114_showint16(80,hd_h+0,adc_num[0]);
			ips114_showint16(0,hd_h+1,adc_num_max[1]);     ips114_showstr(60,hd_h+1,"1");				ips114_showint16(80,hd_h+1,adc_num[1]);
			ips114_showint16(0,hd_h+2,adc_num_max[2]);   	 ips114_showstr(60,hd_h+2,"2");				ips114_showint16(80,hd_h+2,adc_num[2]);
			ips114_showint16(0,hd_h+3,adc_num_max[3]);  	 ips114_showstr(60,hd_h+3,"3");				ips114_showint16(80,hd_h+3,adc_num[3]);
			ips114_showint16(0,hd_h+4,adc_num_max[4]);		 ips114_showstr(60,hd_h+4,"4");				ips114_showint16(80,hd_h+4,adc_num[4]);
			ips114_showint16(0,hd_h+5,adc_num_max[5]); 		 ips114_showstr(60,hd_h+5,"5");				ips114_showint16(80,hd_h+5,adc_num[5]);
			ips114_showint16(0,hd_h+6,adc_num_max[6]);     ips114_showstr(60,hd_h+6,"6");  			ips114_showint16(80,hd_h+6,adc_num[6]);
			ips114_showint16(0,hd_h+7,adc_num_max[7]);		 ips114_showstr(60,hd_h+7,"7");				ips114_showint16(80,hd_h+7,adc_num[7]);
			ips114_showint16(0,hd_h+8,adc_num_max[8]);   	 ips114_showstr(60,hd_h+8,"8");				ips114_showint16(80,hd_h+8,adc_num[8]);
			ips114_showint16(0,hd_h+9,adc_num_max[9]);   	 ips114_showstr(60,hd_h+9,"9");				ips114_showint16(80,hd_h+9,adc_num[9]);
			ips114_showstr(0,hd_h+10,"Esc :");
}

//........电磁最小值显示界面.......//
void dianci_zx(void)
{
	static int8 hd_h=0,Last_hd_h=0;
	dianci_jm_flag=hs_flag;
		if(dianci_jm_flag<8)
		{
			hd_h=0;
		}
		else 
		{
			hd_h=7-dianci_jm_flag;
			
		}
		
		if(Last_hd_h>hd_h)             //正在往下调
		{
			if(ax_flag==1&&hd_h!=0)         //防止出现在没按下按键时也移动
			{
				gb_flag-=1;
				ips114_clear(WHITE);
			}
		}
		else if(gb_flag!=dianci_jm_flag)
		{
			gb_flag=7;
		}
		Last_hd_h=hd_h;
		 
			ips114_showint16(0,hd_h+0,adc_num_min[0]);     ips114_showstr(60,hd_h+0,"0");						ips114_showint16(80,hd_h+0,adc_num[0]);
			ips114_showint16(0,hd_h+1,adc_num_min[1]);     ips114_showstr(60,hd_h+1,"1");						ips114_showint16(80,hd_h+1,adc_num[1]);
			ips114_showint16(0,hd_h+2,adc_num_min[2]);   	 ips114_showstr(60,hd_h+2,"2");						ips114_showint16(80,hd_h+2,adc_num[2]);
			ips114_showint16(0,hd_h+3,adc_num_min[3]);  	 ips114_showstr(60,hd_h+3,"3");						ips114_showint16(80,hd_h+3,adc_num[3]);
			ips114_showint16(0,hd_h+4,adc_num_min[4]);		 ips114_showstr(60,hd_h+4,"4");						ips114_showint16(80,hd_h+4,adc_num[4]);
			ips114_showint16(0,hd_h+5,adc_num_min[5]); 		 ips114_showstr(60,hd_h+5,"5");						ips114_showint16(80,hd_h+5,adc_num[5]);
			ips114_showint16(0,hd_h+6,adc_num_min[6]);     ips114_showstr(60,hd_h+6,"6");  					ips114_showint16(80,hd_h+6,adc_num[6]);
			ips114_showint16(0,hd_h+7,adc_num_min[7]);		 ips114_showstr(60,hd_h+7,"7");						ips114_showint16(80,hd_h+7,adc_num[7]);
			ips114_showint16(0,hd_h+8,adc_num_min[8]);   	 ips114_showstr(60,hd_h+8,"8");						ips114_showint16(80,hd_h+8,adc_num[8]);
			ips114_showint16(0,hd_h+9,adc_num_min[9]);   	 ips114_showstr(60,hd_h+9,"9");						ips114_showint16(80,hd_h+9,adc_num[9]);
			ips114_showstr(0,hd_h+10,"Esc :");
}

//...........光标刷新.........//
void gb_fresh(void)
{
	ips114_showstr(180,0,"    ");
	ips114_showstr(180,1,"    ");
	ips114_showstr(180,2,"    ");
	ips114_showstr(180,3,"    ");
	ips114_showstr(180,4,"    ");
	ips114_showstr(180,5,"    ");
	ips114_showstr(180,6,"    ");
	ips114_showstr(180,7,"    ");
	ips114_showstr(180,8,"    ");
	ips114_showstr(180,9,"    ");
}

//...........将uint16转换为uint8.......//
void ui16_turn_ui8(uint16 num)
{
	ui_turn_char[1] = num >> 8;//b向右移8位，0x3c；
	ui_turn_char[0] = num & 0xff;//b与上0xff，得到0x2d
	
	
}

//.........将uint8转换为uint16..........//
uint16 ui8_turn_ui16(uint8 num1,uint8 num2)
{
	uint16 result=0;
	result= num1 | (num2 << 8);
	return result;
}

