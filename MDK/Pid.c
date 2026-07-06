#include "headfile.h"


prom Speed2pid;
prom Speed1pid;
prom turn_pid;
prom turn_n_pid;



//-------------------------------------------------------------------------------------------------------------------
// 函数简介     pid初始化
// 参数说明
// 参数说明
// 返回参数
// 使用示例     pid_Init();
// 备注信息
//-------------------------------------------------------------------------------------------------------------------
void Pid_Init(prom *pid)      //这里的*表明此时必须为一个指针
{
     pid->kp=0;
     pid->ki=0;
     pid->kd=0;

     pid->error=0;
     pid->last_error=0;
     pid->last_last_error=0;

     pid->out_p=0;
     pid->out_i=0;
     pid->out_d=0;

     pid->output=0;
		 pid->last_output=0;

     pid->out_i_limit=0;
     pid->output_limit=0;
     pid->more_error=0;
	
		 pid->qkoutput=0;
}
//-------------------------------------------------------------------------------------------------------------------
// 函数简介     位置式pid
// 参数说明
// 参数说明
// 返回参数     最终的输出量uotput
// 使用示例
// 备注信息
//-------------------------------------------------------------------------------------------------------------------
float Pid_xianfu(float a,float low,float high)
{
    if(a>=high)
		{return high;}
    else if(a<=low)
		{return low;}
    else
		{			
			return a;
		}
}
//位置式pid调参，先不断增加p，在只有p的作用下让曲线产生振荡，然后再降低振荡，当曲线振荡减弱后，增加i的值，让曲线快速调整到想要的值附近，在此基础上，再增加d的值，先找到让曲线振荡明显加强的点，
//然后再不断的往下降，同时和p还有i想配合，从而达到比较理想的值
//先不断增加p的值，直到曲线振荡，然后再降低p的值（最好保持到设定值），如果发生振荡，那就增加d的值，最后再调节i的值
//-------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------
// 函数简介     位置式pid
// 参数说明
// 参数说明
// 返回参数     最终的输出量uotput
// 使用示例
// 备注信息     以位置来控制整体的输出
//-------------------------------------------------------------------------------------------------------------------

float Pid_weizhi_ctrl(prom *pid,float set_value,float real_value)                   //无论是位置式还是增量式，在使用的时候可以只需要对当前误差和当前误差和上次误差之差进行操作就可以
{
		float error=0;
		error=set_value-real_value;
    pid->more_error=error+pid->more_error;                                 //对误差进行累积

    pid->out_p= pid->kp * error;
    pid->out_i= pid->ki * pid->more_error;
    pid->out_d= pid->kd * (error - pid->last_error);             //通过两次的误差值来调整输出力度

    pid->out_i=Pid_xianfu(pid->out_i,-pid->out_i_limit,pid->out_i_limit);
	
		if(pid->more_error>5000||pid->more_error<-5000)
		{
			pid->more_error=0;
		}
  
    pid->output=pid->out_p+pid->out_i+pid->out_d;
	
		pid->output=Pid_xianfu(pid->output,-pid->output_limit,pid->output_limit);
	
	
		pid->last_error=error;
	
    return pid->output;
}
//-------------------------------------------------------------------------------------------------------------------
// 函数简介     增量式pid
// 参数说明
// 参数说明
// 返回参数     最终的输出量uotput
// 使用示例
// 备注信息     这里和位置式不同的是把之前的输出结果加到了现在的输出结果中
//-------------------------------------------------------------------------------------------------------------------

float Pid_more_ctrl(prom *pid,int16 set_vaule,int16 real_value)
{
		float error=0;
		int8 qk=30;               //前馈控制系数
		error=set_vaule-real_value;
    pid->out_p=pid->kp*(error-pid->last_error);;
    pid->out_i=pid->ki*error;
    pid->out_d=pid->kd*(error-2*pid->last_error+pid->last_last_error);

    pid->output= pid->out_p + pid->out_i + pid->out_d + pid->last_output;

    pid->output=Pid_xianfu(pid->output,-pid->output_limit,pid->output_limit);                //对输出进行限幅
	
		pid->last_output=pid->output;
    pid->last_last_error=pid->last_error;
	  pid->last_error=error;
	
    pid->qkoutput=qk*set_vaule;


    return pid->output;
}



//..........转向环pid中d用角速度来实现........//
float Turn_js_pid(prom *pid,float set_value,float real_value)
{
	float error,error1;
	
	error1=set_value-real_value;

	error=error1*fabs(error1)*0.01;
//	if(error1>85)
//	{
//		pid->out_p=(pid->kp+0.2)*error1;
//		pid->out_i=(pid->ki+0.2)*error;
//		pid->out_d=(pid->kd-0.05)*gyro_z;
//	}
//	else
//	{
		pid->out_p=pid->kp*error;
		pid->out_i=pid->ki*(error1-pid->last_error);
		pid->out_d=pid->kd*error1;
//	}
	pid->output=pid->out_p+pid->out_i+pid->out_d;
	pid->output=Pid_xianfu(pid->output,-pid->output_limit,pid->output_limit);
	
	pid->last_error=error1;
	
	return pid->output;
}



//...........模糊pid(用于转向环)........//
float Turn_mh_pid(prom *pid,float set_value,float real_value)
{
	float error=0;
	float derror=0;
	
	error=set_value-real_value;
	
	
	if(error>100){error=100;}
	if(error<-100){error=-100;}
	
	derror=error-(pid->last_error);
	
	pid->kp=pid->kp+pid->ki*fabs(error)*0.01;
	
  pid->out_p=pid->kp*error;
	pid->out_d=pid->kd*derror;
	
	pid->last_error=error;
	
	pid->output=pid->out_p+pid->out_d;
	pid->output=Pid_xianfu(pid->output,-pid->output_limit,pid->output_limit);
	
	return pid->output;
}


