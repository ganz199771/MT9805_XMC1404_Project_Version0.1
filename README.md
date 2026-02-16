# 工程说明

基于MT9805这款18通道AFE芯片，以及XMC1404这款MCU实现BMS从机

## 硬件
见Hardware文件夹，主要包含AFE电压监测电路、AFE被动均衡电路、NTC测温电路、MCU隔离通信电路
支持1路隔离CAN通信、支持1路隔离RS485通信


## 软件运行流程
1、BMS从机对使用到的外设进行初始化；
2、BMS从机XMC1404通过SPI总线初始化AFE芯片MT9805；
3、初始化BMS从机配置，分配接收缓存；
4、进入while循环，处理来自BMS主机的命令，每隔100ms执行一次后台任务，读取出电芯电压、NTC温度


## CAN应用层协议
暂未实现

## RS485应用层协议
自定义如下：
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


## 使用方式

### 基于XMC1404
1、clone到指定目录，例如D:/code/bms_slave
2、通过modustoolbox生成的mtb_shared文件夹，将其拷贝到D:/code/
3、修改.vscode/settings.json所有关于编译器的路径，替换为自己的编译器路径
4、在vscode中下载modustoolbox插件，在application页面编译、烧录

### 不基于XMC1404
1、clone到指定目录，例如D:/code/bms_slave
2、根据自己的芯片驱动库，修改XMC1404相关的所有宏定义、中断、函数
