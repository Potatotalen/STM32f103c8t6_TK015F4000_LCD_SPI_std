# STM32F103C8T6 + TK015F4000 SPI LCD

基于 STM32F103C8T6 标准库的 1.54 寸 SPI LCD（TK015F4000）驱动项目。

## 硬件

| 项目           | 型号                  |
| -------------- | --------------------- |
| MCU            | STM32F103C8T6         |
| 屏幕           | TK015F4000            |
| 分辨率         | 320 x 320             |
| 接口           | 4 线 SPI（CS/DC/SCK/MOSI） |
| 颜色格式       | RGB565（16 位）       |

## 引脚连接

| 功能     | 引脚 |
| -------- | ---- |
| CS       | PB12 |
| DC (RS)  | PB14 |
| SCK      | PB13 |
| MOSI     | PB15 |
| RST      | PD13 |
| BL (背光) | PA2  |

SPI2 挂载在 APB1（36MHz），分频系数 2，实际速率 18MHz。SPI Mode 3（CPOL=High, CPHA=2Edge）。

## 移植说明

- 原始代码基于 STM32F103VCT6 + SPI1
- 移植到 STM32F103C8T6，SPI 改为 SPI2
- 修复了 `Lcd_ColorBox` 在 SPI2 较低速率下因 TXE 检查缺失导致的颜色错乱问题

## 目录结构

```
├── bsp/
│   ├── LCD/          LCD 驱动
│   │   ├── LCD.c     液晶初始化、画图、字符显示
│   │   ├── LCD.h     函数声明、颜色宏定义
│   │   ├── ASCII.h   8x16 ASCII 字库
│   │   └── GB1616.h  16x16 汉字字库
│   ├── SPI/
│   │   ├── spi.c     SPI2 初始化、读写
│   │   └── spi.h     引脚定义
│   ├── icon_128x128.h  128x128 图片数据
│   └── main.c        主程序
└── Objects/          编译产物
```

## 构建

使用 Keil MDK-ARM 打开 `Project.uvprojx`，编译下载即可。

## 来源

- 屏幕购于淘宝，型号 TK015F4000
- 官网：[www.hjrkj.com](http://www.hjrkj.com)
