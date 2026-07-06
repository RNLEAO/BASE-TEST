#ifndef __ANGLE_H__
#define __ANGLE_H__


#include "headfile.h"

extern float Icm_Value;
extern float gyro_z;
extern float gyro_z_lp;
extern uint8 lp_jishu_flag;
extern float Encor_jf_num[2];
extern uint8 jif_flag;
extern uint8 jif_enc_flag;
extern float tly_jf_flag;
extern float bm_jf;
extern uint8 jif_enc_flag1;
extern uint8 cc_yh_flag;
extern float cricle_jf_flag11;
extern uint8 zd_flag;
extern float zd_en_jf;
extern float zj_jf_flag;
extern uint8 zj_flag_jf;
extern uint8 pd_flag;
extern float pd_jf_num;

void ICM_jifen(void);
void ICM_getnum(void);
void Encor_jifen(void);
float Icm_lvbo(float num,float xishu);


#endif