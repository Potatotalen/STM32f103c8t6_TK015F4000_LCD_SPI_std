
#ifndef __SPI_H
#define __SPI_H
#include "stm32f10x.h"

#define GPIO_SPI2     GPIOB
#define RCC_SPI2      RCC_APB2Periph_GPIOB
#define LCD_DC        GPIO_Pin_14
#define SPI2_CS       GPIO_Pin_12
#define SPI2_SCK      GPIO_Pin_13
//#define SPI2_MISO     GPIO_Pin_6
#define SPI2_MOSI     GPIO_Pin_15

#define LCD_RST_PORT  GPIOD
#define LCD_RST_PIN   GPIO_Pin_13
#define LCD_BL_PORT   GPIOA
#define LCD_BL_PIN    GPIO_Pin_2

																					  
void SPI2_Init(void);			 //ʼSPI 
u8 SPI2_ReadWriteByte(u8 TxData);//SPI2߶дһֽ
		 
#endif

