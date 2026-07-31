/*
 * spll_sogi.h
 *
 *  Created on: 2023  7  26  
 *      Author: Lsuad
 */

#ifndef SPLL_SOGI_H_
#define SPLL_SOGI_H_

#include "math.h"
#include "stdio.h"

#include "arm_math.h"

typedef struct{
    float32_t osg_k;
    float32_t osg_x;
    float32_t osg_y;
    float32_t osg_b0;
    float32_t osg_b2;
    float32_t osg_a1;
    float32_t osg_a2;
    float32_t osg_qb0;
    float32_t osg_qb1;
    float32_t osg_qb2;
} SPLL_1PH_SOGI_OSG_COEFF;



typedef struct{
    float32_t b1;
    float32_t b0;
} SPLL_1PH_SOGI_LPF_COEFF;



/**
 * @brief 定义了正交信号发生器 SPLL_1PH_SOGI结构
 * @note  SPLL_1PH_SOGI 可用于从所检测的单相电网电压中生成正交信号，并利用该信息来确定电网电压的相位。
*/
typedef struct{
    float32_t   u[3];       // 交流电输入电压
    float32_t   osg_u[3];   // alpha轴信号（滤除毛刺，与输入电源同相）数据缓冲区
    float32_t   osg_qu[3];  // beta轴信号（滞后alpha90度）
    float32_t   u_Q[2];     // Q轴分量
    float32_t   u_D[2];     // D轴分量
    float32_t   ylf[2];     // 环路滤波器的输出（PI 控制器的输出）可以理解为为了追上电网，需要加减的“频率微调量”
    float32_t   fo;         // 当前追踪到的真实电网频率（等于额定频率 fn 加上微调量 ylf[0]）
    float32_t   fn;         // 额定频率
    float32_t   theta;      // 单片机算出的当前电网相位角(0-2*pi)
    float32_t   cosine;     // 锁相环角度的余弦值
    float32_t   sine;       // 锁相环角度的正弦值
    float32_t   delta_t;    // 模块被调用时的 ISR（中断服务程序）速率的倒数
    SPLL_1PH_SOGI_OSG_COEFF osg_coeff; // 正交信号发生器系数
    SPLL_1PH_SOGI_LPF_COEFF lpf_coeff; // 环路滤波器系数结构
} SPLL_1PH_SOGI;


//函数定义
void SPLL_1PH_SOGI_run(SPLL_1PH_SOGI *spll_obj,
                                     float32_t acValue);

void spll_Start_wrapper(void);
void spll_Outputs_wrapper(const float32_t *acValue,
                          float32_t *y0,
                          float32_t *y1,
                          float32_t *sinf);

void spll_Terminate_wrapper(void);
void SPLL_Get_Debug_Data(float32_t *raw_uac, float32_t *sogi_alpha, float32_t *pll_sine, float32_t *pll_theta, float32_t *pll_freq);

#endif /* SPLL_SOGI_H_ */