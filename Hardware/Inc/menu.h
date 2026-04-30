#ifndef __MENU_H
#define __MENU_H 

#include "stdint.h"



/* 配置菜单 */
#define MENU_X 0       // 菜单位置X
#define MENU_Y 0       // 菜单位置Y
#define MENU_WIDTH 128 // 菜单宽度
#define MENU_HEIGHT 64 // 菜单高度

#define MENU_LINE_H 16 // 行高
#define MENU_PADDING 2 // 内边距

#define MENU_FONT_W 8  // 字体宽度
#define MENU_FONT_H 16 // 字体高度

#define CURSOR_CEILING ((MENU_HEIGHT / MENU_LINE_H) - 1) // 光标限位



typedef enum{
    MENU_ACTION,
    MENU_TOGGLE,
    MENU_VALUE
}MENU_Type;

typedef enum{
    MENU_FONT_SIZE_LITTLE = 6,
    MENU_FONT_SIZE_MEDIUM = 8,
}MENU_FONT_SIZE;

typedef struct{
    char *String;       // 选项字符串

    MENU_Type Type;     // 选项类型

    MENU_FONT_SIZE FontSize;

    void (*func)(void); // ACTION用函数指针

    int *value;         // VALUE用（指向变量）
    int min;            // 最小值
    int max;            // 最大值
    int step;           // 步进

    uint8_t *toggle;    // TOGGLE用（0/1开关）
} MENU_OptionTypeDef;


typedef enum{
    BACK = 0,
    ENTER,
    CURSOR_UP,
    CURSOR_DOWN,
    CURSOR_UPP,
    CURSOR_DOWNN,
}CURSOR;

typedef enum {
    MENU_STATE_NAV,   // 浏览模式（移动光标）
    MENU_STATE_EDIT   // 编辑模式（修改数值）
} MENU_State;





uint8_t Check_Cursor(CURSOR cursor);

void MENU_RunMenu(MENU_OptionTypeDef *optionlist);
void MENU_RunMainMenu();

void MENU_RunToolsMenu();
void MENU_RunSettingMenu();


void MENU_RunLEDONMenu();
void MENU_RunDisplayModeMenu();
void MENU_RunOLEDContrastMenu();

#endif