#ifndef __COTRL_H__
#define __COTRL_H__


#include "headfile.h"

#define DIR_1 P64  //Direction left
#define DIR_2 P60  //Direction right
#define PWM_1 PWMA_CH4P_P66  //pulse width modulation left  (monotonic increase)
#define PWM_2 PWMA_CH2P_P62  //pulse width modulation right (monotonic increase)
#define EncorL    CTIM0_P34  //Encoder Left 
#define EncorR    CTIM3_P04  //Encoder Right
#define DIR_L     P35   //Direction left
#define DIR_R     P53  //Direction right

extern int16 Encor[2];  // Encoder count array (0: left, 1: right)
extern int16 Targetspeed[2];  // Target speed array (0: left, 1: right)
extern int16 EndSpeed[2];    // Actual speed (0: left, 1: right)
extern float pid_canshu[4]; // PID parameters array (P, I, D, Maximum Integral )
extern float pid_turn_canshu[5]; //Sharp turn PID params (P,I,D,D2,Maximum Integral )
extern float turn_n_pid_canshu[5];  // Normal turn PID params (P,I,D,D2,Maximum Integral )
extern float Angle_Target;  
extern uint8 speed_ctrl_flag;
extern int16 shur[2];
extern int16 last_shur[2];
extern int16 turn_error;
extern int16 count12;
extern uint16 count_isr;
extern float chabih;
extern int16 a,b;
extern int16 speed_cotrl[7];
extern uint8 flag_dZ;


void Cotrl_pwm(int16 duty1,int16 duty2);
void Encor_Get(void);
void Motor_turn_Ctrl(void);
float Turn_n_cotrl(int16 num);
float Turn_cotrl(int16 num1,int16 num2,int16 num3,int16 num4);
void Uart_Sendnum(int a,int b,int c,int d,int e,int f);
void yuansu_deal(void);
void speed_ctrl(void);
void ISR_cotrl(void);
int16 Encor_lvbo(int16 num,uint8 cs);
int16 smooth_speed_realtime(int16 current_speed, uint8 cs);

#endif