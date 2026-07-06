#ifndef __PID_H__
#define __PID_H__

#include "headfile.h"

typedef struct
{
    float kp;                //比例系数     //作用是为了消除误差，达到理想值
    float ki;                //积分系数     //在kp达不到目标值的时候，让其最终的输出达到目标值
    float kd;                //微分系数     //防止因为kp调节过大导致系统振荡，作用是衰减kp的作用效果

    float error;             //当前误差
    float last_error;        //上次误差
    float last_last_error;   //上上次误差

    float out_p;             //输出p
    float out_i;             //输出i
    float out_d;             //输出d
    float output;            //输出最终结果

    float output_limit;      //输出限幅
    float out_i_limit;       //积分限幅     //积分控制比较难，容易超出控制范围
    float more_error;        //累积误差
    float last_output;
	
		float qkoutput;
}prom;

extern prom Speed1pid;
extern prom Speed2pid;
extern prom turn_pid;
extern prom turn_n_pid;

void Pid_Init(prom *pid);
float Pid_xianfu(float a,float low,float high);
float Pid_weizhi_ctrl(prom *pid,float set_value,float real_value);
float Pid_more_ctrl(prom *pid,int16 set_vaule,int16 real_value);
float Turn_js_pid(prom *pid,float set_value,float real_value);
float Turn_mh_pid(prom *pid,float set_value,float real_value);


#endif