#ifndef _APP_H
#define _APP_H

#include <stdint.h>

#include "cmu_bsp_config.h"
#include "mt_9805.h"

#define TEST_ALL_MOD 1

#define TABLE_SORT_TYPE_BACKWARD 1 
#define TABLE_SORT_TYPE_FORWARD 0 

#define CMU_USE_CANOPEN 0

#define MT9805_REF2_VOLT_MIN 2980 /* 下限 2.98V */
#define MT9805_REF2_VOLT_MAX 3020 /* 上限 3.02V */

extern uint8_t ADC_Freq;

/// @brief 处理来自主机的任务
/// @param  
void process_command(void);

/// @brief MT9805后台工作
/// @param  
void mt9805_background_work(void);

/// @brief 更新CANOPEN TPDO的映射参数数据
/// @param  
void canopen_update_TPDO_mapping_data(void);

/// @brief 强制读取电芯电压
/// @param  
void pack_show_basic_info(void);

#endif
