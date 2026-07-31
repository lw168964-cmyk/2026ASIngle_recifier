/* Includes_BEGIN */
#include "spll_sogi.h"
/* Includes_END */

/* Externs_BEGIN */
/* extern double func(double a); */

SPLL_1PH_SOGI spll1;


/** ===========================================================================================================================
 * @brief 重置模块的内部存储数据
 * @note 系统刚上电，或者保护断开后重新并网时调用，把所有的历史数组清零，防止陈年老数据导致刚开机时波形乱飞
*/
static inline void SPLL_1PH_SOGI_reset(SPLL_1PH_SOGI *spll_obj)
{
    spll_obj->u[0]=(float32_t)(0.0);
    spll_obj->u[1]=(float32_t)(0.0);
    spll_obj->u[2]=(float32_t)(0.0);
    
		// alpha轴信号
		spll_obj->osg_u[0]=(float32_t)(0.0);
    spll_obj->osg_u[1]=(float32_t)(0.0);
    spll_obj->osg_u[2]=(float32_t)(0.0);
    
		// beta轴信号（滞后与alpha 90度）
    spll_obj->osg_qu[0]=(float32_t)(0.0);
    spll_obj->osg_qu[1]=(float32_t)(0.0);
    spll_obj->osg_qu[2]=(float32_t)(0.0);
    
    spll_obj->u_Q[0]=(float32_t)(0.0);
    spll_obj->u_Q[1]=(float32_t)(0.0);
    
    spll_obj->u_D[0]=(float32_t)(0.0);
    spll_obj->u_D[1]=(float32_t)(0.0);
    
    spll_obj->ylf[0]=(float32_t)(0.0);
    spll_obj->ylf[1]=(float32_t)(0.0);
    
    spll_obj->fo=(float32_t)(0.0);
    
    spll_obj->theta=(float32_t)(0.0);
    
    spll_obj->sine=(float32_t)(0.0);
    spll_obj->cosine=(float32_t)(0.0);
}

/** ===========================================================================================================================
 * @brief 计算 SPLL_1PH_SOGI 系数
 * @note 离散化数学引擎，根据的 AC_FREQ (50Hz) 和 ISR_FREQ (20000Hz)，算出了一套针对你硬件的专属滤波器系数 osg_a1, osg_b0 等
*/
static inline void SPLL_1PH_SOGI_coeff_calc(SPLL_1PH_SOGI *spll_obj)
{
    float32_t osgx,osgy,temp, wn;
	
    wn= spll_obj->fn *(float32_t) 2.0f * (float32_t) 3.14159265f; // 计算基础角速度
    spll_obj->osg_coeff.osg_k=(float32_t)(0.5);

		// 计算 Tustin(双线性) 变换的中间变量	
    osgx = (float32_t)(2.0f*0.5f*wn*spll_obj->delta_t);
    spll_obj->osg_coeff.osg_x=(float32_t)(osgx);
	
    osgy = (float32_t)(wn*spll_obj->delta_t*wn*spll_obj->delta_t);
    spll_obj->osg_coeff.osg_y=(float32_t)(osgy);
	
    temp = (float32_t)1.0/(osgx+osgy+4.0f);
	
		// 算出所有数字滤波器的乘数系数 (b0, a1, a2 等)
		spll_obj->osg_coeff.osg_b0=((float32_t)osgx*temp);
    spll_obj->osg_coeff.osg_b2=((float32_t)(-1.0f)*spll_obj->osg_coeff.osg_b0);
	
    spll_obj->osg_coeff.osg_a1=((float32_t)(2.0*(4.0f-osgy))*temp);
    spll_obj->osg_coeff.osg_a2=((float32_t)(osgx-osgy-4)*temp);
	
    spll_obj->osg_coeff.osg_qb0=((float32_t)(0.5f*osgy)*temp);
    spll_obj->osg_coeff.osg_qb1=(spll_obj->osg_coeff.osg_qb0*(float32_t)(2.0));
    spll_obj->osg_coeff.osg_qb2=spll_obj->osg_coeff.osg_qb0;
}

/** ===========================================================================================================================
 * @brief 配置 SPLL_1PH_SOGI 模块
 * @param *spll_obj  SPLL_1PH_SOGI 结构体
 * @param acFreq 模块式锁相环的标称交流频率
 * @param isrFrequency  SPLL 模块运行的频率
 * @param lpf_b0 SPLL 带通滤波器的 B0 值
 * @param lpf_b1 SPLL 带通滤波器的 B1 值
 * @note 把 SPLL_1PH_SOGI_reset和 SPLL_1PH_SOGI_coeff_calc 包起来，在开机的时候跑一次
*/

static inline void SPLL_1PH_SOGI_config(SPLL_1PH_SOGI *spll_obj,
                         float32_t acFreq,
                         float32_t isrFrequency,
                         float32_t lpf_b0,
                         float32_t lpf_b1)
{
    spll_obj->fn=acFreq;
    spll_obj->delta_t=((1.0f)/isrFrequency);

    SPLL_1PH_SOGI_coeff_calc(spll_obj);

    spll_obj->lpf_coeff.b0=lpf_b0;
    spll_obj->lpf_coeff.b1=lpf_b1;
}

/** ===========================================================================================================================
 * @brief 运行 SPLL_1PH_SOGI 模块
 * @param *spll_obj  SPLL_1PH_SOGI 结构体指针
 * @param acValue 以单位值（pu）表示的交流电网电压
 * @note 系统刚上电，或者保护断开后重新并网时调用，把所有的历史数组清零，防止陈年老数据导致刚开机时波形乱飞
*/

//static inline void SPLL_1PH_SOGI_run(SPLL_1PH_SOGI *spll_obj,
//                                     float32_t acValue)
void SPLL_1PH_SOGI_run(SPLL_1PH_SOGI *spll_obj,
                                     float32_t acValue)
{
	// 此时此刻的电网电压
	spll_obj->u[0]=acValue;

	// 正交信号发生器
	// 计算 alpha 轴 (同相信号，滤除了毛刺的纯净原波形)
	// //(系数 * 当前与过去的电压差) + (系数 * 上一次的干净电压) + (系数 * 上上一次的干净电压) 【超级带通滤波器】
	spll_obj->osg_u[0]=(spll_obj->osg_coeff.osg_b0*  
										 (spll_obj->u[0]-spll_obj->u[2])) +
										 (spll_obj->osg_coeff.osg_a1*spll_obj->osg_u[1]) +
										 (spll_obj->osg_coeff.osg_a2*spll_obj->osg_u[2]);

	// 翻新数据
	spll_obj->osg_u[2]=spll_obj->osg_u[1];
	spll_obj->osg_u[1]=spll_obj->osg_u[0];

	// 【低通滤波器 + 90度移相器】
	// 计算 beta 轴
	spll_obj->osg_qu[0]=(spll_obj->osg_coeff.osg_qb0*spll_obj->u[0]) +
											(spll_obj->osg_coeff.osg_qb1*spll_obj->u[1]) +
											(spll_obj->osg_coeff.osg_qb2*spll_obj->u[2]) +
											(spll_obj->osg_coeff.osg_a1*spll_obj->osg_qu[1]) +
											(spll_obj->osg_coeff.osg_a2*spll_obj->osg_qu[2]);

	spll_obj->osg_qu[2]=spll_obj->osg_qu[1];
	spll_obj->osg_qu[1]=spll_obj->osg_qu[0];

	// 翻新数据
	spll_obj->u[2]=spll_obj->u[1];
	spll_obj->u[1]=spll_obj->u[0];

	// 将坐标系从α-β轴转换为d-q轴【帕克变换】
	spll_obj->u_Q[0]=(spll_obj->cosine*spll_obj->osg_u[0]) +
									 (spll_obj->sine*spll_obj->osg_qu[0]); // 相位误差
	spll_obj->u_D[0]=(spll_obj->cosine*spll_obj->osg_qu[0]) -
									 (spll_obj->sine*spll_obj->osg_u[0]);

	// 环路滤波器--位置式 PI 的增量写法
	spll_obj->ylf[0]=spll_obj->ylf[1] +
									 (spll_obj->lpf_coeff.b0*spll_obj->u_Q[0]) +
									 (spll_obj->lpf_coeff.b1*spll_obj->u_Q[1]);
	spll_obj->ylf[1]=spll_obj->ylf[0];

	spll_obj->u_Q[1]=spll_obj->u_Q[0];

	// 压控振荡器VCO(积分出终极角度)
	spll_obj->fo=spll_obj->fn+spll_obj->ylf[0]; // 当前真实频率 = 50Hz + PI微调量

	// 角度 = 上一次的角度 + 速度 × 时间 (时间就是 dt)
	spll_obj->theta=spll_obj->theta + (spll_obj->fo*spll_obj->delta_t)*
										 (float32_t)(2.0*3.1415926f);

	// 强行取余，生成 0 ~ 2pi 的锯齿波
	if(spll_obj->theta>(float32_t)(2.0*3.1415926f))
	{
			spll_obj->theta=spll_obj->theta - (float32_t)(2.0*3.1415926f);
			//spll_obj->theta=0;
	}


	spll_obj->sine=(float32_t)arm_sin_f32(spll_obj->theta);
	spll_obj->cosine=(float32_t)arm_cos_f32(spll_obj->theta);
}

/* Externs_END */

/** =========================================================================================================================== **/
void spll_Start_wrapper(void)
{
SPLL_1PH_SOGI_reset(&spll1);
SPLL_1PH_SOGI_config(&spll1,
                     AC_FREQ,
                     PFC_CONTROL_FREQ,
                     B0_LPF,
                     B1_LPF);
}

/** =========================================================================================================================== **/
void spll_Outputs_wrapper(const float *u0,
                          float *y0,
                          float *y1,
                          float *sinf)
{
SPLL_1PH_SOGI_run(&spll1,(float32_t)*u0);
    *sinf = spll1.sine;
    *y0 = spll1.u_D[0];
    *y1 = spll1.u_Q[0];
}

void spll_Terminate_wrapper(void)
{
/* Terminate_BEGIN */
/*
 * 此处显示自定义终止代码。
 */
/* Terminate_END */
}

/* ====================================================================
 * 自定义调试函数：提取 PLL 内部核心状态用于串口/DAC监控
 * ==================================================================== */
void SPLL_Get_Debug_Data(float32_t *raw_uac, float *sogi_alpha, float *pll_sine, float *pll_theta, float *pll_freq)
{
    // 1. 喂给 PLL 的原始 ADC 采样值 (带噪声的真实物理量)
    if (raw_uac != NULL) {
        *raw_uac = spll1.u[0]; 
    }
    
    // 2. SOGI 滤除毛刺后的同相交流波 (非常干净的真实电网电压)
    if (sogi_alpha != NULL) {
        *sogi_alpha = spll1.osg_u[0];
    }
    
    // 3. PLL 生成的完美正弦模板 (幅值为 1.0 的字帖)
    if (pll_sine != NULL) {
        *pll_sine = spll1.sine;
    }
    
    // 4. PLL 当前锁定的相位角 (0 ~ 2*PI 锯齿波)
    if (pll_theta != NULL) {
        *pll_theta = spll1.theta;
    }
    
    // 5. PLL 实时追踪到的电网频率 (比如 49.98Hz)
    if (pll_freq != NULL) {
        *pll_freq = spll1.fo;
    }
}


