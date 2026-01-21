

#include "cmu_rs485.h"
#include "mt_9805.h"
#include "app.h"

#include <xmc_uart.h>
#include <cycfg.h>

void InvertUint8(uint8_t *DesBuf, uint8_t *SrcBuf)
{
    uint8_t temp = 0;
 
    for (int i = 0; i < 8; i++) {
        if (SrcBuf[0] & (1 << i)) {
            temp |= 1 << (7 - i);
        }
    }
    DesBuf[0] = temp;
}

void InvertUint16(uint16_t *DesBuf, uint16_t *SrcBuf)  
{
    uint16_t temp = 0;
 
    for (int i = 0; i < 16; i++) {
        if (SrcBuf[0] & (1 << i)) {
            temp |= 1 << (15 - i);
        }
    }
    DesBuf[0] = temp;
}

uint16_t CRC16_MODBUS(uint8_t *puchMsg, uint16_t usDataLen)
{
    uint16_t wCRCin = 0xFFFF;
    uint16_t wCPoly = 0x8005;
    uint8_t wChar = 0;
 
    while (usDataLen--) {
        wChar = *(puchMsg++);
        InvertUint8(&wChar, &wChar);
        wCRCin ^= (wChar << 8);
 
        for (int i = 0; i < 8; i++)
        {
            if (wCRCin & 0x8000) {
                wCRCin = (wCRCin << 1) ^ wCPoly;
            } else {
                wCRCin = wCRCin << 1;
            }
        }
    }
    InvertUint16(&wCRCin, &wCRCin);
    return (wCRCin);
}

/// @brief 重新启动485接收中断
/// @param  
void restart_rs485(void)
{
    XMC_UART_CH_EnableEvent(RS485_Node_HW, XMC_UART_CH_EVENT_STANDARD_RECEIVE);
}


void rs485_transmit(uint8_t* frame_data, uint16_t frame_len)
{
    XMC_GPIO_SetOutputHigh(RS485_Mode_Pin_PORT, RS485_Mode_Pin_PIN);
    XMC_Delay(1);
    for (uint16_t i = 0; i < frame_len; i++)
    {
        XMC_UART_CH_Transmit(RS485_Node_HW, frame_data[i]);
        uint16_t tx_check_times_left = 0xffff;
        while (!(XMC_UART_CH_GetStatusFlag(RS485_Node_HW) & XMC_UART_CH_STATUS_FLAG_TRANSMITTER_FRAME_FINISHED))
        {
            tx_check_times_left--;
            if(tx_check_times_left == 0)
                return;
        }
    }
    XMC_Delay(1);
    XMC_GPIO_SetOutputLow(RS485_Mode_Pin_PORT, RS485_Mode_Pin_PIN);
}



