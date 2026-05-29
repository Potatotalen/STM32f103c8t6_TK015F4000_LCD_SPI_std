#include "stm32f10x.h"
#include "LCD.h"
#include "spi.h"
#include <stdio.h>
#include "ASCII.h"
#include "GB1616.h"	//16*16汉字字模


void LCD_delay(int time)                  //延时函数
{
	volatile  unsigned short i,j;
	for(i=0;i<time;i++)
		for(j=0;j<1000;j++)	;
}  
static void WriteComm(u16 CMD)            //写命令
{			
	LCD_RS(0);
	SPI_CS(0);	
	SPI_I2S_SendData(SPI2, CMD);while(!(SPI2->SR&0x0002));
}
static void WriteData(u16 tem_data)       //写数据
{			
	LCD_RS(1);
	SPI_CS(0);	
	SPI_I2S_SendData(SPI2, tem_data);while(!(SPI2->SR&0x0002));
}

/**********************************************
Lcd初始化函数
***********************************************/
void Lcd_Initialize(void)
{	
SPI2_Init();
SPI_CS(1);
SPI_CS(0);	
LCD_delay(10);//等待复位完成（注意：如果你的单片机启动后，没什么事干就直接初始化液晶，要加点延时，
                //你也可以先初始化其它外设，例如串口等，打印点什么消耗时间，以此等待液晶硬件复位完成）
	
WriteComm(0x11);     

LCD_delay(1);                //ms                         

WriteComm(0x36);     
WriteData(0x48);   

WriteComm(0x3A);     
WriteData(0x77);   

WriteComm(0xF0);     
WriteData(0xC3);   

WriteComm(0xF0);     
WriteData(0x96);   

WriteComm(0xB4);     
WriteData(0x01);   

WriteComm(0xB7);     
WriteData(0xC6);  

WriteComm(0xB9);     
WriteData(0x02); 

WriteComm(0xC0);     
WriteData(0xF0);   
WriteData(0x65);   

WriteComm(0xC1);     
WriteData(0x15);   

WriteComm(0xC2);     
WriteData(0xAF);     

WriteComm(0xC5);     //VCOM                       
WriteData(0x22);     

WriteComm(0xE8);     
WriteData(0x40);   
WriteData(0x8A);   
WriteData(0x00);   
WriteData(0x00);   
WriteData(0x29);   
WriteData(0x19);   
WriteData(0xA5);   
WriteData(0x33);   

WriteComm(0xE0);     
WriteData(0xD0);   
WriteData(0x04);   
WriteData(0x08);   
WriteData(0x09);   
WriteData(0x08);   
WriteData(0x15);   
WriteData(0x2F);   
WriteData(0x42);   
WriteData(0x46);   
WriteData(0x28);   
WriteData(0x15);   
WriteData(0x16);   
WriteData(0x29);   
WriteData(0x2D);   

WriteComm(0xE1);     
WriteData(0xD0);   
WriteData(0x04);   
WriteData(0x09);   
WriteData(0x09);   
WriteData(0x08);   
WriteData(0x15);   
WriteData(0x2E);   
WriteData(0x46);   
WriteData(0x46);   
WriteData(0x28);   
WriteData(0x15);   
WriteData(0x15);   
WriteData(0x29);   
WriteData(0x2D);   

WriteComm(0xF0);     
WriteData(0x3C);   

WriteComm(0xF0);     
WriteData(0x69);  

LCD_delay(1);                

WriteComm(0x29);  
WriteComm(0x21);    
		
WriteComm(0x3A); WriteData(0x55);//55是565，也就是16位；66是666，也就是18位，77则是888，即24位(注意：需要能支持24位的液晶屏才可设置77)
WriteComm(0x36); WriteData(0x48);// D3位取反，RGB中RB交换；D5位取反，是切换横竖屏；D6，D7位是x与y轴的镜像
	
Lcd_Light_ON;
}
/**********************************************
函数名：开窗函数(操作窗口)

入口参数：XStart x方向的起点
          Xend   x方向的终点
					YStart y方向的起点
          Yend   y方向的终点

这个函数的意义是：开一个矩形框，方便接下来往这个框填充数据
注意：xStart、yStart、Xend、Yend随着屏幕的旋转而改变，位置是矩形框的四个角
***********************************************/
void BlockWrite(unsigned int Xstart,unsigned int Xend,unsigned int Ystart,unsigned int Yend) 
{
	WriteComm(0x2a);   
	WriteData(Xstart>>8);
	WriteData(Xstart&0xff);
	WriteData(Xend>>8);
	WriteData(Xend&0xff);

	WriteComm(0x2b);   
	WriteData(Ystart>>8);
	WriteData(Ystart&0xff);
	WriteData(Yend>>8);
	WriteData(Yend&0xff);

	WriteComm(0x2c);
}
/**********************************************
函数名：Lcd矩形填充函数

入口参数：xStart x方向的起始点
          ySrart y方向的终止点
          xLong  要选定矩形的x方向长度
          yLong  要选定矩形的y方向长度
          Color  要填充的颜色
***********************************************/
void Lcd_ColorBox(u16 xStart,u16 yStart,u16 xLong,u16 yLong,u32 Color)
{
	u32 temp;

	BlockWrite(xStart,xStart+xLong-1,yStart,yStart+yLong-1);
	LCD_RS(1);
	SPI_CS(0);
	for (temp=0; temp<xLong*yLong; temp++)
	{
			
		SPI_I2S_SendData(SPI2, Color>>8);while(!(SPI2->SR&0x0002));
		SPI_I2S_SendData(SPI2, Color);while(!(SPI2->SR&0x0002));
			
	}
	SPI_CS(1);
}
/******************************************
函数名：Lcd图像填充
功能：向Lcd指定位置填充图像
入口参数：
					(x,y): 图片左上角起始坐标
					(pic_H,pic_V): 图片的宽高
					 pic  指向存储图片数组的指针
******************************************/
void LCD_Fill_Pic(u16 x, u16 y,u16 pic_H, u16 pic_V, const unsigned char* pic)
{
  unsigned long i;

	BlockWrite(x,x+pic_H-1,y,y+pic_V-1);
	LCD_RS(1);

	
	for (i = 0; i < pic_H*pic_V*2; i++)
	{
		SPI_I2S_SendData(SPI2, pic[i]);while(!(SPI2->SR&0x0002));
	}
}
//=============== 在x，y 坐标上打一个颜色为Color的点 ===============//
void DrawPixel(u16 x, u16 y, u32 Color)
{
	BlockWrite(x,x,y,y);
	LCD_RS(1);
	SPI_I2S_SendData(SPI2, Color>>8);while(!(SPI2->SR&0x0002));
	SPI_I2S_SendData(SPI2, Color);while(!(SPI2->SR&0x0002));
}
/**********画水平线**********
x0:    水平线起始坐标
x1:    水平线结束坐标
y:     水平线y坐标
Color: 线段颜色
*****************************/
void LCD_draw_HLine(u16 x0,u16 x1,u16 y,u32 Color)
{
	u16 i;
	BlockWrite(x0,x1,y,y);
	LCD_RS(1);
	for(i=0;i<x1-x0+1;i++)
		{
			SPI_I2S_SendData(SPI2, Color>>8);while(!(SPI2->SR&0x0002));
			SPI_I2S_SendData(SPI2, Color);while(!(SPI2->SR&0x0002));
		}
}
/**********画垂直线**********
x:     垂直线x坐标
y0:    垂直线起始坐标
y1:    垂直线结束坐标
Color: 线段颜色
*****************************/
void LCD_draw_VLine(u16 x,u16 y0,u16 y1,u32 Color)
{
	u16 i;
	BlockWrite(x,x,y0,y1);
	LCD_RS(1);
	for(i=0;i<y1-y0+1;i++)
		{
			SPI_I2S_SendData(SPI2, Color>>8);while(!(SPI2->SR&0x0002));
			SPI_I2S_SendData(SPI2, Color);while(!(SPI2->SR&0x0002));
		}
}
/**********电池电量显示**********
x,y :      电池显示位置坐标
power_per: 电池显示的百分比，范围为0~4
*********************************/
void draw_Bat(u16 x,u16 y,u8 power_per)
{
	u8 i,j;
	LCD_draw_VLine(x,y,y+5,BLACK);
	LCD_draw_VLine(x,y+5+10,y+5+10+5,BLACK);
	
	LCD_draw_HLine(x,x+28,y,BLACK);
	LCD_draw_HLine(x,x+28,y+20,BLACK);
	
	LCD_draw_VLine(x+28,y,y+5,BLACK);
	LCD_draw_VLine(x+28,y+5+10,y+5+10+5,BLACK);
	
	LCD_draw_HLine(x+28,x+28+3,y+5,BLACK);
	LCD_draw_HLine(x+28,x+28+3,y+5+10,BLACK);
	
	LCD_draw_VLine(x+28+3,y+5,y+5+10,BLACK);
	
	for(j=0;j<power_per;j++)
	{
		BlockWrite(x+3,x+3+4,y+3,y+3+14);
		LCD_RS(1);
		for(i=0;i<5*15;i++)
			{
				SPI_I2S_SendData(SPI2, BLACK>>8);while(!(SPI2->SR&0x0002));
				SPI_I2S_SendData(SPI2, BLACK);				
			}
		x=x+6;
	}
}
/**********8*16字体 ASCII码 显示*************
(x,y): 显示字母的起始坐标
num:   要显示的字符:" "--->"~"
fColor 前景色
bColor 背景色
flag:  有背景色(1)无背景色(0)
*********************************************/
void SPILCD_ShowChar(unsigned short x,unsigned short y,unsigned char num, unsigned int fColor, unsigned int bColor,unsigned char flag) 
{       
	unsigned char temp;
	unsigned int pos,i,j;  

	num=num-' ';//得到偏移后的值
	i=num*16; 	
	for(pos=0;pos<16;pos++)
		{
			temp=nAsciiDot[i+pos];	//调通调用ASCII字体
			for(j=0;j<8;j++)
		   {                 
		        if(temp&0x80)
							DrawPixel(x+j,y,fColor);
						else 
							if(flag) DrawPixel(x+j,y,bColor); //如果背景色标志flag为1
							temp<<=1; 
		    }
			 y++;
		}		 
}  

/**********写一个16x16的汉字*****************
(x,y): 显示汉字的起始坐标
c[2]:  要显示的汉字
fColor 前景色
bColor 背景色
flag:  有背景色(1)无背景色(0)
*********************************************/
void PutGB1616(unsigned short x, unsigned short  y, unsigned char c[2], unsigned int fColor,unsigned int bColor,unsigned char flag)
{
	unsigned int i,j,k;
	unsigned short m;
	for (k=0;k<64;k++) { //64标示自建汉字库中的个数，循环查询内码
	  if ((codeGB_16[k].Index[0]==c[0])&&(codeGB_16[k].Index[1]==c[1]))
			{ 
    	for(i=0;i<32;i++) 
			{
				m=codeGB_16[k].Msk[i];
				for(j=0;j<8;j++) 
				{		
					if((m&0x80)==0x80) {
						DrawPixel(x+j,y,fColor);
						}
					else {
						if(flag) DrawPixel(x+j,y,bColor);
						}
					m=m<<1;
				} 
				if(i%2){y++;x=x-8;}
				else x=x+8;
		  }
		}  
	  }	
	}
/**********显示一串字*****************
(x,y): 字符串的起始坐标
*s:    要显示的字符串指针
fColor 前景色
bColor 背景色
flag:  有背景色(1)无背景色(0)
*********************************************/
void LCD_PutString(unsigned short x, unsigned short y, char *s, unsigned int fColor, unsigned int bColor,unsigned char flag) 
	{
		unsigned char l=0;
		while(*s) 
			{
				if( (unsigned char)*s < 0x80) 
						{
							SPILCD_ShowChar(x+l*8,y,*s,fColor,bColor,flag);
							s++;l++;
						}
				else
						{
							PutGB1616(x+l*8,y,(unsigned char*)s,fColor,bColor,flag);
							s+=2;l+=2;
						}
			}
	}

