


#include "LCD.h"
#include "icon_128x128.h"

int main(void)
{
	SystemInit();       //系统初始化
	Lcd_Initialize();   //LCD初始化
	
	Lcd_ColorBox(0,0,XSIZE_PHYS,YSIZE_PHYS,GREEN);   //全屏填充绿色
	
	draw_Bat(280,10,3);//电池图标
	LCD_PutString(10,0,"支持",YELLOW,RED,1);
	LCD_PutString(10,20,"www.hjrkj.com ",YELLOW,RED,1);
	LCD_PutString(10,40,"1.54 inch SPI LCD 320x320",YELLOW,RED,0);
	LCD_PutString(10,60,"TEL: 0755-21006150",YELLOW,RED,0);
	LCD_PutString(10,80,"Hello world!",YELLOW,RED,0);
	LCD_PutString(10,120,"LCD SPI mode show",YELLOW,RED,0);
	
	Lcd_ColorBox(50,200,20,20,YELLOW);  //画一个小方块
	Lcd_ColorBox(100,250,20,20,YELLOW);

	LCD_Fill_Pic(150,160,128, 128, gImage_icon_128x128);  //显示一张图片
	
	
	while (1)
	{
		
	}
}
