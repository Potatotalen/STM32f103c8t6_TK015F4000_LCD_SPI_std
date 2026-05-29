/**********************************************
 * SPI2 初始化（4线SPI：SCK/MOSI/CS/DC）
 *
 * 时钟架构：
 *   SPI1 挂在 APB2（72MHz），SPI2 挂在 APB1（36MHz）
 *   本项目从 SPI1 移植到 SPI2，速度减半
 *
 * 引脚分配（SPI2）：
 *   PB13 = SCK    PB15 = MOSI
 *   PB12 = CS     PB14 = DC(RS)
 *   PD13 = RST    PA2  = BL(背光)
 *
 * 重要：
 *   每次写 SPI->DR 后必须检查 TXE 标志位（SR 第1位=0x0002），
 *   确认 TX 缓冲已空才能写下一个字节，否则会丢数据导致颜色错乱。
 *   参见 LCD.c 中 LCD_Fill_Pic 的正确写法：
 *     SPI_I2S_SendData(SPI2, data); while(!(SPI2->SR&0x0002));
 **********************************************/
#include "spi.h"
#include "stm32f10x.h"

void SPI2_Init(void)
{
	SPI_InitTypeDef  SPI_InitStructure;
	GPIO_InitTypeDef GPIO_InitStructure;

	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB | RCC_APB2Periph_AFIO, ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_SPI2, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA , ENABLE);

	/* Configure SPI pins: SCK and MOSI */
	GPIO_InitStructure.GPIO_Pin = SPI2_MOSI | SPI2_SCK;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIO_SPI2, &GPIO_InitStructure);

	/* Configure LCD DC and CS */
	GPIO_InitStructure.GPIO_Pin = LCD_DC | SPI2_CS;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIO_SPI2, &GPIO_InitStructure);
	GPIO_SetBits(GPIO_SPI2, SPI2_CS);

	/* Configure LCD Reset and Backlight */
	GPIO_InitStructure.GPIO_Pin = LCD_BL_PIN;
	GPIO_Init(LCD_BL_PORT, &GPIO_InitStructure);

	/* SPI 模式配置 */
	SPI_InitStructure.SPI_Direction = SPI_Direction_2Lines_FullDuplex;  // 全双工
	SPI_InitStructure.SPI_Mode = SPI_Mode_Master;                       // 主机模式
	SPI_InitStructure.SPI_DataSize = SPI_DataSize_8b;                   // 8bit/帧
	SPI_InitStructure.SPI_CPOL = SPI_CPOL_High;    // SCK 空闲时高电平
	SPI_InitStructure.SPI_CPHA = SPI_CPHA_2Edge;   // 第2个边沿采样 → SPI Mode 3
	SPI_InitStructure.SPI_NSS = SPI_NSS_Soft;                          // 软件控制 CS
	SPI_InitStructure.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_2; // 36MHz/2=18MHz
	SPI_InitStructure.SPI_FirstBit = SPI_FirstBit_MSB;                  // 高位先发
	SPI_InitStructure.SPI_CRCPolynomial = 7;

	SPI_Init(SPI2, &SPI_InitStructure);
	SPI_Cmd(SPI2, ENABLE);
}

/**********************************************
 * SPI2 读写一字节（带超时保护）
 * 先等 TXE（发送缓冲空），写入数据
 * 再等 RXNE（接收非空），读取返回
 * 每步最大重试 200 次，超时返回 0
 **********************************************/
u8 SPI2_ReadWriteByte(u8 TxData)
{
	u8 retry = 0;
	while (SPI_I2S_GetFlagStatus(SPI2, SPI_I2S_FLAG_TXE) == RESET)
	{
		retry++;
		if (retry > 200) return 0;
	}
	SPI_I2S_SendData(SPI2, TxData);
	retry = 0;
	while (SPI_I2S_GetFlagStatus(SPI2, SPI_I2S_FLAG_RXNE) == RESET)
	{
		retry++;
		if (retry > 200) return 0;
	}
	return SPI_I2S_ReceiveData(SPI2);
}
