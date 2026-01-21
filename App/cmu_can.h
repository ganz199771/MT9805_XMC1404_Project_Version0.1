
#ifndef _CMU_CAN_H_
#define _CMU_CAN_H_

#include <stdint.h>
#include "canfestival.h"

#define CMU_CAN_ID 0x01


typedef struct cmu_can_frame
{
    uint8_t type; // 最高位为0表示请求，最高位为1表示响应
    uint8_t pack_len; // 拆包/组包的总包数量
    uint8_t pack_pos; // 当前包所在的位置。因为数据长度较大需要进行拆包和组包
    uint8_t data_len; // 数据长度
    uint8_t* data_buf; // 数据存储区
}cmu_can_frame_t;

/// @brief 移植can发送函数接口
/// @param notused 
/// @param message 
/// @return 
uint8_t canSend(CAN_PORT notused, Message *message);


#endif
