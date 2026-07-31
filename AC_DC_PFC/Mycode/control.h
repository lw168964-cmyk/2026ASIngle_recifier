#ifndef __CONTROL_H
#define __CONTROL_H

#include "initial.h"
#include "hrtim.h"
typedef float fp32;
typedef double fp64;

#define  PointMax 	200 


#define PI	3.14159265358979f 
#define SQRT2	1.41421356237309F
#define CTRL_FREQUENCY 10000//10K   //控制频率
#define dianrong 0.000013     //滤波器电容
#define diangan 0.002        //滤波器电感

#define CTRL_DT (fp32)(1.0f / CTRL_FREQUENCY)//控制周期
#define FULLDUTY 16800    //计数最大值

#define V_BUS_DC 60  //直流母线电压




void SPWM_control(float U);
void Volt_Current_Loop_Control(float des,float sita);
extern float U_ref;
extern float Udc;
extern float Idc;
extern float youxiaozhi_V;
extern float youxiaozhi_I;
extern float cta;


#endif


