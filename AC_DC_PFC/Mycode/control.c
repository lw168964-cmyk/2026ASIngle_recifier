#include "control.h"
#include "main.h"
#include "math.h"
#include "sample.h"
#include "arm_math.h"
#include "suanfa.h"
#include "initial.h"
#include "tim.h"
#include "stdio.h"

extern FixedangleGenerator dianjiaodu;
extern ST_ELEC_OBS shujv;
float youxiaozhi_V=0; //电压有效值
float youxiaozhi_I=0; //电流有效值
float U_ref = 60;
float Udc=0;//直流母线电压
float Idc=0;//母线电流
float theta=0;
float cta=0;
uint16_t c=0;
uint16_t cnt=0;
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)  //中断回调 10k
{

	if(htim==&htim6)
	{
		theta+=100*3.1415926*0.0001;
	  youxiaozhi_V = Calculate_ACVoltage_RMS_V(&shujv);//获取交流侧电压并计算有效值
	  youxiaozhi_I = Calculate_ACCurrent_RMS_I(&shujv);//获取交流侧电流并计算有效值
	  Cal_ACCurrent_V(&shujv);//获取直流侧电压
		Udc=shujv.fpPhaVoltFB;
	  Cal_ACCurrent_I(&shujv);//获取直流侧电流
		Idc=shujv.fpPha1CrtFB;
	  Volt_Current_Loop_Control(U_ref,0);//执行调控

		if(c==0)
		{
						c=1;
						HAL_HRTIM_WaveformCounterStart(&hhrtim1,HRTIM_TIMERID_MASTER);
						HAL_HRTIM_WaveformCounterStart(&hhrtim1,HRTIM_TIMERID_TIMER_A); //开启通道输出
						HAL_HRTIM_WaveformOutputStart(&hhrtim1,HRTIM_OUTPUT_TA1|HRTIM_OUTPUT_TA2);



						HAL_HRTIM_WaveformCounterStart(&hhrtim1,HRTIM_TIMERID_TIMER_B);
						HAL_HRTIM_WaveformOutputStart(&hhrtim1,HRTIM_OUTPUT_TB1|HRTIM_OUTPUT_TB2);
		}

	}

}

float a=0;

void SPWM_control(float U)
{

//	U=(U+1)/2.f;
	hhrtim1.Instance->sTimerxRegs[0].CMP1xR = U*FULLDUTY ;
	hhrtim1.Instance->sTimerxRegs[1].CMP1xR = 17000+U*FULLDUTY;

}

float sinF=0;


CHM_SIGNAL input_volt1={.frequence=50,.fpd=0,.fpd_1=0,.fpd_2=0,.fpU=0,.fpU_1=0,.fpU_2=0,.fpq=0,.fpq_1=0,.fpq_2=0,.theta=0};   //独立电压环参数结构体
CHM_SIGNAL input_current1={.frequence=50,.fpd=0,.fpd_1=0,.fpd_2=0,.fpU=0,.fpU_1=0,.fpU_2=0,.fpq=0,.fpq_1=0,.fpq_2=0,.theta=0};//独立电流环参数结构体

/* 100Hz陷波滤波器 — 滤除直流母线电压的2倍工频(100Hz)纹波 */
static NOTCH_FILTER_100HZ notch_vbus;
static uint8_t notch_initialized = 0;

void Volt_Current_Loop_Control(float des,float sita)//电压PI+电流环PR控制
{


	input_volt1.fpU=shujv.fpVolt;//交流电压瞬时值  Ug

	input_current1.fpU=shujv.fpCrt;//交流电流瞬时值 IL

	U_PID.fpDes = des;//直流侧控制电压目标值

	/* ——— 100Hz陷波滤波：消除直流母线电压中的2倍工频纹波 ——— */
	if (!notch_initialized)
	{
		/* 首次运行时，用当前母线电压初始化滤波器状态，避免阶跃瞬态 */
		NotchFilter_100Hz_Init(&notch_vbus);
		notch_vbus.x1 = shujv.fpPhaVoltFB;
		notch_vbus.x2 = shujv.fpPhaVoltFB;
		notch_vbus.y1 = shujv.fpPhaVoltFB;
		notch_vbus.y2 = shujv.fpPhaVoltFB;
		notch_initialized = 1;
	}
	U_PID.fpFB = NotchFilter_100Hz_Update(&notch_vbus, shujv.fpPhaVoltFB);
//	printf_DMA("%f\n",U_PID.fpFB);
	PI_Controller(&U_PID);
	//PLL锁相环
	SOGI(&input_volt1);//进行广义二阶积分
	PLL_Control(&input_volt1); //进行锁相

//	input_volt1.theta+=sita;

	I_PR_PID.fpDes=arm_sin_f32(input_volt1.theta)*U_PID.fpU;
	I_PR_PID.fpFB = input_current1.fpU;

	PR_Controller(&I_PR_PID);//进行PR控制
	I_PR_PID.fpU=input_volt1.fpU-I_PR_PID.fpU;//电压前馈
	SPWM_control(I_PR_PID.fpU/des);
}
