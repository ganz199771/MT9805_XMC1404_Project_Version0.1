#include "app.h"
#include "string.h"
#include "stdint.h"
#include "mt_9805.h"
#include "bms_printf.h"

#include "stdio.h"

#include "cmu_rs485.h"
#include "cmu_frame.h"
#include "cmu_ntc.h"
#include "mempool.h"

#include "cycfg_peripherals.h"
#include "cycfg_pins.h"
#include "cmu_CANOpen_slave.h"
#include "xmc_gpio.h"
#include "cmu_ntc.h"

#define ABS(x) ((x) > 0 ? (x) : -(x))
#define MAX(a, b) (a > b ? a : b)

#define MT9805_Open_Balance_Channel MT9805_Set_DCC

static uint8_t heat_until_temp = 0;

static void mt9805_update_cell_voltage();
static void mt9805_update_aux_register();
static void mt9805_update_status();
static void mt9805_update_open_wire_status();


/// @brief 打印电池电压
static void process_read_cell_voltage()
{
#ifdef __DEBUG
	cmu_status_t* status = get_cmu_status();
	cmu_config_t* _cmu_cfg = get_cmu_config();

	debug_print("Pack cell voltage shows below:\r\n");
	for (uint8_t i = 0; i < _cmu_cfg->cell_serial_count; i++)
		debug_print("cell %d voltage(V): %.2f\r\n", i + 1, VOLTAGE_SCALE * status->cmu_board_cell_voltage[i]);
#endif
}

/// @brief 打印GPIO电压，打印VREF电压值
static void process_read_GPIO_REF_voltage()
{
#ifdef __DEBUG
	cmu_status_t* status = get_cmu_status();
	for (uint8_t i = 0; i < CMU_GPIO_COUNT; i++)
	{
		debug_print("GPIO %d voltage is: %.2fV\r\n", i + 1, VOLTAGE_SCALE * status->mt9805_gpio_ref_voltage[i]);
	}
	debug_print("VREF2 voltage is: %.2fV\r\n", VOLTAGE_SCALE * status->mt9805_gpio_ref_voltage[CMU_GPIO_COUNT]);
#endif
}

/// @brief 打印NTC温度值
static void process_read_ntc_temp()
{
#ifdef __DEBUG
	// 根据GPIO口电压值计算得到NTC所处的温度
	cmu_status_t* _cmu_status = get_cmu_status();

	debug_print("NTC result shows below:\r\n");
	for (uint8_t i = 0; i < CMU_NTC_NUM; i++)
	{
		if(_cmu_status->cmu_board_ntc_temp_result[i] != NO_NTC_VALUE)
			debug_print("NTC %d tempreture is %.2f (℃)\r\n", i + 1, _cmu_status->cmu_board_ntc_temp_result[i] / TEMP_SCALE - ZERO_CELSIUS_KELVIN);
		else
			debug_print("NTC %d is not connected\r\n", i + 1);
	}
#endif
}

/// @brief 打印均衡状态
static void process_read_balance_state()
{
#ifdef __DEBUG
	cmu_status_t* status = get_cmu_status();

	debug_print("Read balance state shows below:\r\n");
	cmu_config_t* _cmu_cfg = get_cmu_config();
	for (uint8_t i = 0; i < _cmu_cfg->cell_serial_count; i++)
	{
		debug_print("Cell %d balance state [ON/OFF]: %s\r\n", i + 1, (status->MT9805_DCC & 0x01 << i) ? "ON" : "OFF");
	}
#endif
}

/// @brief 打印电池总压
static void process_read_pack_voltage()
{
#ifdef __DEBUG
	cmu_status_t* status = get_cmu_status();
	debug_print("Pack voltage is %d(mV)\r\n", status->pack_volt);
#endif
}

/// @brief 打印AFE芯片内部温度
static void process_read_chip_temp()
{
#ifdef __DEBUG
	cmu_status_t* status = get_cmu_status();
	debug_print("MT9805 chip temp is %d(℃)\r\n", status->chip_temp);
#endif
}

/// @brief 打印电芯连线状态
static void process_read_open_wire_status()
{
#ifdef __DEBUG
	cmu_status_t* status = get_cmu_status();
	cmu_config_t* config = get_cmu_config();

	debug_print("Pack cell open wire result is:\r\n");
	uint32_t flag = 0x01;
	for (uint8_t i = 0; i < config->cell_serial_count; i++)
	{
		if(status->open_wire & 0x01)
			debug_print("cell %d is open wire\r\n", i + 1);
		flag <<= 1;
	}
#endif
}


// 强制开启/关闭某些均衡通道
static void process_control_balance_channel(uint8_t* rx_data)
{
	/* BMS主机传来3个字节，字节1控制电芯1~8均衡通道，字节2控制电芯9~16均衡通道，字节3控制电芯17~18均衡通道 */
	uint32_t shift = 0x01;
	uint8_t pos = 0;

	cmu_config_t* p_cmu_cfg = get_cmu_config();

	/* 电芯1~13 */
	for (uint8_t i = 0; i < p_cmu_cfg->cell_serial_count; i++)
	{
		if(rx_data[0] & shift)
			MT9805_Open_Balance_Channel(0, SW_S1 + pos);
		else
			MT9805_Close_Balance_Channel(0, SW_S1 + pos);

		shift <<= 1;
		pos += 1;
	}
	
	/* 写入到MT9805内部配置寄存器 */
	MT9805_Awake(isochipSize);
	MT9805_Config_Register_A_Write(isochipSize);
	MT9805_Config_Register_B_Write(isochipSize);
}

/// @brief 读取电芯电压
/// @param  
static void mt9805_update_cell_voltage(void)
{
	MT9805_Awake(isochipSize);
	MT9805_Clear_Collecting_registers(Voltage_Register);
	MT9805_CmdOption(ADCV, CMD_BITS_MD_27K_14K, 0, CMD_BITS_ST_1, CMD_BITS_DCP_0, CMD_BITS_CH_ALL); // 使用ADCV命令读取电芯电压
	XMC_Delay(7);

	MT9805_Awake(isochipSize);
	MT9805_Read_VolReg(isochipSize, ADREG_A_Group);
	MT9805_Read_VolReg(isochipSize, ADREG_B_Group);
	MT9805_Read_VolReg(isochipSize, ADREG_C_Group);
	MT9805_Read_VolReg(isochipSize, ADREG_D_Group);
	MT9805_Read_VolReg(isochipSize, ADREG_E_Group);
	MT9805_Read_VolReg(isochipSize, ADREG_F_Group);

	cmu_status_t* _cmu_status = get_cmu_status();
	for (uint8_t i = 0; i < CELL_SERIAL_COUNT; i++)
	{
		if(MT9805DataBase[0].VoltageData[i] != CMU_INVALID_VOLTAGE)
			_cmu_status->cmu_board_cell_voltage[i] = MT9805DataBase[0].VoltageData[i] / 10; /* MT9805单位100uV，此处转为mV */
	}
}


/// @brief 执行CMU连到电芯是否断线检查操作
/// @param rx_frame 
static void mt9805_update_open_wire_status()
{
	uint8_t cell = 0;

	// 根据数据手册介绍：
	// 可以使用以下简单算法来检查19个C引脚是否有开路：  
	//1. 设置PUP = 1, 至少两次运行18串电池命令ADOW。最后使用ADCV读取电池1至18的电池电压一次,并将其存储在数组CELLPU(n)中。  
	//2. 设置PUP = 0，至少两次运行18串电池命令ADOW。最后使用ADCV读取电池1至18的电池电压一次，并将其存储在数组CELLPD(n)中。  
	//3. 对于电池2至18，求步骤1和步骤2中进行的上拉和下拉测量结果之差：CELL∆(n) = CELLPU(n) – CELLPD(n)。  
	//4. 对于从1到17的所有n值：如果CELL∆(n) >1000 mV，则C(n+1)开路。如果CELLPU(1) = 0.0000，则C(0)开路。如果CELLPD(18) = 0.0000，则C(18)开路。 
	MT9805_Awake(isochipSize);
	MT9805_CmdOption(ADOW, ADCOPT_MD_MAPPER[ADCOPT_MD_7KHZ][1], CMD_BITS_PUP_1, 0, CMD_BITS_DCP_0, CMD_BITS_CH_ALL);
	XMC_Delay(5);

	MT9805_Awake(isochipSize);
	MT9805_CmdOption(ADOW, ADCOPT_MD_MAPPER[ADCOPT_MD_7KHZ][1], CMD_BITS_PUP_1, 0, CMD_BITS_DCP_0, CMD_BITS_CH_ALL);
	XMC_Delay(5);

	MT9805_Awake(isochipSize);
	MT9805_CmdOption(ADOW, ADCOPT_MD_MAPPER[ADCOPT_MD_7KHZ][1], CMD_BITS_PUP_1, 0, CMD_BITS_DCP_0, CMD_BITS_CH_ALL);
	XMC_Delay(5);

	MT9805_Awake(isochipSize);
	MT9805_CmdOption(ADOW, ADCOPT_MD_MAPPER[ADCOPT_MD_7KHZ][1], CMD_BITS_PUP_1, 0, CMD_BITS_DCP_0, CMD_BITS_CH_ALL);
	XMC_Delay(5);

	MT9805_Awake(isochipSize);
	MT9805_CmdOption(ADOW, ADCOPT_MD_MAPPER[ADCOPT_MD_7KHZ][1], CMD_BITS_PUP_1, 0, CMD_BITS_DCP_0, CMD_BITS_CH_ALL);
	XMC_Delay(5);

	MT9805_Awake(isochipSize);
	MT9805_CmdOption(ADOW, ADCOPT_MD_MAPPER[ADCOPT_MD_7KHZ][1], CMD_BITS_PUP_1, 0, CMD_BITS_DCP_0, CMD_BITS_CH_ALL);
	XMC_Delay(5);

	MT9805_Awake(isochipSize);
	MT9805_CmdOption(ADOW, ADCOPT_MD_MAPPER[ADCOPT_MD_7KHZ][1], CMD_BITS_PUP_1, 0, CMD_BITS_DCP_0, CMD_BITS_CH_ALL);
	XMC_Delay(5);

	MT9805_Awake(isochipSize);
	MT9805_CmdOption(ADOW, ADCOPT_MD_MAPPER[ADCOPT_MD_7KHZ][1], CMD_BITS_PUP_1, 0, CMD_BITS_DCP_0, CMD_BITS_CH_ALL);
	XMC_Delay(5);

	MT9805_Awake(isochipSize);
	MT9805_CmdOption(ADOW, ADCOPT_MD_MAPPER[ADCOPT_MD_7KHZ][1], CMD_BITS_PUP_1, 0, CMD_BITS_DCP_0, CMD_BITS_CH_ALL);
	XMC_Delay(5);

	MT9805_Awake(isochipSize);
	MT9805_CmdOption(ADOW, ADCOPT_MD_MAPPER[ADCOPT_MD_7KHZ][1], CMD_BITS_PUP_1, 0, CMD_BITS_DCP_0, CMD_BITS_CH_ALL);
	XMC_Delay(5);

	MT9805_Awake(isochipSize);
	MT9805_CmdOption(ADCV, ADCOPT_MD_MAPPER[ADCOPT_MD_7KHZ][1], 0, 0, CMD_BITS_DCP_0, CMD_BITS_CH_ALL);
	XMC_Delay(5);

	MT9805_Awake(isochipSize);
	MT9805_Read_VolReg(isochipSize, ADREG_A_Group);
	MT9805_Read_VolReg(isochipSize, ADREG_B_Group);
	MT9805_Read_VolReg(isochipSize, ADREG_C_Group);
	MT9805_Read_VolReg(isochipSize, ADREG_D_Group);
	MT9805_Read_VolReg(isochipSize, ADREG_E_Group);
	MT9805_Read_VolReg(isochipSize, ADREG_F_Group);
	for (cell = 0; cell < 18; cell++)
	{
		MT9805DataBase[0].CellPup1[cell] = MT9805DataBase[0].VoltageData[cell];
	}

	/***********PUP=0**********/
	MT9805_Awake(isochipSize);
	MT9805_CmdOption(ADOW, ADCOPT_MD_MAPPER[ADCOPT_MD_7KHZ][1], CMD_BITS_PUP_0, 0, CMD_BITS_DCP_0, CMD_BITS_CH_ALL);
	XMC_Delay(5);

	MT9805_Awake(isochipSize);
	MT9805_CmdOption(ADCV, ADCOPT_MD_MAPPER[ADCOPT_MD_7KHZ][1], 0, 0, CMD_BITS_DCP_0, CMD_BITS_CH_ALL);
	XMC_Delay(5);

	MT9805_Awake(isochipSize);
	MT9805_Read_VolReg(isochipSize, ADREG_A_Group);
	MT9805_Read_VolReg(isochipSize, ADREG_B_Group);
	MT9805_Read_VolReg(isochipSize, ADREG_C_Group);
	MT9805_Read_VolReg(isochipSize, ADREG_D_Group);
	MT9805_Read_VolReg(isochipSize, ADREG_E_Group);
	MT9805_Read_VolReg(isochipSize, ADREG_F_Group);
	for (cell = 0; cell < 18; cell++)
	{
		MT9805DataBase[0].CellPup0[cell] = MT9805DataBase[0].VoltageData[cell];
	}

	MT9805_OwCheck_A_D(18, &MT9805DataBase[0].CellPup1[0], &MT9805DataBase[0].CellPup0[0], &MT9805DataBase[0].owChekRlt);
	cmu_status_t* status = get_cmu_status();
	status->open_wire = 0; // 复位标志
	for (cell = 0; cell < 19; cell++)
	{
		status->open_wire |= (MT9805DataBase[0].owChekRlt & (0x00000001 << cell)); // open_wire对应bit为1表示连线开路
	}
}

/// @brief 更新NTC温度值，以及过压欠压标志位，以及其它在MT9805的aux reg上的内容
static void mt9805_update_aux_register()
{
	// GPIO1 --- NTC1, GPIO2 --- NTC2, GPIO3 --- NTC3, GPIO4 --- NTC4
	MT9805_Awake(isochipSize);
	MT9805_Clear_Collecting_registers(Temperature_Register); // 清除温度数据
	XMC_Delay(2);

	MT9805_Awake(isochipSize);
	MT9805_CmdOption(ADAX, CMD_BITS_MD_7K_3K, 0, 0, 0, CMD_BITS_CHG_1to9_2ndREF);
	XMC_Delay(20);
	MT9805_Awake(isochipSize);
	MT9805_Read_AuxReg(isochipSize, AUXREG_A_Group); // 读取GPIO1,2,3电压
	MT9805_Read_AuxReg(isochipSize, AUXREG_B_Group); // 读取GPIO4电压
	MT9805_Read_AuxReg(isochipSize, AUXREG_C_Group); // 读取GPIO6电压
	MT9805_Read_AuxReg(isochipSize, AUXREG_D_Group); // 读取 OV/UV 13~18
	
	cmu_status_t* _cmu_status = get_cmu_status();

	for (uint8_t i = 0; i < CMU_GPIO_COUNT; i++)
	{
		_cmu_status->mt9805_gpio_ref_voltage[i] = MT9805DataBase[0].GPIO_Voltage[i] / 10; // MT9805单位100uV，转成mV
	}
	_cmu_status->mt9805_gpio_ref_voltage[CMU_GPIO_COUNT] = MT9805DataBase[0].REF / 10; // MT9805单位100uV，转成mV

	uint16_t mt9805_gpiox_adc_val[4];
	uint16_t mt9805_3v3_ref_adc_val;
	mt9805_gpiox_adc_val[0] = (MT9805DataBase[0].GPIO_Voltage[MT9805_GPIO_1]); // 测量NTC的电压值
	mt9805_gpiox_adc_val[1] = (MT9805DataBase[0].GPIO_Voltage[MT9805_GPIO_2]);
	mt9805_gpiox_adc_val[2] = (MT9805DataBase[0].GPIO_Voltage[MT9805_GPIO_3]); 
	mt9805_gpiox_adc_val[3] = (MT9805DataBase[0].GPIO_Voltage[MT9805_GPIO_4]); 
	mt9805_3v3_ref_adc_val = (MT9805DataBase[0].GPIO_Voltage[MT9805_GPIO_6]); // 测量3V3供电电压的ADC值
	
	for (uint8_t i = 0; i < NTC_COUNT; i++)
	{
		// 当NTC没有接，会使得NTC位置电压接近上拉电压3.3V
		if((mt9805_gpiox_adc_val[i] > mt9805_3v3_ref_adc_val - 300) && (mt9805_gpiox_adc_val[i] < mt9805_3v3_ref_adc_val + 300))
			_cmu_status->cmu_board_ntc_temp_result[i] = NO_NTC_VALUE;
		// 如果ADC转换正常，MT9805内部REF2电压应该在2.980V~3.020V
		else if(MT9805DataBase[0].REF / 10 < MT9805_REF2_VOLT_MIN || MT9805DataBase[0].REF / 10 > MT9805_REF2_VOLT_MAX) 
			_cmu_status->cmu_board_ntc_temp_result[i] = NO_NTC_VALUE;
		else // 正常情况，接了NTC
		{
			float ntc_res = R_VALUE / (1.0f * mt9805_3v3_ref_adc_val / mt9805_gpiox_adc_val[i] - 1); // 单位KΩ
			_cmu_status->cmu_board_ntc_temp_result[i] = NTC_res_calc_temp(ntc_res); // 更新NTC温度
		}
	}

	_cmu_status->LiPo_OV_Status = 0;
	_cmu_status->LiPo_UV_Status = 0;
}

/// @brief 更新状态
static void mt9805_update_status()
{
	MT9805_Awake(isochipSize);
	MT9805_Clear_Collecting_registers(Status_Register); // 清除状态数据
	XMC_Delay(1);

	MT9805_Awake(isochipSize);
	MT9805_CmdOption(ADSTAT, CMD_BITS_MD_27K_14K, 0, CMD_BITS_ST_1, 0, CMD_BITS_CHST_SC_ITMP_VA_VD);
	XMC_Delay(7);

	cmu_status_t* _cmu_status = get_cmu_status();

	MT9805_Read_StaReg(isochipSize, STAREG_A_Group);
	_cmu_status->pack_volt = VOLTAGE_SCALE * MT9805DataBase[0].SOC * SOC_SCALE * VOLT_TO_MVOLT_SCALE; //更新总压
	_cmu_status->chip_temp = VOLTAGE_SCALE * MT9805DataBase[0].ITMP / ITEMP_SCALE - ZERO_CELSIUS_KELVIN; // 更新芯片温度

	MT9805_Read_StaReg(isochipSize, STAREG_B_Group); // OVUV1~12
	_cmu_status->LiPo_OV_Status = MT9805DataBase[0].CxOV;
	_cmu_status->LiPo_UV_Status = MT9805DataBase[0].CxUV;

	MT9805_Awake(isochipSize);
	MT9805_Config_Register_A_Read(isochipSize);
}


/// @brief CANOpen 更新TPDO数据
/// @param  
void canopen_update_TPDO_mapping_data(void)
{
	cmu_status_t* cmu_status = get_cmu_status();
	static uint8_t times = 0;

	// 更新电压数据
	cmu_config_t* global_cfg = get_cmu_config();
	for (uint8_t i = 0; i < global_cfg->cell_serial_count; i++)
	{
		CANOpen_CMU_All_Cell_Voltage[i] = MT9805DataBase[0].VoltageData[i];
	}
	
	// 更新NTC数据
	for (uint8_t i = 0; i < CMU_NTC_NUM; i++)
	{
		CANOpen_CMU_NTC_Temp[i] = cmu_status->cmu_board_ntc_temp_result[i];
	}

	// 更新断线状态数据
	if(times >= 10)
	{
		CANOpen_CMU_OpenCircuitInspection[0] = cmu_status->open_wire & 0xff; // bit 0 ~ bit 7表示了电芯1~电芯8的断线状态
		CANOpen_CMU_OpenCircuitInspection[1] = cmu_status->open_wire >> 8; // bit 8 ~ bit 15表示了电芯9~电芯16的断线状态
		CANOpen_CMU_OpenCircuitInspection[2] = cmu_status->open_wire >> 16; // bit 16 ~ bit 17表示了电芯17~电芯18的断线状态

		// 耗时操作，1s进行一次
		times = 0;
	}
	
	// 更新电芯过压、欠压状态数据
	CANOpen_CMU_OV_Status[0] = cmu_status->LiPo_OV_Status & 0xff; // bit 0 ~ bit 7表示了电芯1~电芯8的过压状态
	CANOpen_CMU_OV_Status[1] = cmu_status->LiPo_OV_Status >> 8; // bit 8 ~ bit 15表示了电芯9~电芯16的过压状态
	CANOpen_CMU_OV_Status[2] = cmu_status->LiPo_OV_Status >> 16; // bit 16 ~ bit 17表示了电芯17、18的过压状态
	CANOpen_CMU_UV_Status[0] = cmu_status->LiPo_UV_Status & 0xff; // bit 0 ~ bit 7表示了电芯1~电芯8的欠压状态
	CANOpen_CMU_UV_Status[1] = cmu_status->LiPo_UV_Status >> 8; // bit 8 ~ bit 15表示了电芯9~电芯16的欠压状态
	CANOpen_CMU_UV_Status[2] = cmu_status->LiPo_UV_Status >> 16; // bit 16 ~ bit 17表示了电芯17、18的欠压状态

	// 更新均衡通道状态信息
	CANOpen_CMU_DCC[0] = cmu_status->MT9805_DCC & 0xff; // bit 0 ~ bit 7表示了电芯1~电芯8的均衡状态
	CANOpen_CMU_DCC[1] = cmu_status->MT9805_DCC >> 8; // bit 8 ~ bit 15表示了电芯9~电芯16的均衡状态
	CANOpen_CMU_DCC[2] = cmu_status->MT9805_DCC >> 16; // bit 16 ~ bit 17表示了电芯17~电芯18的均衡状态

	times++;
}

void pack_show_basic_info(void)
{
	process_read_cell_voltage();
	process_read_ntc_temp();
	process_read_balance_state();
}


/// @brief 控制风扇避免过热
void cmu_board_prevent_overheat()
{	
	// 遍历所有的NTC温度值
	float ntc_temp_celsius = 0;
	cmu_status_t* cmu_status = get_cmu_status();

	for (uint8_t i = 0; i < CMU_NTC_NUM; i++)
	{
		ntc_temp_celsius = cmu_status->cmu_board_ntc_temp_result[i];
		ntc_temp_celsius /= TEMP_SCALE;
		ntc_temp_celsius -= ZERO_CELSIUS_KELVIN;
		if(ntc_temp_celsius > CMU_FAN_START_TEMP)
		{
			debug_print("Pack NTC temp is %.2f > %.2f, start FAN\r\n", ntc_temp_celsius, CMU_FAN_START_TEMP);
			XMC_GPIO_SetOutputHigh(Fan_Control_Pin_PORT, Fan_Control_Pin_PIN);
			break;
		}
	}
}

/// @brief 控制加热垫来加热电芯使之升温
static void cmu_board_heat_cell()
{
	// 遍历所有的NTC温度值
	float ntc_temp_celsius = 0;
	float ntc_temp_celsius_min = 100;

	cmu_status_t* cmu_status = get_cmu_status();

	/* 最低的NTC温度 */
	for (uint8_t i = 0; i < CMU_NTC_NUM; i++)
	{
		ntc_temp_celsius = cmu_status->cmu_board_ntc_temp_result[i];
		ntc_temp_celsius /= TEMP_SCALE;
		ntc_temp_celsius -= ZERO_CELSIUS_KELVIN;

		if(ntc_temp_celsius_min < ntc_temp_celsius)
			ntc_temp_celsius_min = ntc_temp_celsius;
	}

	/* 当最低NTC温度达到要求，关闭加热片 */
	if(ntc_temp_celsius_min > heat_until_temp)
		XMC_GPIO_SetOutputLow(Heat_Control_Pin_PORT, Heat_Control_Pin_PIN);
}

/// @brief 加热电芯，直到电芯温度达到 heat_until_temp ℃
/// @param heat_until
static void cmu_board_start_heat(uint8_t heat_until)
{
	heat_until_temp = heat_until;
	XMC_GPIO_SetOutputHigh(Heat_Control_Pin_PORT, Heat_Control_Pin_PIN); /* 开始加热 */
}


/// @brief MT9805后台工作
/// @param  
void mt9805_background_work(void)
{
	static uint8_t s_call_times = 0;

	mt9805_update_cell_voltage(); // 更新电芯电压值
	mt9805_update_aux_register(); // 更新NTC温度（主要），以及过压欠压（部分，次要）
	mt9805_update_status(); // 更新过压欠压（部分），更新均衡标志

	cmu_board_prevent_overheat(); /* 当电芯温度比较高，CMU连接的风扇开启进行降温 */
	cmu_board_heat_cell(); /* 当电芯温度比较低，CMU连接的加热膜开启升温 */

#if CMU_USE_CANOPEN
    canopen_update_TPDO_mapping_data();
#endif
	s_call_times++;
	if(s_call_times == 0x10)
	{
		mt9805_update_open_wire_status();
		s_call_times = 0;
	}
}

/***********************************************************************************************
 *
 * //@brief   updata_MT9805_data MT9805
 * //@param    none
 * //@return   none
 *
 ************************************************************************************************/
void process_command(void)
{
#ifndef RX_WITH_LIST
	if(cmu_catch_command() == 0)
		return;

	cmu_rs485_frame_t* rx_cmd_frame = current_rx_frame();
	uint8_t cmd_type = rx_cmd_frame->type; 
	uint8_t* data = rx_cmd_frame->data;
#else
	cmu_rx_node_t* rx_node = get_oldest_rx_node();
	if(!rx_node || (rx_node->buffer_ptr == NULL))
		return;

	uint8_t cmd_type = rx_node->buffer_ptr[4];
	uint8_t data_len = rx_node->buffer_ptr[5]; /* 载荷长度 */
	uint8_t* data = &rx_node->buffer_ptr[6];
#endif
	
	switch (cmd_type)
	{
	case Active:
	case Read_Pack_Config:
	case Read_Cell_Type:
	case Read_Cell_Code_String:
	case Read_Pack_Code_String:
	case Read_Cell_Serial_Count:
	case Read_Pack_Capacity:
	case Read_CMU_Version:
	case Read_CMU_AFE_Code_String:
	case Read_Cell_OV_UV_Limit:
	case Read_NTC_Info:
	case Read_Balance_Config:
		cmu_reply(cmd_type);
		break;

	case Read_Pack_State: /* 读取PACK状态 */
		process_read_cell_voltage(); /* 更新电芯电压 */
		process_read_balance_state(); /* 更新均衡状态 */
		process_read_ntc_temp(); /* 更新NTC温度 */
		cmu_reply(Read_Pack_State);
		break;

	case Read_Balance_State:
		process_read_balance_state();
		cmu_reply(Read_Balance_State);
		break;

	case Read_all_cell_Voltage:
		process_read_cell_voltage();
		cmu_reply(Read_all_cell_Voltage); // 发送有效数据 MT9805DataBase[0].VoltageData[x] 
		break;

	case Read_all_gpio_Voltage:
		process_read_GPIO_REF_voltage();
		cmu_reply(Read_all_gpio_Voltage); // 发送有效数据：GPIO引脚电压或者参考电压
		break;

	case Read_all_NTC_Temp:
		process_read_ntc_temp();
		cmu_reply(Read_all_NTC_Temp);
		break;

	case Read_cell_OV_UV_status:
		cmu_reply(Read_cell_OV_UV_status);
		break;

	case Read_Pack_Voltage:
		process_read_pack_voltage();
		cmu_reply(Read_Pack_Voltage);
		break;

	case Read_ChipTEMP:
		process_read_chip_temp();
		cmu_reply(Read_ChipTEMP);
		break;

	case Open_circuit_inspection:
		process_read_open_wire_status();
		cmu_reply(Open_circuit_inspection);
		break;
	
	case Control_Balance:
		if(data_len == 3) /* 3个字节控制最多24个电芯均衡通道，MT9805最大支持18串，实际只接了13串 */
			process_control_balance_channel(data);
		break;

	case Heat_Pack: /* 启动加热功能 */
		cmu_board_start_heat(data[0]);
		break;

	default:
		break;
	}

#ifndef RX_WITH_LIST
	cmu_response_done();
#else
	list_del(&rx_node->entry); // 删除节点
	rx_node->buffer_ptr = NULL;
	free_rx_node(rx_node);
#endif
}