
#ifndef CMU_BSP_CONFIG_H
#define CMU_BSP_CONFIG_H

// #define __DEBUG 

#ifdef __DEBUG
#define debug_print(format, ...) printf(format, ##__VA_ARGS__)
#else
#define debug_print(format, ...)
#endif


// 如果定义了 RX_WITH_LIST ，表示使用list链表存储接收数据，这样可以尽可能少的丢失接收命令
// 如果没有定义 RX_WITH_LIST， 表示使用阻塞模式来接收数据，每次接收一个命令后，关闭接收中断，等待处理完-发送完响应后再开启接收中断
#define RX_WITH_LIST

#endif