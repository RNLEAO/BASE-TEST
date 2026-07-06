#include "headfile.h"

uint16 adc_num[10]={0};       
float adc_num_max[10]={3100,3000,2400,2400,2400,2400,2400,2400,4000,4000};    //必须用float,因为涉及到除法运算
float adc_num_min[10]={400 ,500 ,600 ,600 ,400 ,700 ,1200 ,800,900 ,200 };
int16 adc_guiyi_num[10]={0};      //必须用int16不能用uint16，因为当采集值小于最小值时无法处理
int16 dianchi_adc=0;


//..........电磁数据采集..........//
void Dianci_ADC_Init(void)
{
	adc_init(ADC_P17,ADC_SYSclk_DIV_2);    //左边横电感
	adc_init(ADC_P06,ADC_SYSclk_DIV_2);    //左边竖电感
	adc_init(ADC_P16,ADC_SYSclk_DIV_2);    //右边竖电感
	adc_init(ADC_P05,ADC_SYSclk_DIV_2);    //右边横电感
	adc_init(ADC_P14,ADC_SYSclk_DIV_2);
	adc_init(ADC_P01,ADC_SYSclk_DIV_2);
	adc_init(ADC_P00,ADC_SYSclk_DIV_2);
	adc_init(ADC_P13,ADC_SYSclk_DIV_2);
	adc_init(ADC_P10,ADC_SYSclk_DIV_2);
	adc_init(ADC_P11,ADC_SYSclk_DIV_2);
	adc_init(ADC_P15,ADC_SYSclk_DIV_2);
}


uint16 adc_mid(ADCN_enum adcn,ADCRES_enum ch)
{
	uint16 i,j,k,tmp;
	i=adc_once(adcn,ch);
	j=adc_once(adcn,ch);
	k=adc_once(adcn,ch);
	if(i>j)
	{
		tmp=i,i=j,j=tmp;
	}
	if(k>j)
	{
		tmp=j;
	}
	else if(k>i)
	{
		tmp=k;
	}
	else
	{
		tmp=i;
	}
	return(tmp);
}

//.............电磁数据处理.........//
uint16 Dianci_average(ADCN_enum adcn,ADCRES_enum ch,uint8 N)
{
	uint16 tmp=0;
	uint8 i;
	for(i=0;i<N;i++)
	{
	  tmp+=adc_mid(adcn,ch);
	}
	tmp=tmp/N;
	return(tmp);
}

//........电磁数据存储........//
void Dianci_Num(void)
{
	adc_num[0]=Dianci_average(ADC_P16,ADC_12BIT,5);  //上左横电感
	adc_num[1]=Dianci_average(ADC_P10,ADC_12BIT,5);  //上右横电感
	adc_num[2]=Dianci_average(ADC_P05,ADC_12BIT,5);  //下左斜电感
	adc_num[3]=Dianci_average(ADC_P00,ADC_12BIT,5);  //下右斜电感
	adc_num[4]=Dianci_average(ADC_P14,ADC_12BIT,5);  //上左竖电感
	adc_num[5]=Dianci_average(ADC_P11,ADC_12BIT,5);  //上右竖电感
	adc_num[6]=Dianci_average(ADC_P13,ADC_12BIT,5);  //上中横电感
	adc_num[7]=Dianci_average(ADC_P01,ADC_12BIT,5);  //下中横电感
	adc_num[8]=Dianci_average(ADC_P06,ADC_12BIT,5);  //下左横电感
	adc_num[9]=Dianci_average(ADC_P17,ADC_12BIT,5);  //下右横电感
}
//........电池检测初始化.......//
void dianchi_csh(void)
{
	if(lp_jishu_flag==0)
	{
		dianchi_adc=Dianci_average(ADC_P15,ADC_8BIT,5);
	}
	
}


//.......数据归一化处理.......//
void Dianci_Guiyi(void)
{
	uint8 i;
	for(i=0;i<10;i++)
	{
		adc_guiyi_num[i]=((adc_num[i]-adc_num_min[i])*200)/(adc_num_max[i]-adc_num_min[i]);
		if(adc_guiyi_num[i]>200){adc_guiyi_num[i]=200;}        //限幅
		if(adc_guiyi_num[i]<0){adc_guiyi_num[i]=0;}
	}
}

//......差比和......//
float Dianci_cbh(uint16 a_num1,uint16 a_num2,uint16 b_num1,uint16 b_num2,uint16 bshu)
{
	float result;
	
	int16 he;
	int16 cha;
	
	
	he=(FX_cbh(a_num1,a_num2)+FX_cbh(b_num1,b_num2)+1);
	cha=FX_cbh(a_num1,a_num2)-FX_cbh(b_num1,b_num2);

		result=((cha*1.0)/(he*1.0))*bshu;     

//	result=((a_num1+a_num2-b_num1-b_num2)/(b_num2+b_num1+a_num2+a_num1+1))*bshu;
	    //a_num+b_num+1这里必须+1，不然的话0/0=999999999999
	return result;
}


//......矢量差比和输入值......//
uint16 FX_cbh(uint16 num1,uint16 num2)
{
	uint16 result=0;
	
	result=sqrt(num1*num1+num2*num2);
	
	return result;
}
//..........电池电量检测............//
void dianchi_jc(void)
{
		if(dianchi_adc<=52&&lp_jishu_flag==0)
		{
			Beep=1;
		}
		else if(lp_jishu_flag!=2)
		{
			Beep=0;
		}
}

//.........扫描赛道................//
void sd_sm(void)
{
	static uint8 i=0;
	
	for(i=0;i<10;i++)
	{
		
	}
}

//.........找最大值...............//
float find_max1(float num)
{
	static float result2=0;

	if(num>=result2)
	{
		result2=num;
	}

	return result2;	
}

//..........找最小值..............//
float find_min(float num1)
{
	static float result1=0;

	if(num1<=result1)
	{
		result1=num1;
	}

	return result1;
}

