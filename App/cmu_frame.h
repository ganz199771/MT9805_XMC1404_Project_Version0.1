#ifndef _CMU_FRAME_H_
#define _CMU_FRAME_H_



#include <stdint.h>
#include "cmu_ntc.h"
#include "list.h"
#include "cmu_bsp_config.h"

// // 配置1
// #define CELL_TYPE Lithium_Iron_Phosphate  /* 磷酸铁锂 */
// #define CELL_CODE "INP24.8256106A-115.8Ah"
// #define CELL_SOURCE "国轩高科"
// #define PACK_CODE "IG_PACK 5.2kWh"
// #define CELL_SERIAL_COUNT 13
// #define PACK_CAPCITY 118
// #define HARDWARE_VERSION 1
// #define SOFTWARE_VERSION 1
// #define AFE_NAME "MT9805"
// #define OV_LIMIT 3.8f /* 过压阈值3.8V */
// #define UV_LIMIT 2.5f /* 欠压阈值2.5f */
// #define NTC_COUNT 4
// #define NTC_CODE "10K 3950"
// #define CMU_ID 0x0A
// #define CMU_BALANCE_DEFAULT_START_VOLT 3.6f // 默认均衡开启电压3.6V

// //配置2
// #define CELL_TYPE Ternary_lithium  /* 三元锂 */
// #define CELL_CODE "xxxx-0.3Ah"
// #define CELL_SOURCE "xxxx"
// #define PACK_CODE "IG_PACK 14.4Wh"
// #define CELL_SERIAL_COUNT 13
// #define PACK_CAPCITY 5
// #define HARDWARE_VERSION 1
// #define SOFTWARE_VERSION 1
// #define AFE_NAME "MT9805"
// #define OV_LIMIT 4.2f /* 过压阈值4.2V */
// #define UV_LIMIT 3.0f /* 欠压阈值3.0f */
// #define NTC_COUNT 4
// #define NTC_CODE "10K 3950"
// #define CMU_ID 0x0B
// #define CMU_BALANCE_DEFAULT_START_VOLT 4.0f // 默认均衡开启电压4.0V

// 配置3
#define CELL_TYPE Ternary_lithium  /* 三元锂 */
#define CELL_CODE "INP24.8256106A-115.8Ah"
#define CELL_SOURCE "国轩高科"
#define PACK_CODE "IG_PACK 5.2kWh"
#define CELL_SERIAL_COUNT 13
#define PACK_CAPCITY 118
#define HARDWARE_VERSION 1
#define SOFTWARE_VERSION 2
#define AFE_NAME "MT9805"
#define OV_LIMIT 4.2f /* 过压阈值 */
#define UV_LIMIT 3.4f /* 欠压阈值 */
#define NTC_COUNT 4
#define NTC_CODE "10K 3950"
#define CMU_ID 0x0B
#define CMU_BALANCE_DEFAULT_START_VOLT 4.0f

#define RS485_FRAME_MAGIC_BYTE1 0x49 /* "I" */
#define RS485_FRAME_MAGIC_BYTE2 0x47 /* "G" */

#define CMU_SOFT_REV 0x01
#define CMU_CONFIG_FIXHEAD 0x49474940

#define INVALID_CMU_ID 0xff
#define HOST_ID 0x01
#define BMS_ID 0x02

#define ZERO_CELSIUS_KELVIN 273.15f // 0℃对应的热力学温度

#define SOC_SCALE 30
#define ITEMP_SCALE 75
#define VOLTAGE_SCALE 0.001f // 从mV为单位转到V为单位
#define VOLT_TO_MVOLT_SCALE 1000 // 单位V转到mV为单位
#define TEMP_SCALE 100.f // 传输的温度值(K)与实际的温度值之间的比例系数
#define CMU_FAN_START_TEMP 40.f // 当NTC温度值超过40°C就开启风扇

#define CMU_MAX_OV_LIMIT 4.6f // 过压阈值的最大值
#define CMU_DEFAULT_OV_LIMIT 4.2f // 过压阈值默认值
#define CMU_MIN_OV_LIMIT 4.0f // 过压阈值的最小值
#define CMU_MAX_UV_LIMIT 3.4f // 欠压阈值的最大值
#define CMU_DEFAULT_UV_LIMIT 3.0f // 过压阈值默认值
#define CMU_MIN_UV_LIMIT 2.0f // 欠压阈值的最小值

#define CMU_BALANCE_ENABLE 0x01 // 允许均衡
#define CMU_BALANCE_DURING_MEAS_ENABLE 0x01 // 允许在测量时均衡
#define CMU_BALANCE_DEFAULT_PRECISION 20 // 10mV均衡精度

#define CMU_ALLOW_BALANCE_MASK 0x01
#define CMU_ALLOW_BALANCE_DURING_MEAS_MASK 0x02

#define CMU_FRAME_NO_DATA_LEN 6 // 

#define CMU_RS485_RX_BUFFER_MAX 0x60         // CMU接收RS485帧最长为96字节
#define CMU_RS485_TX_BUFFER_MAX 0x100        // CMU发送RS485帧最长为256字节
#define CMU_RS485_MEMBLOCK_COUNT_MAX 0x1A   // CMU接收RS485帧buffer的内存块数量最大值20个

#define CMU_RX_LIST_MAX_NODE 1
#define CMU_GPIO_COUNT 9

#define CMU_BIT1_12_MASK 0x0fff // 1~12节电芯的MASK位
#define CMU_BIT13_18_MASK 0x03f000 // 13~18节电芯的MASK位

#define CMU_INVALID_VOLTAGE 0xffff // 非法电压值

enum cmu_cmd_type
{
    Active, // BMS向CMU发送Active命令，CMU回复此命令表示自己在线

    Read_Pack_Config, // BMS主机读取电池包CMU配置
    Read_Cell_Type, // 读取电芯类型
    Read_Cell_Code_String, // 读取电芯型号
    Read_Pack_Code_String, // 读取电池代号
    Read_Cell_Serial_Count, // 读取电芯串数
    Read_Pack_Capacity, // 读取电芯容量
    Read_CMU_Version, // 读取CMU版本
    Read_CMU_AFE_Code_String, // 读取AFE型号
    Read_Cell_OV_UV_Limit, // 读取过压欠压阈值
    Read_NTC_Info, // 读取NTC数量和NTC型号
    Read_Balance_Config, // 读取均衡配置

    Read_Pack_State, // 上位机询问BMS主板，某个从机的状态，包括电压、NTC温度、过压欠压状态、均衡开关
    Read_Balance_State, // 均衡通道状态
    Read_all_cell_Voltage, // 读取电芯电压
    Read_all_gpio_Voltage, // 读取GPIO电压
    Read_all_NTC_Temp, // 读取所有温度
    Read_cell_OV_UV_status, // 读取过压欠压状态
    Read_Pack_Voltage, // 读取PACK总压
    Read_ChipTEMP, // 读取AFE芯片温度

    Open_circuit_inspection, // 电芯断路监测
    Control_Balance, // 强制启动/关闭均衡
    Heat_Pack, // 对pack进行加热
};


typedef struct cmu_rs485_frame
{
    uint8_t magic_tag[2]; // 帧头
    uint8_t transmitter_id; // 发送方ID
    uint8_t receiver_id; // 接收方ID
    uint8_t type; // 最高位为0表示请求，最高位为1表示响应
    uint8_t data_len;
    uint8_t* data;
    uint16_t crc;
} cmu_rs485_frame_t;


typedef enum cell_type_enum
{
    Zinc_manganese, // 锌锰电池
    Ternary_lithium, // 三元锂离子电池
    Lithium_Iron_Phosphate, // 磷酸铁锂电池
    Lead_acid, // 铅酸蓄电池
    Nickel_metal_hydride, // 镍氢电池
    Solar, // 太阳能电池
    Thermoelectric, // 温差电池
    Nuclear, // 核电池
}cell_type_t;

typedef union u32_union
{
    uint32_t u32_data;
    uint16_t u16_data[2];
    uint8_t u8_data[4];
}u32_union_t;



typedef struct cmu_config
{
    uint8_t cell_type; // 电芯类型
    uint8_t cell_serial_count; // 电芯数量
    uint8_t pack_capacity; // 电池容量Ah
    uint8_t cmu_hardware_version: 4; // CMU硬件版本
    uint8_t cmu_software_version: 4; // CMU软件版本
    uint8_t ntc_count; // NTC数量

    char ntc_code[0x10]; // NTC型号
    char cell_code_string[0x20]; // 电芯型号，例如"GXGK202511086"
    char cell_source[0x10]; // 电芯来源，例如"国轩高科"
    char pack_code_string[0x10]; // 电池代号
    char cmu_afe_code_string[0x10]; // AFE型号
} cmu_config_t;


typedef struct cmu_status
{
    uint32_t LiPo_OV_Status; // 每个电芯的OV状态集合
    uint32_t LiPo_UV_Status; // 每个电芯的UV状态集合
    uint32_t MT9805_DCC; // 均衡通道，每一个bit=1表示对于通道均衡开启

    uint32_t open_wire; // 断路状态，每个bit=1表示对应电芯连接到CMU板的线断了
    uint16_t cmu_board_ntc_temp_result[CMU_NTC_NUM]; // NTC温度值，= 实际温度(K) * 100
    uint16_t cmu_board_cell_voltage[CELL_SERIAL_COUNT]; // 电芯电压值，单位mV
    uint16_t mt9805_gpio_ref_voltage[CMU_GPIO_COUNT + 1]; // GPIO1~9电压，以及REF2电压，单位mV
    uint16_t pack_volt; // 单位mV
    uint8_t chip_temp; // 单位摄氏度
} cmu_status_t;


/// @brief 存储接收数据指针
typedef struct cmu_rx_node
{
    struct list_head entry;
    uint8_t* buffer_ptr; // 存储数据指针
}cmu_rx_node_t;


/// @brief 获取状态信息
/// @param  
/// @return 
cmu_status_t* get_cmu_status(void);

/// @brief 获取CMU配置
/// @param  
/// @return 
cmu_config_t* get_cmu_config(void);

/// @brief 新的OV写入到Flash
/// @param  
void update_flash_ov_limit(void);

/// @brief 新的OV写入到Flash
/// @param  
void update_flash_uv_limit(void);

/// @brief 初始化CMU状态结构体
/// @param  
void cmu_config_init(void);

#ifndef RX_WITH_LIST
/// @brief 当前是否接收到一帧命令
uint8_t cmu_catch_command();

/// @brief 完成命令响应
void cmu_response_done();

#else

cmu_rx_node_t* get_oldest_rx_node();

void free_rx_node(cmu_rx_node_t* rx_node);

// 接收链表允许插入新节点
void set_list_insert_flag();

void clear_list_insert_flag();

#endif

/// @brief 获取当前接收帧
/// @param  
/// @return 
cmu_rs485_frame_t* current_rx_frame(void);

/// @brief 回复主机消息
/// @param  
void cmu_reply(enum cmu_cmd_type cmd);

/// @brief 发送数据帧
/// @param frame_data 
/// @param frame_len 
void cmu_transmit_frame(uint8_t* frame_data, uint16_t frame_len);

#endif