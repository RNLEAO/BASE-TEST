#ifndef __YUANSU_H__
#define __YUANSU_H__

#include "headfile.h"

extern uint8 cricle_flag1[3];
extern uint8 flag0[1];
extern uint8 yuansu_flag;
extern uint8 cricle_jf_flag;
extern uint16 flag_c;
extern uint8 flag_zhijiao;
extern uint16 zhijiao_num[3];
extern uint8 pd_cc[4];
extern uint8 zj_flag;
extern uint8 sz_zj;
extern uint8 cricle_sj[4];

void pand_yuamsu(void);
void podao_pd(void);
void Cricle_pd(void);
void zhijiao_pd(void);
void zhidao_pd(void);
void zhijiao_cl(void);
void cricle_cl(void);
//void sz_cl(void);

#endif