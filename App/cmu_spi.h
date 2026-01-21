
#ifndef _CMU_SPI_H_
#define _CMU_SPI_H_

#include <stdint.h>

#define USE_SOFT_SPI 1

// 拉低片选线
void SPI_CS_LOW(void);

// 释放片选线
void SPI_CS_HIGH(void);

// SPI总线发送有效字节（忽略接收）以及发送无效字节（0xff）接收有效字节
uint8_t SPI_WriteReadByte(uint8_t byte);

#endif