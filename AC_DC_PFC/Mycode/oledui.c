#include "oledui.h"
#include "tim.h"
#include "main.h"


// 按键位置
//
//                       |PB6|               |PB4|               
//                       确认              增加/上选
//
//                       |PB5|                 |PB3|
//                       返回              减小/下选
//
// -------------------------- 全局变量定义 --------------------------
UI_State g_current_ui = UI_START;                   // 默认初始界面为"开始界面"

uint8_t power_on = 0;  // 电源开关状态

// -------------------------- 私有函数声明--------------------------------
static void UI_Show_Start(void);                    // 显示"开始界面"

// -------------------------- UI初始化函数 -------------------------------
void OLEDUI_Init(void) {
    OLED_Init();          // 初始化OLED
    OLED_Clear();         // 清屏防止花屏
    g_current_ui = UI_START; // 初始化为开始界面
    OLEDUI_Refresh();     // 刷新显示初始界面
}

// -------------------------- UI刷新核心函数 -----------------------------
void OLEDUI_Refresh(void) {
    OLED_Clear();  // 每次刷新前清屏（避免界面残留）
    
    // 根据当前UI状态，调用对应界面的显示函数
    switch (g_current_ui) {
        case UI_START:
            UI_Show_Start();
            break;
				case UI_CELIANG:
						UI_Show_Start();
						break;
        default:
            g_current_ui = UI_START; // 异常状态下返回开始界面
            UI_Show_Start();
            break;
    }
    
    OLED_Update(); // 更新OLED显存到屏幕
}

// -------------------------- 按键处理核心函数 --------------------------
void OLEDUI_Key_Handle(void) {
    // 读取按键状态（使用已有Key驱动的单次触发函数，避免长按重复触发）
    uint8_t key_up = Key_Get_Single_Click(KEY2);    // PB4（KEY2）= 增加/上移
    uint8_t key_down = Key_Get_Single_Click(KEY1);  // PB3（KEY1）= 减少/下移
    uint8_t key_ok = Key_Get_Single_Click(KEY4);    // PB6（KEY4）= 确认
    uint8_t key_back = Key_Get_Single_Click(KEY3);  // PB5（KEY3）= 返回

    // 根据当前UI状态，处理按键逻辑
    switch (g_current_ui) {
        // -------------------------- 1. 开始界面按键逻辑 --------------------------
        case UI_START:
            if (key_up ) {  
                U_ref = U_ref + 1.0f;
                OLEDUI_Refresh(); // 刷新参数显示
            }
            if (key_down && U_ref > 30.00f) { 
                U_ref = U_ref - 1.0f;
                OLEDUI_Refresh(); // 刷新参数显示
            }
//            
            if (key_ok) {          // 确认：根据选中项执行对应操作（可在此添加后续逻辑）
								g_current_ui=UI_CELIANG;
								HAL_TIM_Base_Start_IT(&htim6);
								UI_Show_Start();
                power_on = 1;
            }
            if (key_back) {        // 返回：可在此添加返回逻辑
                power_on = 0;

            }
            break;
				case UI_CELIANG:
            if (key_up && U_ref< 90 ) {  
                U_ref = U_ref + 1.0f;
                OLEDUI_Refresh(); // 刷新参数显示
            }
            if (key_down && U_ref > 50.0f) { 
                U_ref = U_ref - 1.0f;
                OLEDUI_Refresh(); // 刷新参数显示
            }
            break;
        default:
            break;
    }
}

// -------------------------- 私有界面显示函数-------------------------------------------
/**

 */
static void UI_Show_Start(void) {
    OLED_ShowString(0, 0, "Uf:", OLED_8X16);
		OLED_ShowString(65, 0, "cta:", OLED_6X8);
    OLED_ShowString(0, 23, "Udc:", OLED_6X8);
    OLED_ShowString(65, 23, "Uac:", OLED_6X8);
    OLED_ShowString(0, 43, "Idc:", OLED_6X8);
    OLED_ShowString(65, 43, "Iac:", OLED_6X8);
    OLED_ShowFloatNum(16, 0, U_ref, 2, 2, OLED_8X16);
	  OLED_ShowFloatNum(80, 0, U_ref, 2, 2, OLED_8X16);
    OLED_ShowFloatNum(16, 16, Udc, 2, 2, OLED_8X16);
    OLED_ShowFloatNum(16, 35, Idc, 1, 2, OLED_8X16);
    OLED_ShowFloatNum(80, 16, youxiaozhi_V, 2, 2, OLED_8X16);
    OLED_ShowFloatNum(80, 35, youxiaozhi_I, 1, 2, OLED_8X16);
    if (power_on) {
        OLED_ShowString(35, 55, "POWER:ON ", OLED_6X8);
    } 
    else {
        OLED_ShowString(35, 55, "POWER:OFF", OLED_6X8);
    }

}
