#ifndef __OLED_H
#define __OLED_H

#include <stdint.h>
#include "oled_driver.h"
#include "font.h"



//显存操作函数====================================================
void OLED_ClearArea(uint8_t X, uint8_t Y, uint8_t Width, uint8_t Height);
void OLED_ClearPage(uint8_t page ,uint8_t num);

void OLED_Reverse(void);
void OLED_ReverseArea(uint8_t X, uint8_t Y, uint8_t Width, uint8_t Height);
void OLED_ReversePage(uint8_t page , uint8_t num);

// =========================================打印文字函数========================================
void OLED_PrintChar(uint8_t x,uint8_t y,char ch,uint8_t fontsize);
void OLED_PrintString(uint8_t x ,uint8_t y ,char* string ,uint8_t fontsize);
void OLED_DrawImage(uint8_t X, uint8_t Y, uint8_t Width, uint8_t Height, const uint8_t *Image);
void OLED_PrintChinese(uint8_t x,uint8_t y,char* chinese);
void OLED_PrintMixString(int16_t X, int16_t Y, char *String, uint8_t ChineseFontSize, uint8_t ASCIIFontSize); 

//========================================打印数字函数===================================
void OLED_ShowNum(uint8_t x , uint8_t y , uint32_t number , uint8_t len , uint8_t fontsize);
void OLED_ShowSignedNum(uint8_t x , uint8_t y , int32_t number , uint8_t len , uint8_t fontsize);
void OLED_ShowHexNum(uint8_t x , uint8_t y , uint32_t number , uint8_t len , uint8_t fontsize);
void OLED_ShowFloatNum(uint8_t x , uint8_t y , double number , uint8_t IntLen , uint8_t FraLen , uint8_t fontsize);

//=========================================绘图函数=====================================
void OLED_DrawPoint(uint8_t x, uint8_t y);
uint8_t OLED_GetPoint(uint8_t x, uint8_t y);
void OLED_DrawLine(uint8_t X0, uint8_t Y0, uint8_t X1, uint8_t Y1);
void OLED_DrawRectangle(uint8_t X, uint8_t Y, uint8_t Width, uint8_t Height, uint8_t IsFilled);


#endif