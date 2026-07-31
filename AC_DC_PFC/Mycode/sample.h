#ifndef __SAMPLE_H	
#define __SAMPLE_H

#include "main.h"
typedef float fp32;
typedef double fp64;

#define RMS_SAMPLE_COUNT 200  // 20ms周期/0.1ms采样间隔 = 200个采样点


typedef struct
{

	fp32 fpVolt;//当前采集到的交流测电压瞬时值			 	 
	fp32 fpCrt;//当前采集到的交流测电流瞬时值
	
	fp32 fpPhaVoltFB; //当前采集到的直流侧电压
	fp32 fpPha1CrtFB;  //当前采集到直流测电流

	
} ST_ELEC_OBS;

typedef struct {
    float sampleBuffer[RMS_SAMPLE_COUNT];  // 存储一个周期的采样值
    uint16_t sampleIndex;                  // 当前采样位置
    float sumSquares;                      // 平方累加和
    uint8_t isBufferFull;                  // 缓冲区已满标志
} RMS_Calculator;

void RMS_Init(RMS_Calculator *calc);// 初始化RMS计算器
float RMS_Update(RMS_Calculator *calc, float newSample);// 更新采样值并计算有效值

float Calculate_ACVoltage_RMS_V(ST_ELEC_OBS *pstM);//计算交流电压有效值 
float Calculate_ACCurrent_RMS_I(ST_ELEC_OBS *pstM);//计算交流电流有效值


void Cal_ACVolt_V(ST_ELEC_OBS *pstM);//交流电压瞬时值，前2000次校准
void Cal_ACVolt_I(ST_ELEC_OBS *pstM);//交流电流瞬时值，前2000次校准

void Cal_ACCurrent_V(ST_ELEC_OBS *pstM);//交流电压采样
void Cal_ACCurrent_I(ST_ELEC_OBS *pstM);//交流电流采样

extern ST_ELEC_OBS stMotorCtrl;

#endif


