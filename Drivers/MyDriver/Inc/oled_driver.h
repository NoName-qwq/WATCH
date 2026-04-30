#ifndef __OLED_DRIVER_H
#define __OLED_DRIVER_H


#include "i2c.h"
#include "stdint.h"
#include "string.h"


//自定义参数==============================================
#define OLED_SSD1306_I2C_ADDR   0x78
#define TIMEOUT                 40      //  400kHz下  F103建议40  F407建议20


//使用SSD1306驱动则无需修改=================================
#define OLED_COLUMN             128
#define OLED_PAGE               8
#define OLED_ROWS               8*OLED_PAGE  
extern uint8_t OLED_GRAM[OLED_PAGE][OLED_COLUMN];


typedef enum {
  OLED_COLOR_NORMAL = 0, // 正常模式 黑底白字
  OLED_COLOR_REVERSED    // 反色模式 白底黑字
} OLED_ColorMode;



//函数声明================================================

void OLED_Init();

void OLED_NewFrame();
void OLED_Full();
void OLED_SetCursor(uint8_t X ,uint8_t Page);
void OLED_ShowFrame();

void OLED_SetColorMode(OLED_ColorMode mode);
void OLED_Brightness(int16_t Brightness);



#endif