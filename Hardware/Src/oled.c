#include "oled.h"




//显存操作函数====================================================
void OLED_ClearArea(uint8_t X, uint8_t Y, uint8_t Width, uint8_t Height)
{
	uint8_t i, j;
	
	/*参数检查，保证指定区域不会超出屏幕范围*/
	if (X > 127) {return;}
	if (Y > 63) {return;}
	if (X + Width > 128) {Width = 128 - X;}
	if (Y + Height > 64) {Height = 64 - Y;}
	
	for (j = Y; j < Y + Height; j ++)		//遍历指定页
	{
		for (i = X; i < X + Width; i ++)	//遍历指定列
		{
			OLED_GRAM[j / 8][i] &= ~(0x01 << (j % 8));	//将显存数组指定数据清零
		}
	}
}


void OLED_ClearPage(uint8_t page ,uint8_t num){
  memset(OLED_GRAM + page, 0x00, 128 * num);
}

/**
  * 函    数：将OLED显存数组全部取反
  * 参    数：无
  * 返 回 值：无
  * 说    明：调用此函数后，要想真正地呈现在屏幕上，还需调用更新函数
  */
void OLED_Reverse(void)
{
	uint8_t i, j;
	for (j = 0; j < 8; j ++)				//遍历8页
	{
		for (i = 0; i < 128; i ++)			//遍历128列
		{
			OLED_GRAM[j][i] ^= 0xFF;	//将显存数组数据全部取反
		}
	}
}

/**
  * 函    数：将OLED显存数组部分取反
  * 参    数：X 指定区域左上角的横坐标，范围：0~127
  * 参    数：Y 指定区域左上角的纵坐标，范围：0~63
  * 参    数：Width 指定区域的宽度，范围：0~128
  * 参    数：Height 指定区域的高度，范围：0~64
  * 返 回 值：无
  * 说    明：调用此函数后，要想真正地呈现在屏幕上，还需调用更新函数
  */
void OLED_ReverseArea(uint8_t X, uint8_t Y, uint8_t Width, uint8_t Height)
{
	uint8_t i, j;
	
	/*参数检查，保证指定区域不会超出屏幕范围*/
	if (X > 127) {return;}
	if (Y > 63) {return;}
	if (X + Width > 128) {Width = 128 - X;}
	if (Y + Height > 64) {Height = 64 - Y;}
	
	for (j = Y; j < Y + Height; j ++)		//遍历指定页
	{
		for (i = X; i < X + Width; i ++)	//遍历指定列
		{
			OLED_GRAM[j / 8][i] ^= 0x01 << (j % 8);	//将显存数组指定数据取反
		}
	}
}


/*
 * 函    数：将OLED显存数组指定页取反
 * 参    数：page 指定页，范围：0~7
 * 参    数：num 需取反的页数，范围：1~8
 */
void OLED_ReversePage(uint8_t page , uint8_t num) {
  if (page < 0) {return;}
  if (page > 7) {return;}
  if (num <= 0) {return;}
  if (num > 8) {num = 8;}

  for(uint8_t j = 0; j < num; j++){
    for (uint8_t i = 0; i < 128; i++) {
      OLED_GRAM[page + j][i] ^= 0xFF;
    }
  }
}


// ==========================================打印文字函数========================================

void OLED_PrintChar(uint8_t x,uint8_t y,char ch,uint8_t fontsize){
  if (fontsize == 6) {
    OLED_DrawImage(x, y, 6, 8, OLED_F6x8[ch - ' ']);
  }else if (fontsize == 8) {
    OLED_DrawImage(x, y, 8, 16, OLED_F8x16[ch - ' ']);
  }
}

void OLED_PrintString(uint8_t x ,uint8_t y ,char* string ,uint8_t fontsize){
  for (uint8_t i = 0 ; string[i] != '\0' ; i++) {
    OLED_PrintChar(x+i*fontsize, y, string[i], fontsize);
  }
}


/**
  * 函    数：OLED显示图像
  * 参    数：X 指定图像左上角的横坐标，范围：0~127
  * 参    数：Y 指定图像左上角的纵坐标，范围：0~63
  * 参    数：Width 指定图像的宽度，范围：0~128
  * 参    数：Height 指定图像的高度，范围：0~64
  * 参    数：Image 指定要显示的图像
  * 返 回 值：无
  * 说    明：调用此函数后，要想真正地呈现在屏幕上，还需调用更新函数
  */
void OLED_DrawImage(uint8_t X, uint8_t Y, uint8_t Width, uint8_t Height, const uint8_t *Image)
{
	uint8_t i, j;
	
	/*参数检查，保证指定图像不会超出屏幕范围*/
	if (X > 127) {return;}
	if (Y > 63) {return;}
	
	/*将图像所在区域清空*/
	OLED_ClearArea(X, Y, Width, Height);
	
	/*遍历指定图像涉及的相关页*/
	/*(Height - 1) / 8 + 1的目的是Height / 8并向上取整*/
	for (j = 0; j < (Height - 1) / 8 + 1; j ++)
	{
		/*遍历指定图像涉及的相关列*/
		for (i = 0; i < Width; i ++)
		{
			/*超出边界，则跳过显示*/
			if (X + i > 127) {break;}
			if (Y / 8 + j > 7) {return;}
			
			/*显示图像在当前页的内容*/
			OLED_GRAM[Y / 8 + j][X + i] |= Image[j * Width + i] << (Y % 8);
			
			/*超出边界，则跳过显示*/
			/*使用continue的目的是，下一页超出边界时，上一页的后续内容还需要继续显示*/
			if (Y / 8 + j + 1 > 7) {continue;}
			
			/*显示图像在下一页的内容*/
			OLED_GRAM[Y / 8 + j + 1][X + i] |= Image[j * Width + i] >> (8 - Y % 8);
		}
	}
}


void OLED_PrintChinese(uint8_t x,uint8_t y,char* chinese){
  char singlechinese[4]={0};
  uint8_t pchinese = 0;
  uint8_t pindex = 0;
  for (uint8_t i = 0; chinese[i] != '\0'; i++) {
    singlechinese[pchinese] = chinese[i];
    pchinese ++;
    if (pchinese >= 3) {
      pchinese = 0;

      for (pindex = 0; strcmp(OLED_CF16x16[pindex].Index, "") != 0; pindex++) {
        if (strcmp(OLED_CF16x16[pindex].Index, singlechinese) == 0) {
          break;
        }
      }

      OLED_DrawImage(x+((i+1)/3-1)*16, y, 16, 16,OLED_CF16x16[pindex].Data);

    }

  }
}


void OLED_PrintMixString(int16_t X, int16_t Y, char *String, uint8_t ChineseFontSize, uint8_t ASCIIFontSize) 
{
  for (uint8_t i = 0; String[i] != '\0'; i++) {
    if ((String[i] & 0x80) == 0) {
      OLED_PrintChar(X, Y, String[i], ASCIIFontSize);
      X += ASCIIFontSize;
    }else if ((String[i] & 0xF0) == 0xE0) {
      char singlechinese[4] = {0};
      singlechinese[0] = String[i];
      singlechinese[1] = String[i+1];
      singlechinese[2] = String[i+2];
      OLED_PrintChinese(X, Y, singlechinese);
      i += 2;
      X += 16;
    }
  }
}

//========================================打印数字函数===================================

/**
  * 函    数：次方函数
  * 参    数：X 底数
  * 参    数：Y 指数
  * 返 回 值：等于X的Y次方
  */
static uint32_t OLED_Pow(uint32_t X, uint32_t Y)
{
	uint32_t Result = 1;	//结果默认为1
	while (Y --)			//累乘Y次
	{
		Result *= X;		//每次把X累乘到结果上
	}
	return Result;
}


void OLED_ShowNum(uint8_t x , uint8_t y , uint32_t number , uint8_t len , uint8_t fontsize){
  for (uint8_t i = 0;  i < len; i++) {
    OLED_PrintChar(x+i*fontsize, y,number / OLED_Pow(10, len - i - 1) % 10 + '0', fontsize);
  }
}

void OLED_ShowSignedNum(uint8_t x , uint8_t y , int32_t number , uint8_t len , uint8_t fontsize){
    uint32_t Number1;  
  if (number >= 0) {
    OLED_PrintChar(x, y, '+', fontsize);
    Number1 = number;
  }else {
    OLED_PrintChar(x, y, '-', fontsize);
    Number1 = -number;
  }
  OLED_ShowNum(x+fontsize, y, Number1, len, fontsize);

}

void OLED_ShowHexNum(uint8_t x , uint8_t y , uint32_t number , uint8_t len , uint8_t fontsize){
  uint8_t SingleNumber;
  for (uint8_t i = 0; i < len; i++) {
    SingleNumber = number / OLED_Pow(16, len - 1 - i) % 16;
    if (SingleNumber < 10) {
      OLED_PrintChar(x + i * fontsize, y, SingleNumber + '0', fontsize);
    }else {
    OLED_PrintChar(x + i * fontsize, y, SingleNumber - 10 + 'A', fontsize);
    }
  }

}

void OLED_ShowFloatNum(uint8_t x , uint8_t y , double number , uint8_t IntLen , uint8_t FraLen , uint8_t fontsize){
  uint32_t Temp;

  if (number >= 0) {
    OLED_PrintChar(x, y, '+', fontsize);
  }else {
    OLED_PrintChar(x, y, '-', fontsize);
    number = -number;
  }

  OLED_ShowNum(x + fontsize, y, number, IntLen, fontsize);
  OLED_PrintChar(x + (IntLen + 1) *fontsize, y, '.', fontsize);

  number -= (uint32_t)number;
  Temp = OLED_Pow(10, FraLen); 

  OLED_ShowNum(x + (IntLen + 2)*fontsize, y, ((uint32_t)(number * Temp))%Temp, FraLen, fontsize);


}


//=========================================绘图函数=====================================
void OLED_DrawPoint(uint8_t x, uint8_t y){
  if (x >= OLED_COLUMN || y >= OLED_ROWS) {return;}
  OLED_GRAM[y / 8][x] |= 0x01 << (y % 8);
}


uint8_t OLED_GetPoint(uint8_t x, uint8_t y){
  if (x >= OLED_COLUMN || y >= OLED_ROWS) {return 0;}
  if (OLED_GRAM[y / 8][x] & 0x01 << (y % 8)) {
    return 1;
  }
  return 0;
}

/**
  * 函    数：OLED画线
  * 参    数：X0 指定一个端点的横坐标，范围：0~127
  * 参    数：Y0 指定一个端点的纵坐标，范围：0~63
  * 参    数：X1 指定另一个端点的横坐标，范围：0~127
  * 参    数：Y1 指定另一个端点的纵坐标，范围：0~63
  * 返 回 值：无
  * 说    明：调用此函数后，要想真正地呈现在屏幕上，还需调用更新函数
  */
void OLED_DrawLine(uint8_t X0, uint8_t Y0, uint8_t X1, uint8_t Y1)
{
	int16_t x, y, dx, dy, d, incrE, incrNE, temp;
	int16_t x0 = X0, y0 = Y0, x1 = X1, y1 = Y1;
	uint8_t yflag = 0, xyflag = 0;
	
	if (y0 == y1)		//横线单独处理
	{
		/*0号点X坐标大于1号点X坐标，则交换两点X坐标*/
		if (x0 > x1) {temp = x0; x0 = x1; x1 = temp;}
		
		/*遍历X坐标*/
		for (x = x0; x <= x1; x ++)
		{
			OLED_DrawPoint(x, y0);	//依次画点
		}
	}
	else if (x0 == x1)	//竖线单独处理
	{
		/*0号点Y坐标大于1号点Y坐标，则交换两点Y坐标*/
		if (y0 > y1) {temp = y0; y0 = y1; y1 = temp;}
		
		/*遍历Y坐标*/
		for (y = y0; y <= y1; y ++)
		{
			OLED_DrawPoint(x0, y);	//依次画点
		}
	}
	else				//斜线
	{
		/*使用Bresenham算法画直线，可以避免耗时的浮点运算，效率更高*/
		/*参考文档：https://www.cs.montana.edu/courses/spring2009/425/dslectures/Bresenham.pdf*/
		/*参考教程：https://www.bilibili.com/video/BV1364y1d7Lo*/
		
		if (x0 > x1)	//0号点X坐标大于1号点X坐标
		{
			/*交换两点坐标*/
			/*交换后不影响画线，但是画线方向由第一、二、三、四象限变为第一、四象限*/
			temp = x0; x0 = x1; x1 = temp;
			temp = y0; y0 = y1; y1 = temp;
		}
		
		if (y0 > y1)	//0号点Y坐标大于1号点Y坐标
		{
			/*将Y坐标取负*/
			/*取负后影响画线，但是画线方向由第一、四象限变为第一象限*/
			y0 = -y0;
			y1 = -y1;
			
			/*置标志位yflag，记住当前变换，在后续实际画线时，再将坐标换回来*/
			yflag = 1;
		}
		
		if (y1 - y0 > x1 - x0)	//画线斜率大于1
		{
			/*将X坐标与Y坐标互换*/
			/*互换后影响画线，但是画线方向由第一象限0~90度范围变为第一象限0~45度范围*/
			temp = x0; x0 = y0; y0 = temp;
			temp = x1; x1 = y1; y1 = temp;
			
			/*置标志位xyflag，记住当前变换，在后续实际画线时，再将坐标换回来*/
			xyflag = 1;
		}
		
		/*以下为Bresenham算法画直线*/
		/*算法要求，画线方向必须为第一象限0~45度范围*/
		dx = x1 - x0;
		dy = y1 - y0;
		incrE = 2 * dy;
		incrNE = 2 * (dy - dx);
		d = 2 * dy - dx;
		x = x0;
		y = y0;
		
		/*画起始点，同时判断标志位，将坐标换回来*/
		if (yflag && xyflag){OLED_DrawPoint(y, -x);}
		else if (yflag)		{OLED_DrawPoint(x, -y);}
		else if (xyflag)	{OLED_DrawPoint(y, x);}
		else				{OLED_DrawPoint(x, y);}
		
		while (x < x1)		//遍历X轴的每个点
		{
			x ++;
			if (d < 0)		//下一个点在当前点东方
			{
				d += incrE;
			}
			else			//下一个点在当前点东北方
			{
				y ++;
				d += incrNE;
			}
			
			/*画每一个点，同时判断标志位，将坐标换回来*/
			if (yflag && xyflag){OLED_DrawPoint(y, -x);}
			else if (yflag)		{OLED_DrawPoint(x, -y);}
			else if (xyflag)	{OLED_DrawPoint(y, x);}
			else				{OLED_DrawPoint(x, y);}
		}	
	}
}


/**
  * 函    数：OLED矩形
  * 参    数：X 指定矩形左上角的横坐标，范围：0~127
  * 参    数：Y 指定矩形左上角的纵坐标，范围：0~63
  * 参    数：Width 指定矩形的宽度，范围：0~128
  * 参    数：Height 指定矩形的高度，范围：0~64
  * 参    数：IsFilled 指定矩形是否填充
  *           范围：OLED_UNFILLED		不填充
  *                 OLED_FILLED			填充
  * 返 回 值：无
  * 说    明：调用此函数后，要想真正地呈现在屏幕上，还需调用更新函数
  */
void OLED_DrawRectangle(uint8_t X, uint8_t Y, uint8_t Width, uint8_t Height, uint8_t IsFilled)
{
	uint8_t i, j;
	if (!IsFilled)		//指定矩形不填充
	{
		/*遍历上下X坐标，画矩形上下两条线*/
		for (i = X; i < X + Width; i ++)
		{
			OLED_DrawPoint(i, Y);
			OLED_DrawPoint(i, Y + Height - 1);
		}
		/*遍历左右Y坐标，画矩形左右两条线*/
		for (i = Y; i < Y + Height; i ++)
		{
			OLED_DrawPoint(X, i);
			OLED_DrawPoint(X + Width - 1, i);
		}
	}
	else				//指定矩形填充
	{
		/*遍历X坐标*/
		for (i = X; i < X + Width; i ++)
		{
			/*遍历Y坐标*/
			for (j = Y; j < Y + Height; j ++)
			{
				/*在指定区域画点，填充满矩形*/
				OLED_DrawPoint(i, j);
			}
		}
	}
}




