#ifndef  __BIZHANG_H__
#define  __BIZHANG_H__

#include "headfile.h"

extern uint8 bz_flag;
extern uint8 zy_bz_flag[1];
extern uint8 fg_bz;
extern uint8 bizhang_flag;
extern uint8 sb_num;
extern uint8 bz_pd[4];
extern uint16 bz_cs[9];
extern uint8 flag_bz_1[3];

void bizhang_jc(void);
void bizhang_cl(void);
void bizhang_find(void);
void pd_bz_outside(void);

#endif