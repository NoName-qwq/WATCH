#include "oled_driver.h"
#include "i2c.h"



uint8_t OLED_GRAM[OLED_PAGE][OLED_COLUMN];


//=============================================I2C底层驱动===============================================
static HAL_StatusTypeDef OLED_Transmit(uint8_t *pdata, uint16_t size){
    return HAL_I2C_Master_Transmit(&hi2c2, OLED_SSD1306_I2C_ADDR, pdata, size, TIMEOUT);
}

void OLED_SendCmd(uint8_t cmd){
  uint8_t SendBuffer[2]={0x00, cmd};
  OLED_Transmit(SendBuffer, 2);
}

void OLED_SendData(uint8_t data){
  uint8_t SendBUffer[2]={0x40,data};
  OLED_Transmit(SendBUffer, 2);
}
//============================================OLED底层驱动===============================================

void OLED_Init(){

    HAL_Delay(100);


    OLED_SendCmd(0xAE);	//设置显示开启/关闭，0xAE关闭，0xAF开启

    OLED_SendCmd(0xD5);	//设置显示时钟分频比/振荡器频率
    OLED_SendCmd(0x80);	//0x00~0xFF
    
    OLED_SendCmd(0xA8);	//设置多路复用率
    OLED_SendCmd(0x3F);	//0x0E~0x3F

    OLED_SendCmd(0xD3);	//设置显示偏移
    OLED_SendCmd(0x00);	//0x00~0x7F

    OLED_SendCmd(0x40);	//设置显示开始行，0x40~0x7F

    OLED_SendCmd(0xA1);	//设置左右方向，0xA1正常，0xA0左右反置

    OLED_SendCmd(0xC8);	//设置上下方向，0xC8正常，0xC0上下反置

    OLED_SendCmd(0xDA);	//设置COM引脚硬件配置
    OLED_SendCmd(0x12);

    OLED_SendCmd(0x81);//设置对比度
    OLED_SendCmd(0xCF);	//0x00~0xFF

    OLED_SendCmd(0xD9);	//设置预充电周期
    OLED_SendCmd(0xF1);

    OLED_SendCmd(0xDB);	//设置VCOMH取消选择级别
    OLED_SendCmd(0x30);

    OLED_SendCmd(0xA4);	//设置整个显示打开/关闭

    OLED_SendCmd(0xA6);	//设置正常/反色显示，0xA6正常，0xA7反色

    OLED_SendCmd(0x8D);	//设置充电泵
    OLED_SendCmd(0x14);

    HAL_Delay(10);

    OLED_SendCmd(0xAF);//开启OLED显示

    HAL_Delay(100);
}



/**
 * @brief 清空显存 绘制新的一帧
 */
void OLED_NewFrame()
{
  memset(OLED_GRAM, 0x00, sizeof(OLED_GRAM));
}

void OLED_Full(){
  memset(OLED_GRAM, 0xFF, sizeof(OLED_GRAM));
}


void OLED_SetCursor(uint8_t X ,uint8_t Page){
  OLED_SendCmd(0x00 | (X & 0x0F));
  OLED_SendCmd(0x10 | ((X & 0xF0)>>4));
  OLED_SendCmd(0xB0 | Page);
}


/**
 * @brief 将当前显存显示到屏幕上
 * @note 此函数是移植本驱动时的重要函数 将本驱动库移植到其他驱动芯片时应根据实际情况修改此函数
 */
void OLED_ShowFrame()
{
  static uint8_t sendBuffer[OLED_COLUMN + 1];
  sendBuffer[0] = 0x40;
  for (uint8_t i = 0; i < OLED_PAGE; i++)
  {
    // OLED_SendCmd(0xB0 + i); // 设置页地址
    // OLED_SendCmd(0x00);     // 设置列地址低4位
    // OLED_SendCmd(0x10);     // 设置列地址高4位
    OLED_SetCursor(0, i);
    memcpy(sendBuffer + 1, OLED_GRAM[i], OLED_COLUMN);
    OLED_Transmit(sendBuffer, OLED_COLUMN + 1);
  }
}



//直接修改OLED寄存器操作====================================================
/**
 * @brief 设置颜色模式 黑底白字或白底黑字
 * @param ColorMode 颜色模式COLOR_NORMAL/COLOR_REVERSED
 * @note 此函数直接设置屏幕的颜色模式
 */
void OLED_SetColorMode(OLED_ColorMode mode)
{
  if (mode == OLED_COLOR_NORMAL)
  {
    OLED_SendCmd(0xA6); // 正常显示
  }
  if (mode == OLED_COLOR_REVERSED)
  {
    OLED_SendCmd(0xA7); // 反色显示
  }
}


/**
  * 函    数：OLED设置亮度
  * 参    数：Brightness ，0-255，不同显示芯片效果可能不相同。
  * 返 回 值：无
  * 说    明：不要设置过大或者过小。
  */
void OLED_Brightness(int16_t Brightness){
	if(Brightness>255){
		Brightness=255;
	}
	if(Brightness<0){
		Brightness=0;
	}
  
	OLED_SendCmd(0x81);
	OLED_SendCmd(Brightness);
}

