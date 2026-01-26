


#include "cmu_frame.h"
#include "xmc_uart.h"
#include "xmc_flash.h"
#include <cycfg.h>
#include "app.h"
#include "cmu_rs485.h"
#include "mempool.h"
#include <stdlib.h>
#include <stdio.h>

cmu_status_t _cmu_status;
cmu_rs485_frame_t rx_frame;
cmu_config_t _cmu_config;

cmu_rx_node_t rx_node_head;
MemoryPool* _cmu_mempool = NULL;

uint8_t rx_pos = 0;
uint8_t cmu_rx_buffer[CMU_RS485_RX_BUFFER_MAX];
uint8_t cmu_reply_buffer[CMU_RS485_TX_BUFFER_MAX];

#ifndef RX_WITH_LIST
uint8_t rx_frame_received = 0; // 置1表示收到一帧命令
#else
volatile uint8_t rx_list_allow_insert = 1; // 是否允许对接收链表插入节点
#endif


#define XMC_SECTOR_ADDR   (uint32_t *)0x10032000U // 存储CMU状态信息结构体的位置

static void cmu_init_flash_config(void)
{
    // 一个sector=1024个word
    XMC_FLASH_EraseSector(XMC_SECTOR_ADDR); // 先擦除

    uint32_t config_data[XMC_FLASH_WORDS_PER_BLOCK] =
    {
        CMU_CONFIG_FIXHEAD, 0xffffffffU, 0xffffffffU, 0xffffffffU
    };

    memcpy(_cmu_config.cell_code_string, CELL_CODE, sizeof(CELL_CODE));
    memcpy(_cmu_config.cell_source, CELL_SOURCE, sizeof(CELL_SOURCE));
    memcpy(_cmu_config.pack_code_string, PACK_CODE, sizeof(PACK_CODE));
    memcpy(_cmu_config.cmu_afe_code_string, AFE_NAME, sizeof(AFE_NAME));
    memcpy(_cmu_config.ntc_code, NTC_CODE, sizeof(NTC_CODE));

    _cmu_config.cell_type = CELL_TYPE;
    _cmu_config.cell_serial_count = CELL_SERIAL_COUNT;
    _cmu_config.pack_capacity = PACK_CAPCITY;
    _cmu_config.cmu_hardware_version = HARDWARE_VERSION;
    _cmu_config.cmu_software_version = SOFTWARE_VERSION;
    _cmu_config.ntc_count = NTC_COUNT;

    u32_union_t cfg_data;
    cfg_data.u8_data[0] = _cmu_config.cell_type;
    cfg_data.u8_data[1] = _cmu_config.cell_serial_count;
    cfg_data.u8_data[2] = _cmu_config.pack_capacity;
    cfg_data.u8_data[3] = _cmu_config.cmu_hardware_version;
    config_data[1] = cfg_data.u32_data;

    cfg_data.u8_data[0] = _cmu_config.cmu_software_version;
    cfg_data.u8_data[1] = _cmu_config.ntc_count;
    cfg_data.u8_data[2] = cfg_data.u8_data[3] = 0xff;
    config_data[2] = cfg_data.u32_data;

    config_data[3] = 0xffffffff;

    XMC_FLASH_WriteBlocks(XMC_SECTOR_ADDR, config_data, 1, true); // 写配置数据

    /* 写入ntc_code[16] */
    for (uint8_t i = 0; i < 4; i++)
        cfg_data.u8_data[i] = _cmu_config.ntc_code[i];
    config_data[0] = cfg_data.u32_data;
    for (uint8_t i = 0; i < 4; i++)
        cfg_data.u8_data[i] = _cmu_config.ntc_code[i + 4];
    config_data[1] = cfg_data.u32_data;
    for (uint8_t i = 0; i < 4; i++)
        cfg_data.u8_data[i] = _cmu_config.ntc_code[i + 8];
    config_data[2] = cfg_data.u32_data;
    for (uint8_t i = 0; i < 4; i++)
        cfg_data.u8_data[i] = _cmu_config.ntc_code[i + 12];
    config_data[3] = cfg_data.u32_data;
    XMC_FLASH_WriteBlocks(XMC_SECTOR_ADDR + sizeof(uint32_t) * 4, config_data, 1, true); // 写配置数据

    // 开始写入cell_code_string[32]
    for (uint8_t i = 0; i < 4; i++)
        cfg_data.u8_data[i] = _cmu_config.cell_code_string[i];
    config_data[0] = cfg_data.u32_data;
    for (uint8_t i = 0; i < 4; i++)
        cfg_data.u8_data[i] = _cmu_config.cell_code_string[i + 4];
    config_data[1] = cfg_data.u32_data;
    for (uint8_t i = 0; i < 4; i++)
        cfg_data.u8_data[i] = _cmu_config.cell_code_string[i + 8];
    config_data[2] = cfg_data.u32_data;
    for (uint8_t i = 0; i < 4; i++)
        cfg_data.u8_data[i] = _cmu_config.cell_code_string[i + 12];
    config_data[3] = cfg_data.u32_data;
    XMC_FLASH_WriteBlocks(XMC_SECTOR_ADDR + sizeof(uint32_t) * 8, config_data, 1, true); // 写配置数据

    for (uint8_t i = 0; i < 4; i++)
        cfg_data.u8_data[i] = _cmu_config.cell_code_string[i + 16];
    config_data[0] = cfg_data.u32_data;
    for (uint8_t i = 0; i < 4; i++)
        cfg_data.u8_data[i] = _cmu_config.cell_code_string[i + 20];
    config_data[1] = cfg_data.u32_data;
    for (uint8_t i = 0; i < 4; i++)
        cfg_data.u8_data[i] = _cmu_config.cell_code_string[i + 24];
    config_data[2] = cfg_data.u32_data;
    for (uint8_t i = 0; i < 4; i++)
        cfg_data.u8_data[i] = _cmu_config.cell_code_string[i + 28]; // 写入cell_code_string[0x20]结束
    config_data[3] = cfg_data.u32_data;
    XMC_FLASH_WriteBlocks(XMC_SECTOR_ADDR + sizeof(uint32_t) * 12, config_data, 1, true); // 写配置数据

    // 开始写入cell_source[16]
    for (uint8_t i = 0; i < 4; i++)
        cfg_data.u8_data[i] = _cmu_config.cell_source[i];
    config_data[0] = cfg_data.u32_data;
    for (uint8_t i = 0; i < 4; i++)
        cfg_data.u8_data[i] = _cmu_config.cell_source[i + 4];
    config_data[1] = cfg_data.u32_data;
    for (uint8_t i = 0; i < 4; i++)
        cfg_data.u8_data[i] = _cmu_config.cell_source[i + 8];
    config_data[2] = cfg_data.u32_data;
    for (uint8_t i = 0; i < 4; i++)
        cfg_data.u8_data[i] = _cmu_config.cell_source[i + 12];
    config_data[3] = cfg_data.u32_data;
    XMC_FLASH_WriteBlocks(XMC_SECTOR_ADDR + sizeof(uint32_t) * 16, config_data, 1, true); // 写配置数据

    // 开始写入pack_code_string[16]
    for (uint8_t i = 0; i < 4; i++)
        cfg_data.u8_data[i] = _cmu_config.pack_code_string[i];
    config_data[0] = cfg_data.u32_data;
    for (uint8_t i = 0; i < 4; i++)
        cfg_data.u8_data[i] = _cmu_config.pack_code_string[i + 4];
    config_data[1] = cfg_data.u32_data;
    for (uint8_t i = 0; i < 4; i++)
        cfg_data.u8_data[i] = _cmu_config.pack_code_string[i + 8];
    config_data[2] = cfg_data.u32_data;
    for (uint8_t i = 0; i < 4; i++)
        cfg_data.u8_data[i] = _cmu_config.pack_code_string[i + 12]; 
    config_data[3] = cfg_data.u32_data;
    XMC_FLASH_WriteBlocks(XMC_SECTOR_ADDR + sizeof(uint32_t) * 20, config_data, 1, true); // 写配置数据

    // 开始写入cmu_afe_code_string[16]
    for (uint8_t i = 0; i < 4; i++)
        cfg_data.u8_data[i] = _cmu_config.cmu_afe_code_string[i];
    config_data[0] = cfg_data.u32_data;
    for (uint8_t i = 0; i < 4; i++)
        cfg_data.u8_data[i] = _cmu_config.cmu_afe_code_string[i + 4];
    config_data[1] = cfg_data.u32_data;
    for (uint8_t i = 0; i < 4; i++)
        cfg_data.u8_data[i] = _cmu_config.cmu_afe_code_string[i + 8]; 
    config_data[2] = cfg_data.u32_data;
    for (uint8_t i = 0; i < 4; i++)
        cfg_data.u8_data[i] = _cmu_config.cmu_afe_code_string[i + 12];
    config_data[3] = cfg_data.u32_data;
    XMC_FLASH_WriteBlocks(XMC_SECTOR_ADDR + sizeof(uint32_t) * 24, config_data, 1, true); // 写配置数据
}

/// @brief 从Flash读取配置信息并填充到_cmu_config结构体
/// @param  
static void read_config_file_from_flash(void)
{
    uint32_t cmu_config_buf[4] = {0};
    XMC_FLASH_ReadBlocks(XMC_SECTOR_ADDR, cmu_config_buf, 1);

    u32_union_t cfg_data;
    cfg_data.u32_data = cmu_config_buf[1];
    _cmu_config.cell_type = cfg_data.u8_data[0];
    _cmu_config.cell_serial_count = cfg_data.u8_data[1];
    _cmu_config.pack_capacity = cfg_data.u8_data[2];
    _cmu_config.cmu_hardware_version = cfg_data.u8_data[3];

    /* 读取NTC count */
    cfg_data.u32_data = cmu_config_buf[2];
    _cmu_config.cmu_software_version = cfg_data.u8_data[0]; // 低4bit
    _cmu_config.ntc_count = cfg_data.u8_data[1];

    // 开始读取NTC_code[16]
    XMC_FLASH_ReadBlocks(XMC_SECTOR_ADDR + sizeof(uint32_t) * XMC_FLASH_WORDS_PER_BLOCK * 1, cmu_config_buf, 1);
    cfg_data.u32_data = cmu_config_buf[0];
    for (uint8_t i = 0; i < 4; i++)
        _cmu_config.ntc_code[i] = cfg_data.u8_data[i];
    cfg_data.u32_data = cmu_config_buf[1];
    for (uint8_t i = 0; i < 4; i++)
        _cmu_config.ntc_code[i + 4] = cfg_data.u8_data[i];
    cfg_data.u32_data = cmu_config_buf[2];
    for (uint8_t i = 0; i < 4; i++)
        _cmu_config.ntc_code[i + 8] = cfg_data.u8_data[i];
    cfg_data.u32_data = cmu_config_buf[3];
    for (uint8_t i = 0; i < 4; i++)
        _cmu_config.ntc_code[i + 12] = cfg_data.u8_data[i];


    // 开始读取cell_code_string[32]
    XMC_FLASH_ReadBlocks(XMC_SECTOR_ADDR + sizeof(uint32_t) * XMC_FLASH_WORDS_PER_BLOCK * 2, cmu_config_buf, 1);
    cfg_data.u32_data = cmu_config_buf[0];
    for (uint8_t i = 0; i < 4; i++)
        _cmu_config.cell_code_string[i] = cfg_data.u8_data[i];
    cfg_data.u32_data = cmu_config_buf[1];
    for (uint8_t i = 0; i < 4; i++)
        _cmu_config.cell_code_string[i + 4] = cfg_data.u8_data[i];
    cfg_data.u32_data = cmu_config_buf[2];
    for (uint8_t i = 0; i < 4; i++)
        _cmu_config.cell_code_string[i + 8] = cfg_data.u8_data[i];
    cfg_data.u32_data = cmu_config_buf[3];
    for (uint8_t i = 0; i < 4; i++)
        _cmu_config.cell_code_string[i + 12] = cfg_data.u8_data[i];
    
    XMC_FLASH_ReadBlocks(XMC_SECTOR_ADDR + sizeof(uint32_t) * XMC_FLASH_WORDS_PER_BLOCK * 3, cmu_config_buf, 1);
    cfg_data.u32_data = cmu_config_buf[0];
    for (uint8_t i = 0; i < 4; i++)
        _cmu_config.cell_code_string[i + 16] = cfg_data.u8_data[i];
    cfg_data.u32_data = cmu_config_buf[1];
    for (uint8_t i = 0; i < 4; i++)
        _cmu_config.cell_code_string[i + 20] = cfg_data.u8_data[i];
    cfg_data.u32_data = cmu_config_buf[2];
    for (uint8_t i = 0; i < 4; i++)
        _cmu_config.cell_code_string[i + 24] = cfg_data.u8_data[i];
    cfg_data.u32_data = cmu_config_buf[3];
    for (uint8_t i = 0; i < 4; i++)
        _cmu_config.cell_code_string[i + 28] = cfg_data.u8_data[i]; // 读取cell_code_string[0x20]结束

    // 开始读取cell_source[16]
    XMC_FLASH_ReadBlocks(XMC_SECTOR_ADDR + sizeof(uint32_t) * XMC_FLASH_WORDS_PER_BLOCK * 4, cmu_config_buf, 1);
    cfg_data.u32_data = cmu_config_buf[0];
    for (uint8_t i = 0; i < 4; i++)
        _cmu_config.cell_source[i] = cfg_data.u8_data[i];
    cfg_data.u32_data = cmu_config_buf[1];
    for (uint8_t i = 0; i < 4; i++)
        _cmu_config.cell_source[i + 4] = cfg_data.u8_data[i];
    cfg_data.u32_data = cmu_config_buf[2];
    for (uint8_t i = 0; i < 4; i++)
        _cmu_config.cell_source[i + 8] = cfg_data.u8_data[i];
    cfg_data.u32_data = cmu_config_buf[3];
    for (uint8_t i = 0; i < 4; i++)
        _cmu_config.cell_source[i + 12] = cfg_data.u8_data[i];

    // 开始读取pack_code_string[16]
    XMC_FLASH_ReadBlocks(XMC_SECTOR_ADDR + sizeof(uint32_t) * XMC_FLASH_WORDS_PER_BLOCK * 5, cmu_config_buf, 1);
    cfg_data.u32_data = cmu_config_buf[0];
    for (uint8_t i = 0; i < 4; i++)
        _cmu_config.pack_code_string[i] = cfg_data.u8_data[i];
    cfg_data.u32_data = cmu_config_buf[1];
    for (uint8_t i = 0; i < 4; i++)
        _cmu_config.pack_code_string[i + 4] = cfg_data.u8_data[i];
    cfg_data.u32_data = cmu_config_buf[2];
    for (uint8_t i = 0; i < 4; i++)
        _cmu_config.pack_code_string[i + 8] = cfg_data.u8_data[i];
    cfg_data.u32_data = cmu_config_buf[3];
    for (uint8_t i = 0; i < 4; i++)
        _cmu_config.pack_code_string[i + 12] = cfg_data.u8_data[i];

    // 开始读取cmu_afe_code_string[16]
    XMC_FLASH_ReadBlocks(XMC_SECTOR_ADDR + sizeof(uint32_t) * XMC_FLASH_WORDS_PER_BLOCK * 6, cmu_config_buf, 1);
    cfg_data.u32_data = cmu_config_buf[0];
    for (uint8_t i = 0; i < 4; i++)
        _cmu_config.cmu_afe_code_string[i] = cfg_data.u8_data[i];
    cfg_data.u32_data = cmu_config_buf[1];
    for (uint8_t i = 0; i < 4; i++)
        _cmu_config.cmu_afe_code_string[i + 4] = cfg_data.u8_data[i];
    cfg_data.u32_data = cmu_config_buf[2];
    for (uint8_t i = 0; i < 4; i++)
        _cmu_config.cmu_afe_code_string[i + 8] = cfg_data.u8_data[i];
    cfg_data.u32_data = cmu_config_buf[3];
    for (uint8_t i = 0; i < 4; i++)
        _cmu_config.cmu_afe_code_string[i + 12] = cfg_data.u8_data[i];
}

/// @brief 打印配置信息
/// @param  
static void cmu_config_print(void)
{
    cmu_config_t* p_cfg = get_cmu_config();

    debug_print("Pack info is printed below:\r\n");
    switch (p_cfg->cell_type)
    {
    case Zinc_manganese:
        debug_print("cell type: Zinc manganese\r\n");
        break;
    case Ternary_lithium:
        debug_print("cell type: Ternary lithium\r\n");
        break;
    case Lithium_Iron_Phosphate:
        debug_print("cell type: Lithium Iron Phosphate\r\n");
        break;
    case Lead_acid:
        debug_print("cell type: Lead acid\r\n");
        break;
    case Nickel_metal_hydride:
        debug_print("cell type: Nickel metal hydride\r\n");
        break;
    case Solar:
        debug_print("cell type: Solar\r\n");
        break;
    case Thermoelectric:
        debug_print("cell type: Thermoelectric\r\n");
        break;
    case Nuclear:
        debug_print("cell type: Nuclear\r\n");
        break;
    default:
        debug_print("cell type: unknown\r\n");
        break;
    }
    debug_print("cell code name: %s\r\n", p_cfg->cell_code_string);
    debug_print("pack code name: %s\r\n", p_cfg->pack_code_string);
    debug_print("pack serial count: %d\r\n", p_cfg->cell_serial_count);
    debug_print("pack capacity(Ah): %d\r\n", p_cfg->pack_capacity);
    debug_print("CMU hardware version: %02x, CMU software version: %02x", p_cfg->cmu_hardware_version, p_cfg->cmu_software_version);
    debug_print("CMU AFE chip name: %s\r\n", p_cfg->cmu_afe_code_string);
    debug_print("cell over-voltage limit: %.2f(V)\r\n", VOLTAGE_SCALE * p_cfg->cell_ov_limit);
    debug_print("cell under-voltage limit: %.2f(V)\r\n", VOLTAGE_SCALE * p_cfg->cell_uv_limit);
    debug_print("NTC count: %d, NTC code name:%s\r\n", p_cfg->ntc_count, p_cfg->ntc_code);
    debug_print("Allow auto balance [Y/N]: %c\r\n", p_cfg->allow_auto_balance ? 'Y' : 'N');
    debug_print("Allow balance during measurement [Y/N]: %c\r\n", p_cfg->allow_balance_during_meas ? 'Y' : 'N');
    debug_print("balance start voltage: %.2f(V)\r\n", VOLTAGE_SCALE * p_cfg->balance_start_volt);
    debug_print("balance precision: %.2f(V)\r\n", VOLTAGE_SCALE * p_cfg->balance_precision);
}

void cmu_config_init(void)
{
    uint32_t cmu_config_buf[4] = {0};
    // 对于XMC1404来说，一个word是4个字节，1个block是4个word，对应于16个字节
    XMC_FLASH_ReadBlocks(XMC_SECTOR_ADDR, cmu_config_buf, 1);

    if(cmu_config_buf[0] != CMU_CONFIG_FIXHEAD) // 没有配置信息，写一个默认的CMU状态信息结构体
    {
        cmu_init_flash_config();
        debug_print("first build CMU config file in flash.\r\n");
    }

    else // 有配置信息，从对应位置读取CMU状态信息
    {
        read_config_file_from_flash();
        debug_print("read CMU config file from flash done.\r\n");
    }

    cmu_config_print();
    debug_print("CMU RS485 receive memory pool initialized.\r\n");

#ifdef RX_WITH_LIST
    _cmu_mempool = InitMemoryPool(CMU_RS485_RX_BUFFER_MAX + sizeof(cmu_rx_node_t), CMU_RS485_MEMBLOCK_COUNT_MAX);
    if(!_cmu_mempool)
        debug_print("CMU create mempool failed!\r\n");

    INIT_LIST_HEAD(&rx_node_head.entry); // 初始化接收链表
    rx_node_head.buffer_ptr = NULL;
#endif
}

#ifndef RX_WITH_LIST
uint8_t cmu_catch_command()
{
    return rx_frame_received;
}

void cmu_response_done()
{
    rx_frame_received = 0;
}

#else

/// @brief 获取头部第一个接收节点
/// @return 
cmu_rx_node_t* get_oldest_rx_node()
{
    return list_entry(rx_node_head.entry.next, cmu_rx_node_t, entry);
}

void free_rx_node(cmu_rx_node_t* rx_node)
{
    if(!rx_node)
        return;

    FreeBlock(_cmu_mempool, rx_node);
}

void set_list_insert_flag()
{
    rx_list_allow_insert = 1;
}

void clear_list_insert_flag()
{
    rx_list_allow_insert = 0;
}

#endif

static void cmu_exec_command(cmu_rs485_frame_t* frame)
{
#ifdef RX_WITH_LIST
    uint8_t* rx_buffer = AllocateBlock(_cmu_mempool);
    if(!rx_buffer)
        return;
    
    XMC_UART_CH_DisableEvent(RS485_Node_HW, XMC_UART_CH_EVENT_STANDARD_RECEIVE);
    cmu_rx_node_t* new_rx_node = (cmu_rx_node_t*)rx_buffer; // 分配空间：12字节给 cmu_rx_node_t结构体，剩余32字节给接收buffer
    new_rx_node->buffer_ptr = &rx_buffer[sizeof(cmu_rx_node_t)];

    memcpy(new_rx_node->buffer_ptr, cmu_rx_buffer, CMU_FRAME_NO_DATA_LEN + 2 + rx_frame.data_len); 
    list_add(&new_rx_node->entry , &rx_node_head.entry);

    XMC_UART_CH_EnableEvent(RS485_Node_HW, XMC_UART_CH_EVENT_STANDARD_RECEIVE);
#else
    XMC_UART_CH_DisableEvent(RS485_Node_HW, XMC_UART_CH_EVENT_STANDARD_RECEIVE);
    rx_frame_received = 1;
#endif
}

void cmu_transmit_frame(uint8_t* frame_data, uint16_t frame_len)
{
    rs485_transmit(frame_data, frame_len);
}

void RS485_Node_RECEIVE_EVENT_HANDLER(void)
{
    uint8_t u8_data = XMC_UART_CH_GetReceivedData(RS485_Node_HW);

    if(rx_pos == 0 && u8_data != RS485_FRAME_MAGIC_BYTE1) // 头字节1
    {
        return;
    }

    else if(rx_pos == 1 && u8_data != RS485_FRAME_MAGIC_BYTE2) // 头字节2
    {
        rx_pos = 0;
        return;
    }

    else if(rx_pos == 2) // 发送方id
    {
        if(HOST_ID != u8_data && BMS_ID != u8_data)
        {
            rx_pos = 0;
            return;
        }
        rx_frame.transmitter_id = u8_data;
    }

    else if(rx_pos == 3) // 接收方id
    {
        if(CMU_ID != u8_data)
        {
            rx_pos = 0;
            return;
        }
        rx_frame.receiver_id = u8_data;
    }

    else if(rx_pos == 4) // 命令
    {
        rx_frame.type = u8_data;
    }

    else if(rx_pos == 5) // 数据长度
    {
        rx_frame.data_len = u8_data; 
    }

    else
    {
        if(rx_pos == rx_frame.data_len + 6) // CRC16低字节
        {
            rx_frame.crc = u8_data;
        }
        else if(rx_pos == rx_frame.data_len + 7) // CRC16高字节
        {
            rx_frame.crc <<= 8;
            rx_frame.crc |= u8_data;

            if(rx_frame.crc != CRC16_MODBUS(cmu_rx_buffer, 6 + rx_frame.data_len)) // CRC校验不通过
            {
                rx_pos = 0;
                return;
            }

            // CRC校验通过, rx_frame合法
            rx_pos = 0;
            rx_frame.data = &cmu_rx_buffer[6];
            cmu_exec_command(&rx_frame);
            return;
        }
    }

    cmu_rx_buffer[rx_pos++] = u8_data; // 前面2个字节是固定的"I" "G"，因此没有修改，除此之外，帧内的所有字节被记录在对应的位置上
    if(rx_pos == CMU_RS485_RX_BUFFER_MAX)
        rx_pos = 0;
}


cmu_rs485_frame_t* current_rx_frame(void)
{
	return &rx_frame;
}

cmu_status_t* get_cmu_status(void)
{
    return &_cmu_status;
}

cmu_config_t* get_cmu_config(void)
{
    return &_cmu_config;
}

void cmu_reply(enum cmu_cmd_type cmd_reply)
{
    uint16_t crc16_rslt = 0;
    uint16_t u16_value = 0;

    cmu_reply_buffer[0] = RS485_FRAME_MAGIC_BYTE1;
    cmu_reply_buffer[1] = RS485_FRAME_MAGIC_BYTE2;
    cmu_reply_buffer[2] = CMU_ID; // 发送方ID
    cmu_reply_buffer[3] = rx_frame.transmitter_id; // 发送方作为接收方
    cmu_reply_buffer[4] = (uint8_t)cmd_reply | 0x80; // 最高位为1表示响应

    switch (cmd_reply)
    {
    case Active:
        cmu_reply_buffer[5] = 0;
        crc16_rslt = CRC16_MODBUS(cmu_reply_buffer, 6);
        cmu_reply_buffer[6] = crc16_rslt >> 8;
        cmu_reply_buffer[7] = crc16_rslt & 0xff;

        cmu_transmit_frame(cmu_reply_buffer, 8);
        debug_print("Slave active\r\n");

        break;

    case Read_Cell_Type: // 读取电芯类型
    // 字节49: NTC数量
    // 字节50~71: NTC型号
    // 字节72: 均衡配置，bit0控制是否自动均衡，bit1控制是否允许在测量时开启均衡
    // 字节73~字节74: 均衡开启电压
    // 字节75~字节76: 均衡精度
        cmu_reply_buffer[5] = 1;
        cmu_reply_buffer[6] = _cmu_config.cell_type;

        crc16_rslt = CRC16_MODBUS(cmu_reply_buffer, 7);
        cmu_reply_buffer[7] = crc16_rslt >> 8;
        cmu_reply_buffer[8] = crc16_rslt & 0xff;

        cmu_transmit_frame(cmu_reply_buffer, 9);
        debug_print("Read Cell Type\r\n");
        break;

    case Read_Pack_Config: // BMS主机向CMU从机询问配置，将 _cmu_config 变量返回给BMS主机
        printf("Slave send config\r\n");
        cmu_reply_buffer[5] = sizeof(cmu_config_t);
        memcpy(&cmu_reply_buffer[6], &_cmu_config, sizeof(cmu_config_t)); // 将从机配置信息发送给上位机
        crc16_rslt = CRC16_MODBUS(cmu_reply_buffer, sizeof(cmu_config_t) + 6);

        cmu_reply_buffer[sizeof(cmu_config_t) + 6] = crc16_rslt >> 8;
        cmu_reply_buffer[sizeof(cmu_config_t) + 7] = crc16_rslt & 0xff;

        cmu_transmit_frame(cmu_reply_buffer, sizeof(cmu_config_t) + CMU_FRAME_NO_DATA_LEN + 2);
        break;

    case Read_Cell_Code_String: // 读取电芯型号
        cmu_reply_buffer[5] = strlen(_cmu_config.cell_code_string) + 1;
        memcpy(&(cmu_reply_buffer[6]), _cmu_config.cell_code_string, cmu_reply_buffer[5]);

        crc16_rslt = CRC16_MODBUS(cmu_reply_buffer, 6 + cmu_reply_buffer[5]);
        cmu_reply_buffer[6 + cmu_reply_buffer[5]] = crc16_rslt >> 8;
        cmu_reply_buffer[6 + cmu_reply_buffer[5] + 1] = crc16_rslt & 0xff;

        cmu_transmit_frame(cmu_reply_buffer, cmu_reply_buffer[5] + CMU_FRAME_NO_DATA_LEN + 2);
        break;

    case Read_Pack_Code_String: // 读取电池代号
        cmu_reply_buffer[5] = strlen(_cmu_config.pack_code_string) + 1;
        memcpy(&(cmu_reply_buffer[6]), _cmu_config.pack_code_string, cmu_reply_buffer[5]);

        crc16_rslt = CRC16_MODBUS(cmu_reply_buffer, 6 + cmu_reply_buffer[5]);
        cmu_reply_buffer[6 + cmu_reply_buffer[5]] = crc16_rslt >> 8;
        cmu_reply_buffer[6 + cmu_reply_buffer[5] + 1] = crc16_rslt & 0xff;

        cmu_transmit_frame(cmu_reply_buffer, cmu_reply_buffer[5] + CMU_FRAME_NO_DATA_LEN + 2);
        break;

    case Read_Cell_Serial_Count: // 读取电芯数量串数
        cmu_reply_buffer[5] = 1;
        cmu_reply_buffer[6] = _cmu_config.cell_serial_count;

        crc16_rslt = CRC16_MODBUS(cmu_reply_buffer, 7);
        cmu_reply_buffer[7] = crc16_rslt >> 8;
        cmu_reply_buffer[8] = crc16_rslt & 0xff;

        cmu_transmit_frame(cmu_reply_buffer, 9);
        break;

    case Read_Pack_Capacity: // 读取电池容量
        cmu_reply_buffer[5] = 1;
        cmu_reply_buffer[6] = _cmu_config.pack_capacity;

        crc16_rslt = CRC16_MODBUS(cmu_reply_buffer, 7);
        cmu_reply_buffer[7] = crc16_rslt >> 8;
        cmu_reply_buffer[8] = crc16_rslt & 0xff;

        cmu_transmit_frame(cmu_reply_buffer, 9);
        break;

    case Read_CMU_Version: // 读取 硬件版本[7:4]，软件版本[3:0]
        cmu_reply_buffer[5] = 2;
        cmu_reply_buffer[6] = _cmu_config.cmu_hardware_version;
        cmu_reply_buffer[7] = _cmu_config.cmu_software_version;

        crc16_rslt = CRC16_MODBUS(cmu_reply_buffer, 8);
        cmu_reply_buffer[8] = crc16_rslt >> 8;
        cmu_reply_buffer[9] = crc16_rslt & 0xff;

        cmu_transmit_frame(cmu_reply_buffer, 10);
        break;

    case Read_CMU_AFE_Code_String: // 读取AFE型号
        cmu_reply_buffer[5] = strlen(_cmu_config.cmu_afe_code_string) + 1;
        memcpy(&(cmu_reply_buffer[6]), _cmu_config.cmu_afe_code_string, cmu_reply_buffer[5]);

        crc16_rslt = CRC16_MODBUS(cmu_reply_buffer, 6 + cmu_reply_buffer[5]);
        cmu_reply_buffer[6 + cmu_reply_buffer[5]] = crc16_rslt >> 8;
        cmu_reply_buffer[6 + cmu_reply_buffer[5] + 1] = crc16_rslt & 0xff;

        cmu_transmit_frame(cmu_reply_buffer, 6 + cmu_reply_buffer[5] + 2);
        break;
    
    case Read_NTC_Info: // 读取NTC个数和NTC型号
        cmu_reply_buffer[5] = 1 + strlen(_cmu_config.ntc_code) + 1;
        cmu_reply_buffer[6] = _cmu_config.ntc_count;
        memcpy(&(cmu_reply_buffer[7]), _cmu_config.ntc_code, strlen(_cmu_config.ntc_code) + 1);

        crc16_rslt = CRC16_MODBUS(cmu_reply_buffer, 6 + cmu_reply_buffer[5]);
        cmu_reply_buffer[6 + cmu_reply_buffer[5]] = crc16_rslt >> 8;
        cmu_reply_buffer[6 + cmu_reply_buffer[5] + 1] = crc16_rslt & 0xff;

        cmu_transmit_frame(cmu_reply_buffer, 6 + cmu_reply_buffer[5] + 2);
        break;

    case Read_Pack_State: /* BMS主机或者上位机获取Pack当前状态，包括电芯电压、NTC温度、均衡状态 */
        // 有效载荷37字节，包括26字节电压，8字节温度，3字节均衡
        cmu_reply_buffer[5] = CELL_SERIAL_COUNT * 2 + CMU_NTC_NUM * 2 + 3; 

        /* 填充电芯电压，单位mV */
        for (uint8_t i = 0; i < CELL_SERIAL_COUNT; i++)
        {
            if(_cmu_status.cmu_board_cell_voltage[i] == 0xffff)
                break;
            cmu_reply_buffer[6 + 2 * i] = _cmu_status.cmu_board_cell_voltage[i] >> 8;
            cmu_reply_buffer[6 + 2 * i + 1] = _cmu_status.cmu_board_cell_voltage[i] & 0xff;
        }
        /* 填充NTC温度 */
        for (uint8_t i = 0; i < CMU_NTC_NUM; i++)
        {
            if(_cmu_status.cmu_board_ntc_temp_result[i] == NO_NTC_VALUE)
                break;
            cmu_reply_buffer[6 + CELL_SERIAL_COUNT * 2 + 2 * i] = _cmu_status.cmu_board_ntc_temp_result[i] >> 8;
            cmu_reply_buffer[6 + CELL_SERIAL_COUNT * 2 + 2 * i + 1] = _cmu_status.cmu_board_ntc_temp_result[i] & 0xff;
        }
        /* 填充均衡状态 */
        cmu_reply_buffer[6 + CELL_SERIAL_COUNT * 2 + CMU_NTC_NUM * 2] = _cmu_status.MT9805_DCC >> 16;
        cmu_reply_buffer[6 + CELL_SERIAL_COUNT * 2 + CMU_NTC_NUM * 2 + 1] = _cmu_status.MT9805_DCC >> 8;
        cmu_reply_buffer[6 + CELL_SERIAL_COUNT * 2 + CMU_NTC_NUM * 2 + 2] = _cmu_status.MT9805_DCC & 0xff;

        crc16_rslt = CRC16_MODBUS(cmu_reply_buffer, 6 + CELL_SERIAL_COUNT * 2 + CMU_NTC_NUM * 2 + 3);
                
        cmu_reply_buffer[6 + CELL_SERIAL_COUNT * 2 + CMU_NTC_NUM * 2 + 3] = crc16_rslt >> 8;
        cmu_reply_buffer[6 + CELL_SERIAL_COUNT * 2 + CMU_NTC_NUM * 2 + 4] = crc16_rslt & 0xff;

        cmu_transmit_frame(cmu_reply_buffer, 6 + CELL_SERIAL_COUNT * 2 + CMU_NTC_NUM * 2 + 5);
        break;

    case Read_Balance_State: // 读取均衡状态
        cmu_reply_buffer[5] = 3;
        cmu_reply_buffer[6] = _cmu_status.MT9805_DCC >> 16; // bit 16 ~ bit 27表示了电芯17、18的均衡状态
        cmu_reply_buffer[7] = _cmu_status.MT9805_DCC >> 8; // bit 8 ~ bit 15表示了电芯9~电芯16的均衡状态
        cmu_reply_buffer[8] = _cmu_status.MT9805_DCC; // bit 0 ~ bit 7表示了电芯1~电芯8的均衡状态

        crc16_rslt = CRC16_MODBUS(cmu_reply_buffer, 9);
        cmu_reply_buffer[9] = crc16_rslt >> 8;
        cmu_reply_buffer[10] = crc16_rslt & 0xff;

        cmu_transmit_frame(cmu_reply_buffer, 11);
        break;

    case Read_all_cell_Voltage:
        cmu_reply_buffer[5] = _cmu_config.cell_serial_count * 2; // 数据长度

        for (uint8_t i = 0; i < _cmu_config.cell_serial_count; i++)
        {
            cmu_reply_buffer[2 * i + 6] = _cmu_status.cmu_board_cell_voltage[i] >> 8; // cellx电压，单位mV
            cmu_reply_buffer[2 * i + 7] = _cmu_status.cmu_board_cell_voltage[i] & 0xff; 
        }

        crc16_rslt = CRC16_MODBUS(cmu_reply_buffer, _cmu_config.cell_serial_count * 2 + CMU_FRAME_NO_DATA_LEN);
        cmu_reply_buffer[_cmu_config.cell_serial_count * 2 + CMU_FRAME_NO_DATA_LEN] = crc16_rslt >> 8;
        cmu_reply_buffer[_cmu_config.cell_serial_count * 2 + CMU_FRAME_NO_DATA_LEN + 1] = crc16_rslt & 0xff;

        cmu_transmit_frame(cmu_reply_buffer, _cmu_config.cell_serial_count * 2 + CMU_FRAME_NO_DATA_LEN + 2);
        break;

    case Read_all_gpio_Voltage:
        cmu_reply_buffer[5] = 20; // 9个GPIO ， 1个REF电压，共计20个有效数据字节

        for (uint8_t i = 0; i < 9; i++)
        {
            cmu_reply_buffer[2 * i + 6] = _cmu_status.mt9805_gpio_ref_voltage[i] >> 8; // GPIOx电压，单位mV
            cmu_reply_buffer[2 * i + 7] = _cmu_status.mt9805_gpio_ref_voltage[i] & 0xff;
        }

        cmu_reply_buffer[24] = _cmu_status.mt9805_gpio_ref_voltage[CMU_GPIO_COUNT] >> 8; // REF2电压，单位mV
        cmu_reply_buffer[25] = _cmu_status.mt9805_gpio_ref_voltage[CMU_GPIO_COUNT] & 0xff; 

        crc16_rslt = CRC16_MODBUS(cmu_reply_buffer, 26);
        cmu_reply_buffer[26] = crc16_rslt >> 8;
        cmu_reply_buffer[27] = crc16_rslt & 0xff;

        cmu_transmit_frame(cmu_reply_buffer, 28);
        break;
    
    case Read_all_NTC_Temp:
        cmu_reply_buffer[5] = _cmu_config.ntc_count * 2; // 数据长度ntc_count*2字节

        for (uint8_t i = 0; i < _cmu_config.ntc_count; i++)
        {
            cmu_reply_buffer[2 * i + 6] = _cmu_status.cmu_board_ntc_temp_result[i] >> 8; // NTC温度值
            cmu_reply_buffer[2 * i + 7] = _cmu_status.cmu_board_ntc_temp_result[i] & 0xff; 
        }

        crc16_rslt = CRC16_MODBUS(cmu_reply_buffer, _cmu_config.ntc_count * 2 + 6);
        cmu_reply_buffer[_cmu_config.ntc_count * 2 + 6] = crc16_rslt >> 8;
        cmu_reply_buffer[_cmu_config.ntc_count * 2 + 7] = crc16_rslt & 0xff;

        cmu_transmit_frame(cmu_reply_buffer, _cmu_config.ntc_count * 2 + 8);
        break;

    case Read_cell_OV_UV_status: // 读取PACK中所有电芯的过压欠压状态
        cmu_reply_buffer[5] = 6; // 有效数据是6个字节，前3字节表示过压状态，后3字节表示欠压状态
        cmu_reply_buffer[6] = _cmu_status.LiPo_OV_Status >> 16; // bit 16 ~ bit 17表示了电芯17、18的过压状态
        cmu_reply_buffer[7] = _cmu_status.LiPo_OV_Status >> 8; // bit 8 ~ bit 15表示了电芯9~电芯16的过压状态
        cmu_reply_buffer[8] = _cmu_status.LiPo_OV_Status; // bit 0 ~ bit 7表示了电芯1~电芯8的过压状态
        cmu_reply_buffer[9] = _cmu_status.LiPo_UV_Status >> 16; // bit 16 ~ bit 17表示了电芯17、18的欠压状态
        cmu_reply_buffer[10] = _cmu_status.LiPo_UV_Status >> 8; // bit 8 ~ bit 15表示了电芯9~电芯16的欠压状态
        cmu_reply_buffer[11] = _cmu_status.LiPo_UV_Status; // bit 0 ~ bit 7表示了电芯1~电芯8的欠压状态

        crc16_rslt = CRC16_MODBUS(cmu_reply_buffer, 12);
        cmu_reply_buffer[12] = crc16_rslt >> 8;
        cmu_reply_buffer[13] = crc16_rslt & 0xff;

        cmu_transmit_frame(cmu_reply_buffer, 14);
        break;

    case Read_Pack_Voltage: // 读取PACK总压
        cmu_reply_buffer[5] = 2; // uint16_t 总压
        u16_value = _cmu_status.pack_volt;
        cmu_reply_buffer[6] = u16_value >> 8; // 单位mV
        cmu_reply_buffer[7] = u16_value & 0xff;

        crc16_rslt = CRC16_MODBUS(cmu_reply_buffer, 8);
        cmu_reply_buffer[8] = crc16_rslt >> 8;
        cmu_reply_buffer[9] = crc16_rslt & 0xff;

        cmu_transmit_frame(cmu_reply_buffer, 10);
        break;

    case Read_ChipTEMP: // 读取AFE芯片温度
        cmu_reply_buffer[5] = 1; // uint8_t 温度
        u16_value = _cmu_status.chip_temp;
        cmu_reply_buffer[6] = u16_value; // 单位摄氏度

        crc16_rslt = CRC16_MODBUS(cmu_reply_buffer, 7);
        cmu_reply_buffer[7] = crc16_rslt >> 8;
        cmu_reply_buffer[8] = crc16_rslt & 0xff;

        cmu_transmit_frame(cmu_reply_buffer, 9);
        break;

    case Open_circuit_inspection:
        cmu_reply_buffer[5] = 3; // 有效数据是3个字节，bit表示对应channel是否断线
        cmu_reply_buffer[6] = _cmu_status.open_wire >> 16; // bit 16 ~ bit 17表示了电芯17、18的负极连线状态，bit18表示总正的连线状态
        cmu_reply_buffer[7] = _cmu_status.open_wire >> 8; // bit 8 ~ bit 15表示了电芯9~电芯16的负极连线状态
        cmu_reply_buffer[8] = _cmu_status.open_wire; // bit 0 ~ bit 7表示了电芯1~电芯8的负极连线状态

        crc16_rslt = CRC16_MODBUS(cmu_reply_buffer, 9);
        cmu_reply_buffer[9] = crc16_rslt >> 8;
        cmu_reply_buffer[10] = crc16_rslt & 0xff;

        cmu_transmit_frame(cmu_reply_buffer, 11);
        break;

    default:
        break;
    }

#ifndef RX_WITH_LIST
    XMC_UART_CH_EnableEvent(RS485_Node_HW, XMC_UART_CH_EVENT_STANDARD_RECEIVE);
#endif
}

