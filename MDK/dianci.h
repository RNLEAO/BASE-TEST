#ifndef __DIANCI_H__
#define __DIANCI_H__

#include "headfile.h"

extern uint16 adc_num[10];
extern int16 adc_guiyi_num[10];
extern int16 dianchi_adc;
extern float adc_num_min[10];
extern float adc_num_max[10];

void Dianci_ADC_Init(void);
uint16 Dianci_average(ADCN_enum adcn,ADCRES_enum ch,uint8 N);
void Dianci_Num(void);
void Dianci_Guiyi(void);
float Dianci_cbh(uint16 a_num1,uint16 a_num2,uint16 b_num1,uint16 b_num2,uint16 bshu);
void dianchi_jc(void);
uint16 FX_cbh(uint16 num1,uint16 num2);
void dianchi_csh(void);
float find_max1(float num);
float find_min(float num1);

#endif