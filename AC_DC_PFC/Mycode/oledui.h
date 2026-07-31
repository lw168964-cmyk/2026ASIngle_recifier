#ifndef __OLEDUI_H
#define __OLEDUI_H
#include "stm32g4xx_hal.h"
#include "OLED.h"
#include "key.h"
#include "control.h"


// -------------------------- UI状态枚举 --------------------------
typedef enum {
    UI_START = 0,        // 开始界面（选择空载/带载/并网）
		UI_CELIANG,          //测量界面
} UI_State;

// -------------------------- 全局变量声明 --------------------------
extern UI_State g_current_ui;  // 当前UI界面状态
extern float youxiaozhi_V; //电压有效值
extern float youxiaozhi_I; //电流有效值
// -------------------------- 函数声明 --------------------------
/**
 * @brief 初始化OLED UI系统
 * @note 初始化UI状态，显示开始界面
 */
void OLEDUI_Init(void);

/**
 * @brief UI界面刷新函数
 * @note 根据当前UI状态，调用对应界面的显示逻辑
 */
void OLEDUI_Refresh(void);

/**
 * @brief UI按键处理函数
 * @note 读取按键状态，根据当前UI状态执行对应操作
 */
void OLEDUI_Key_Handle(void);

#endif /* __OLEDUI_H */
