
#ifndef _CMU_VERSION0_1_RS485_H_
#define _CMU_VERSION0_1_RS485_H_

#include <stdint.h>
#include "cmu_ntc.h"


/// @brief 计算CRC16校验值
/// @param puchMsg 
/// @param usDataLen 
/// @return 
uint16_t CRC16_MODBUS(uint8_t *puchMsg, uint16_t usDataLen);


/// @brief 重新启动RS485，当使用环形接收缓冲区或者内存池时，此函数不使用
/// @param  
void restart_rs485(void);


/// @brief RS485总线上发送数据
/// @param frame_data 
/// @param frame_len 
void rs485_transmit(uint8_t* frame_data, uint16_t frame_len);


#endif


