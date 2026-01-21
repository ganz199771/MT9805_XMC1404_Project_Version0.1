
#include "cmu_can.h"

#include <cycfg.h>
#include <xmc_can.h>
#include "cmu_CANOpen_slave.h"
#include "timers.h"
/******************  移植部分（开始）  ***********************/

#define TIMER_MAX_COUNT 70000              //最大时间计数

unsigned int TimeCNT=0;                     //时间计数
unsigned int NextTime=0;                    //下一次触发时间计数

static TIMEVAL last_time_set = TIMEVAL_MAX; //上一次的时间计数

// 设置下一个定时时间点，到了这个时间点就调用一下函数TimeDispatch()，value是当前时间点到下个超时时间点的长度
void setTimer(TIMEVAL value)
{
    NextTime=(TimeCNT + value) % TIMER_MAX_COUNT;
}

// 获取当前定时周期已经过去的时间
TIMEVAL getElapsedTime(void)
{
    // 如果当前的时间计数TimeCNT > 上一次的时间计数last_time_set，那么流逝的时间 = TimeCNT - last_time_set
    // 如果当前的时间计数TimeCNT < 上一次的时间计数last_time_set，只能说明TimeCNT溢出，需要先加上TIMER_MAX_COUNT，再减去last_time_set才能获取流逝时间
    TIMEVAL elapsed_time = TimeCNT > last_time_set ? TimeCNT - last_time_set : TimeCNT + TIMER_MAX_COUNT - last_time_set;
    //last_time_set = TimeCNT;
    return elapsed_time;
}

void timerForCan(void)
{
    TimeCNT++;

    if(TimeCNT>=TIMER_MAX_COUNT)
        TimeCNT=0;

    if(TimeCNT==NextTime)
        TimeDispatch();
}

// 用于CANOpen的硬件定时器，每次发生定时中断（1ms间隔）
void ccu4_0_SR0_INTERRUPT_HANDLER(void)
{
	last_time_set = TimeCNT; // 保存现在的时间戳 TimeCNT 到 last_time_set
	timerForCan(); // 时间戳+1，针对时间戳不同的情况做出不同行为
}

uint8_t canSend(CAN_PORT notused, Message *message)
{
	/* 组装CAN数据包 */
	CAN_Node_LMO_0.can_data_length = message->len;				        /* 数据长度 */
	memcpy(CAN_Node_LMO_0.can_data_byte, message->data, message->len);	/* 数据 */
    CAN_Node_LMO_0.can_identifier = message->cob_id; // 发送方ID
    
	/* 发送数据包 */
    // 修改Message object为发送类型
    CAN_Node_LMO_0.can_mo_type = XMC_CAN_MO_TYPE_TRANSMSGOBJ;
	XMC_CAN_MO_Config(&CAN_Node_LMO_0);
    XMC_CAN_MO_UpdateData(&CAN_Node_LMO_0);
    XMC_CAN_MO_Transmit(&CAN_Node_LMO_0);

	/* 等待发送成功 */
    uint16_t tx_check_times_left = 0xffff;
    while (XMC_CAN_MO_GetStatus(&CAN_Node_LMO_0) & XMC_CAN_MO_STATUS_TX_PENDING)
    {
        tx_check_times_left--;
        if(tx_check_times_left == 0)
            return 1; //防止未接入can网络卡死在此循环中
    }
    
	return 0;
}


Message canopen_rx_message;
extern CO_Data cmu_CANOpen_slave_Data;

void CAN0_0_IRQHandler(void)
{
    XMC_CAN_MO_Receive(&CAN_Node_LMO_0);
    /* 组装CANOpen数据包 */
    canopen_rx_message.cob_id = CAN_Node_LMO_0.can_identifier; // ID
    canopen_rx_message.rtr = 0;
    canopen_rx_message.len = CAN_Node_LMO_0.can_data_length;
    memcpy(canopen_rx_message.data, CAN_Node_LMO_0.can_data_byte, canopen_rx_message.len);
    canDispatch(&cmu_CANOpen_slave_Data, &canopen_rx_message);
}

/******************  移植部分（结束）  ***********************/













