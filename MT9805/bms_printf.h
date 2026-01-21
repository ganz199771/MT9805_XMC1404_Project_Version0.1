#ifndef _BMS_PRINTF_H
#define _BMS_PRINTF_H

#include "stdint.h"
#include "string.h"
#include "mt_9805.h"

void Print9805_PWM(uint8_t ChipSize, MT9805_ConfgGroup group);
void Print9805_S(uint8_t ChipSize, MT9805_ConfgGroup group);
// void Print9805_IIC_COMM(uint8_t ChipSize);
void Print9805_COMM(uint8_t ChipSize);
void Print9805_nctTemp(uint8_t ChipSize);
void Print9805_CFGR(uint8_t ChipSize, MT9805_ConfgGroup group);
void Print9805_StaReg(uint8_t ChipSize, MT9805_StatGroup group);
void Print9805_AuxReg(uint8_t ChipSize, MT9805_AuxGroup group);
void Print9805_PDOL(uint8_t ChipSize, MT9805_AdcValGroup group);
void Print9805_VoltReg(uint8_t ChipSize, MT9805_AdcValGroup group);
void printf_MT9805DataErrorFlag(unsigned char ChipSize);
void Print9805_ADOL_VoltReg(uint8_t ChipSize, MT9805_AdcValGroup group);

#endif
