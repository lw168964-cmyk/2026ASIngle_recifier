#include "sample.h"
#include "main.h"
#include "math.h"
#include "string.h"

ST_ELEC_OBS stMotorCtrl={0};

uint32_t flag=0;
extern uint16_t ADC1_Value[];

// 初始化RMS计算器
void RMS_Init(RMS_Calculator *calc) 
{
    memset(calc, 0, sizeof(RMS_Calculator));
}

// 更新采样值并计算有效值 (每0.05ms调用一次)
float RMS_Update(RMS_Calculator *calc, float newSample) 
{
    // 如果是首次填满缓冲区前的处理
    if (!calc->isBufferFull) 
	{
        calc->sumSquares += newSample * newSample;
        calc->sampleBuffer[calc->sampleIndex] = newSample;
        
        if (++calc->sampleIndex >= RMS_SAMPLE_COUNT) {
            calc->isBufferFull = 1;
            calc->sampleIndex = 0;
            return sqrtf(calc->sumSquares / RMS_SAMPLE_COUNT);
        }
        return 0.0f;  // 缓冲区未满时返回0
    }
    
    // 缓冲区已满时的滚动更新
    float oldestSample = calc->sampleBuffer[calc->sampleIndex];
    calc->sumSquares -= oldestSample * oldestSample;  // 移除最旧样本的平方
    
    calc->sumSquares += newSample * newSample;        // 添加新样本的平方
    calc->sampleBuffer[calc->sampleIndex] = newSample; // 更新缓冲区
    
    // 更新索引（环形缓冲区）
    if (++calc->sampleIndex >= RMS_SAMPLE_COUNT) {
        calc->sampleIndex = 0;
    }
    
    // 计算当前有效值
    return sqrtf(calc->sumSquares / RMS_SAMPLE_COUNT);
}

//计算交流电压有效值 U
float Calculate_ACVoltage_RMS_V(ST_ELEC_OBS *pstM) 
{
    static RMS_Calculator rmsCalc_V;
    static uint8_t isInitialized = 0;
    
    // 首次调用时初始化
    if (!isInitialized) 
	{
        RMS_Init(&rmsCalc_V);
        isInitialized = 1;
    }
    
    // 获取当前瞬时值
    Cal_ACVolt_V(pstM);
    
    // 更新RMS计算并返回有效值
    return RMS_Update(&rmsCalc_V,pstM->fpVolt);
}

//计算交流电流有效值 I
float Calculate_ACCurrent_RMS_I(ST_ELEC_OBS *pstM) 
{
    static RMS_Calculator rmsCalc_I;
    static uint8_t isInitialized = 0;
    
    // 首次调用时初始化
    if (!isInitialized) 
	{
        RMS_Init(&rmsCalc_I);
        isInitialized = 1;
    }
    
    // 获取当前瞬时值
    Cal_ACVolt_I(pstM);
    
    // 更新RMS计算并返回有效值
    return RMS_Update(&rmsCalc_I,pstM->fpCrt);
}

//获取当前交流测电压瞬时值
float x = 0.246; 	
float offset_volt_V=0; //零点校准
void Cal_ACVolt_V(ST_ELEC_OBS *pstM)
{
	static int count=0;

	if(count <=20000)//当检测有电压输入时取样20k次
	{
		offset_volt_V+=ADC1_Value[0]/20000;//采集的是平均值，零点校准
		pstM->fpVolt=(float)(((ADC1_Value[0])*3.3/4096.f/16.f-1.6327f)*40.355f);
		count++;
	}
	else
	{
		pstM->fpVolt=(float)(((ADC1_Value[0])*3.3/4096.f/16.f-1.6327f)*40.355f);
	}
}

//获取当前交流测电流瞬时值
float offset_volt_I=0; //零点校准
void Cal_ACVolt_I(ST_ELEC_OBS *pstM)
{
	static int count=0;

	if(count <=20000)//当检测有电压输入时取样20k次
	{
		offset_volt_I+=ADC1_Value[1]/20000;//采集的是平均值 ，零点校准
		pstM->fpCrt=(float)((ADC1_Value[1])*3.3/4096.f/16.f-1.65f)/0.1f;
		count++;
	}
	else
	{
		pstM->fpCrt=(float)((ADC1_Value[1])*3.3/4096.f/16.f-1.65f)/0.1f;
	}
}

//直流侧电压采样
void Cal_ACCurrent_V(ST_ELEC_OBS *pstM)
{
	pstM->fpPhaVoltFB=(float)(((ADC1_Value[2])/4096.f*3.3/16.f-1.64684f)*45.483);
}
//直流侧电流采样
void Cal_ACCurrent_I(ST_ELEC_OBS *pstM)
{
	pstM->fpPha1CrtFB=(float)(((ADC1_Value[3])/4096.f*3.3/16.f-1.628f)/x);
}
