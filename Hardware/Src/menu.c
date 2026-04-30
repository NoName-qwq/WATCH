#include "menu.h"
#include "key_driver.h"
#include "oled.h"
#include "oled_driver.h"
#include <stdint.h>

/*
 * 当前系统状态
 */
static MENU_State menu_state = MENU_STATE_NAV;

uint8_t Check_Cursor(CURSOR cursor){ 
    switch (cursor) {
        case BACK:
            return Key_CheckFlag(KEY0, KEY_DOUBLE);
        case ENTER:
            return Key_CheckFlag(KEY1, KEY_DOUBLE);
        case CURSOR_UP:
            return Key_CheckFlag(KEY1, KEY_SINGLE);
        case CURSOR_DOWN:
            return Key_CheckFlag(KEY0, KEY_SINGLE);
        case CURSOR_UPP:
            return Key_CheckFlag(KEY1, KEY_REPEAT);
        case CURSOR_DOWNN:
            return Key_CheckFlag(KEY0, KEY_REPEAT);
        default:
            return 0;
    }
}

int Last_OLED_Contrast = 128,OLED_Contrast = 128;

void MENU_RunMenu(MENU_OptionTypeDef *optionlist){ 
    uint8_t max_option= 0;
    int8_t cursor = 0;
    uint8_t window=0;
    uint8_t cursor_y = 0;
    
    for (max_option = 0; optionlist[max_option].String[0] != ' '; max_option++);//计算本页菜单长度

    while(1){ 

        if(menu_state == MENU_STATE_NAV){

            //接收按键操作
            if (Check_Cursor(CURSOR_UP)) {
                cursor ++;
                if (cursor >= max_option - 1) {
                    cursor = max_option - 1;
                }
            }else if (Check_Cursor(CURSOR_DOWN)) {
                cursor --;
                if (cursor <= 0) {
                    cursor = 0;
                }
            }else if (Check_Cursor(ENTER)) {
                switch (optionlist[cursor].Type) {
                    case MENU_ACTION:
                        /* 如果功能不为空则执行功能,否则返回 */
                        if (optionlist[cursor].func != NULL)
                            optionlist[cursor].func(); // 执行选中选项的功能函数
                        else
                            return;
                        break;
                    case MENU_TOGGLE:
                        *optionlist[cursor].toggle ^= 1;
                        /* 如果功能不为空则执行功能,否则返回 */
                        if (optionlist[cursor].func != NULL)
                            optionlist[cursor].func(); // 执行选中选项的功能函数
                        else
                            return;
                        break;
                    case MENU_VALUE:
                        menu_state = MENU_STATE_EDIT;
                        break;
                    default:
                        return;
                }
            }else if (Check_Cursor(BACK)) {
                    return;
            }
        }else if (menu_state == MENU_STATE_EDIT) {
            if (Check_Cursor(CURSOR_UP) || Check_Cursor(CURSOR_UPP)) {
                *optionlist[cursor].value += optionlist[cursor].step;
                if (*optionlist[cursor].value >= optionlist[cursor].max) {
                    *optionlist[cursor].value = optionlist[cursor].max;
                }
            }else if (Check_Cursor(CURSOR_DOWN) || Check_Cursor(CURSOR_DOWNN)) {
                *optionlist[cursor].value -= optionlist[cursor].step;
                if (*optionlist[cursor].value <= optionlist[cursor].min) {
                    *optionlist[cursor].value = optionlist[cursor].min;
                }
            }else if (Check_Cursor(ENTER)) {
                Last_OLED_Contrast = OLED_Contrast;
                /* 如果功能不为空则执行功能,否则返回 */
                if (optionlist[cursor].func != NULL)
                    optionlist[cursor].func(); // 执行选中选项的功能函数
                else
                    return;
                menu_state = MENU_STATE_NAV;
            }else if (Check_Cursor(BACK)) {
                OLED_Contrast = Last_OLED_Contrast;
                menu_state = MENU_STATE_NAV;                
            }
        }




        //判断window与cursor位置关系
        if ((cursor - window) > CURSOR_CEILING ) {
            window = cursor - CURSOR_CEILING;
        }else if ((cursor - window) < 0) {
            window = cursor;
        }
        cursor_y = cursor - window; // 计算光标在屏幕中的绝对位置

        //根据window刷新屏幕
        OLED_NewFrame();
        uint8_t FontSize;
        
        for (uint8_t i = 0; i <= CURSOR_CEILING && optionlist[window + i].String[0] != ' '; i++) {        
            switch (optionlist[window + i].FontSize) {
                case MENU_FONT_SIZE_LITTLE: FontSize = 6; break;
                case MENU_FONT_SIZE_MEDIUM: FontSize = 8; break;
            }
            switch (optionlist[window + i].Type) {
                case MENU_ACTION:
                    OLED_PrintString((FontSize < 8) ? MENU_PADDING : 0, i * MENU_LINE_H + ((FontSize < 8) ? MENU_PADDING : 0), optionlist[window + i].String, FontSize);
                    break;
                case MENU_TOGGLE:
                    OLED_PrintString((FontSize < 8) ? MENU_PADDING : 0, i * MENU_LINE_H + ((FontSize < 8) ? MENU_PADDING : 0), optionlist[window + i].String, FontSize);
                    OLED_PrintString(96 + ((FontSize < 8) ? MENU_PADDING : 0), i * MENU_LINE_H + ((FontSize < 8) ? MENU_PADDING : 0), *(optionlist[window + i].toggle) ? "ON":"OFF", FontSize);
                    break;
                case MENU_VALUE:
                    OLED_PrintString((FontSize < 8) ? MENU_PADDING : 0, i * MENU_LINE_H + ((FontSize < 8) ? MENU_PADDING : 0), optionlist[window + i].String, FontSize);
                    OLED_ShowNum(96 + ((FontSize < 8) ? MENU_PADDING : 0), i * MENU_LINE_H + ((FontSize < 8) ? MENU_PADDING : 0), *optionlist[window + i].value, 4, FontSize);
                    break;
            }
        }

        uint8_t len = 0;
        for (uint8_t i = 0; optionlist[cursor].String[i] != '\0'; i++) {
            if ((optionlist[cursor].String[i] & 0x80) == 0) {
                len += optionlist[cursor].FontSize;
            }else if ((optionlist[cursor].String[i] & 0xF0) == 0xE0) {
                len += 16;
                i += 2;
            }
        }

        OLED_DrawRectangle(0, cursor_y * MENU_LINE_H, len + MENU_PADDING * 2, MENU_LINE_H, 0);
        OLED_ShowFrame();

    }
}


void MENU_RunMainMenu(){
    static MENU_OptionTypeDef optionlist[]={
        {"<<<",MENU_ACTION,MENU_FONT_SIZE_MEDIUM},                           // 上级菜单
        {"Tools",MENU_ACTION,MENU_FONT_SIZE_MEDIUM,MENU_RunToolsMenu},      // 工具
        {"Games",MENU_ACTION,MENU_FONT_SIZE_MEDIUM },      // 游戏
        {"Setting",MENU_ACTION,MENU_FONT_SIZE_MEDIUM,MENU_RunSettingMenu},                 // 设置
        {"Information",MENU_ACTION,MENU_FONT_SIZE_MEDIUM }, // 信息
        {" "}
    };
    MENU_RunMenu(optionlist);
}

uint8_t LED_Mode = 0;
void MENU_RunToolsMenu(){
    static MENU_OptionTypeDef optionlist[]={
        {"<<<",MENU_ACTION,MENU_FONT_SIZE_MEDIUM},                           
        {"LED",MENU_TOGGLE,MENU_FONT_SIZE_MEDIUM,MENU_RunLEDONMenu,NULL,0,0,0,&LED_Mode},      
        {" "}
    };
    MENU_RunMenu(optionlist);
}

uint8_t Display_Mode = 0;
void MENU_RunSettingMenu(){
    static MENU_OptionTypeDef optionlist[]={
        {"<<<",MENU_ACTION,MENU_FONT_SIZE_MEDIUM},
        {"Display Mode",MENU_TOGGLE,MENU_FONT_SIZE_LITTLE,MENU_RunDisplayModeMenu,NULL,0,0,0,&Display_Mode},
        {"OLED Contrast",MENU_VALUE,MENU_FONT_SIZE_LITTLE,MENU_RunOLEDContrastMenu,&OLED_Contrast,0,255,64,NULL},                        
        {" "}
    };
    MENU_RunMenu(optionlist);
}

void MENU_RunLEDONMenu(){
    if (LED_Mode == 0) {
        HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, RESET);
    }else if (LED_Mode == 1) {
        HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, SET);
    }
}
void MENU_RunDisplayModeMenu(){
    if (Display_Mode == 0) {
        OLED_SetColorMode(OLED_COLOR_NORMAL);
    }else if (Display_Mode == 1) {
        OLED_SetColorMode(OLED_COLOR_REVERSED);
    }
}

void MENU_RunOLEDContrastMenu(){
    OLED_Brightness(OLED_Contrast);
}

