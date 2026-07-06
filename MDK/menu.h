#ifndef __MENU_H__
#define __MENU_H__

#include "headfile.h"


extern uint16 ui_turn_int;
extern uint8 ui_turn_char[2];
extern uint8 pid_sj_cg[4];
extern uint8 turn_n_cc[5];
extern uint8 turn_cc[5];
extern uint8 jm_flag;
extern uint8 caidan_js;
extern int16 pid_sj_ck[4];
extern int16 turn_n_ck[5];
extern int16 pid_ck[5];
extern float cs_flag;
extern uint8 cc_gx_flag;
extern uint8 yuansu_cd_flag;
extern uint8 speed_cc[7];
extern uint8 yuansu_jm_cg_flag;
extern uint8 yuansu_cc_flag[4];

void dianci_zx(void);
void dianci_zd(void);
void cd_js(void);
void dianci_eprom(void);
void gb_fresh(void);
void caidan_zjm(void);
uint8 sx_cg(uint8 sx_num);
void gb_xs(uint8 x);
void gb_move(void);
void xs_tzhuang(void);
void zt_xs(void);
uint16 sz_cg(uint16 num);
void jm_return(void);
void yuansu_xs_zjm(void);
void yuansu_jm_chang(void);
void dc_sj_cg(void);
void ui16_turn_ui8(uint16 num);
uint16 ui8_turn_ui16(uint8 num1,uint8 num2);
void sj_turn_xg(uint16 num,uint8 dz);
void Sp_xs_jm(void);
void turn_n_xs_jm(void);
void sudu_xs_jm(void);
int16 speed_chang(int16 speed_num);
void turn_xs_jm(void);
void pid_cc_cg(void);
void sj_turn(uint8 dz);
uint16 zhijiao_sj_chang(uint16 zj_num);
uint16 zhijiao_sj_chang(uint16 zj_num);
uint16 bz_sj_cg(uint16 bz_num);
uint8 pd_sj_cg(uint8 num_pd);

#endif