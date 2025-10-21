# ch_hal

------

- [简介](#简介)
- [接口风格](#接口风格)
- [目录结构](#目录结构)
- [设备支持一览表](#设备支持一览表)
- [使用方法](#使用方法)

------

# 简介

[ch_hal](https://github.com/Emiya-Alter-O/ch_hal)是模仿stm32HAL库制作的，一个用于沁恒RISC-V内核系列MCU的HAL库。使用同一风格的接口对底层硬件进行操作，提升程序可读性。（持续开发中）

# 接口风格

| 接口         | 描述           |
|:-------------|:--------------|
| new_dev_xxx  | 创建一个对应设备|
| hal_xxx_init | 配置设备使用的底层硬件|
| hal_xxx_write| 向设备写入数据|
| hal_xxx_read | 读取设备数据|

示例：

```c
hal_dev_usart_t *usart1 = new_dev_usart(HAL_USART1);

if(usart1 != NULL)
{
    hal_usart_init(usart1, A9, A10, 115200);
}

while(1)
{
    if(hal_usart_read(usart1, read_buf, &read_size) == HAL_OK)
    {
        hal_usart_write(usart1, read_buf, read_size);
    }
}
```

# 目录结构

| 路径      | 说明        |
|:----------|:-----------|
|  hal/     | 项目源码文件|
|  example/ | 示例工程|
|  pic/     | 相关图片|

# 设备支持一览表

| 设备        | 计划 | 预览  | 稳定  |
|:-----------|:-----|:------|:------|
| `USART`    | [√]  |  [√]  |       |
| `SPI`      | [√]  |       |       |
| `IIC`      | [√]  |       |       |
| `CAN`      | [√]  |       |       |

开发过程中使用的硬件是沁恒官方的CH32V307评估版:

![开发板](pic/CH32V307.png)

2025/10/21完成USART设备预览开发，详见example/USART/preview/路径下的工程，测试效果如图：

![USART测试](pic/usart.png)

# 使用方法

将hal/目录复制到目标工程，并添加hal/路径到c编译器include path即可

[回到顶部](#ch_hal)
