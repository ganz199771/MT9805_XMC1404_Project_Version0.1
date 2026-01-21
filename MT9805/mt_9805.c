
#include "mt_9805.h"
#include <stdio.h>
#include "string.h"
#include "cmu_spi.h"
#include "xmc_common.h"
#include "cmu_frame.h"

uint8_t isochipSize = 1;

MT9805DataPackageTypeDef MT9805DataBase[MAX_MT9805_CHIP_SIZE];
MT9805DATAERRORFLAG MT9805DataErrorFlag[MAX_MT9805_CHIP_SIZE] = {0};

const uint16_t MT9805_CRC15_POLY = 0x4599;
const uint16_t PEC_Table[256] = {0x0, 0xc599, 0xceab, 0xb32, 0xd8cf, 0x1d56, 0x1664,
									   0xd3fd, 0xf407, 0x319e, 0x3aac, 0xff35, 0x2cc8, 0xe951,
									   0xe263, 0x27fa, 0xad97, 0x680e, 0x633c, 0xa6a5, 0x7558,
									   0xb0c1, 0xbbf3, 0x7e6a, 0x5990, 0x9c09, 0x973b, 0x52a2,
									   0x815f, 0x44c6, 0x4ff4, 0x8a6d, 0x5b2e, 0x9eb7, 0x9585,
									   0x501c, 0x83e1, 0x4678, 0x4d4a, 0x88d3, 0xaf29, 0x6ab0,
									   0x6182, 0xa41b, 0x77e6, 0xb27f, 0xb94d, 0x7cd4, 0xf6b9,
									   0x3320, 0x3812, 0xfd8b, 0x2e76, 0xebef, 0xe0dd, 0x2544,
									   0x2be, 0xc727, 0xcc15, 0x98c, 0xda71, 0x1fe8, 0x14da,
									   0xd143, 0xf3c5, 0x365c, 0x3d6e, 0xf8f7, 0x2b0a, 0xee93,
									   0xe5a1, 0x2038, 0x7c2, 0xc25b, 0xc969, 0xcf0, 0xdf0d, 0x1a94,
									   0x11a6, 0xd43f, 0x5e52, 0x9bcb, 0x90f9, 0x5560, 0x869d, 0x4304,
									   0x4836, 0x8daf, 0xaa55, 0x6fcc, 0x64fe, 0xa167, 0x729a, 0xb703,
									   0xbc31, 0x79a8, 0xa8eb, 0x6d72, 0x6640, 0xa3d9, 0x7024, 0xb5bd,
									   0xbe8f, 0x7b16, 0x5cec, 0x9975, 0x9247, 0x57de, 0x8423, 0x41ba,
									   0x4a88, 0x8f11, 0x57c, 0xc0e5, 0xcbd7, 0xe4e, 0xddb3, 0x182a,
									   0x1318, 0xd681, 0xf17b, 0x34e2, 0x3fd0, 0xfa49, 0x29b4, 0xec2d,
									   0xe71f, 0x2286, 0xa213, 0x678a, 0x6cb8, 0xa921, 0x7adc, 0xbf45,
									   0xb477, 0x71ee, 0x5614, 0x938d, 0x98bf, 0x5d26, 0x8edb, 0x4b42,
									   0x4070, 0x85e9, 0xf84, 0xca1d, 0xc12f, 0x4b6, 0xd74b, 0x12d2,
									   0x19e0, 0xdc79, 0xfb83, 0x3e1a, 0x3528, 0xf0b1, 0x234c, 0xe6d5,
									   0xede7, 0x287e, 0xf93d, 0x3ca4, 0x3796, 0xf20f, 0x21f2, 0xe46b,
									   0xef59, 0x2ac0, 0xd3a, 0xc8a3, 0xc391, 0x608, 0xd5f5, 0x106c,
									   0x1b5e, 0xdec7, 0x54aa, 0x9133, 0x9a01, 0x5f98, 0x8c65, 0x49fc,
									   0x42ce, 0x8757, 0xa0ad, 0x6534, 0x6e06, 0xab9f, 0x7862, 0xbdfb,
									   0xb6c9, 0x7350, 0x51d6, 0x944f, 0x9f7d, 0x5ae4, 0x8919, 0x4c80,
									   0x47b2, 0x822b, 0xa5d1, 0x6048, 0x6b7a, 0xaee3, 0x7d1e, 0xb887,
									   0xb3b5, 0x762c, 0xfc41, 0x39d8, 0x32ea, 0xf773, 0x248e, 0xe117,
									   0xea25, 0x2fbc, 0x846, 0xcddf, 0xc6ed, 0x374, 0xd089, 0x1510,
									   0x1e22, 0xdbbb, 0xaf8, 0xcf61, 0xc453, 0x1ca, 0xd237, 0x17ae,
									   0x1c9c, 0xd905, 0xfeff, 0x3b66, 0x3054, 0xf5cd, 0x2630, 0xe3a9,
									   0xe89b, 0x2d02, 0xa76f, 0x62f6, 0x69c4, 0xac5d, 0x7fa0, 0xba39,
									   0xb10b, 0x7492, 0x5368, 0x96f1, 0x9dc3, 0x585a, 0x8ba7, 0x4e3e,
									   0x450c, 0x8095};

uint8_t WCFG_A_buf[4 + MAX_MT9805_CHIP_SIZE * 8];	 /* 写配置 */
uint8_t WCFG_B_buf[4 + MAX_MT9805_CHIP_SIZE * 8];	 /* 写配置 */
uint8_t RCFG_A_buf[4 + MAX_MT9805_CHIP_SIZE * 8];	 /* 读配置 */
uint8_t RCFG_B_buf[4 + MAX_MT9805_CHIP_SIZE * 8];	 /* 读配置 */
uint8_t WCOMM_buf[4 + MAX_MT9805_CHIP_SIZE * 8];	 /* 写COMM */
uint8_t RCOMM_buf[4 + MAX_MT9805_CHIP_SIZE * 8];	 /* 读COMM */
uint8_t RD_X_buf[4 + MAX_MT9805_CHIP_SIZE * 8];	 /* 读数据 */
uint8_t WPWM_buf[4 + MAX_MT9805_CHIP_SIZE * 8];	 /* 写PWM配置 */
uint8_t WPWM_S_buf[4 + MAX_MT9805_CHIP_SIZE * 8];	 /* 写PWMS配置 */
uint8_t RPWM_buf[4 + MAX_MT9805_CHIP_SIZE * 8];	 /* 读PWM配置 */
uint8_t RPWM_S_buf[4 + MAX_MT9805_CHIP_SIZE * 8];	 /* 读PWMS配置 */
uint8_t WRSCTRL_buf[4 + MAX_MT9805_CHIP_SIZE * 8]; /* 写S寄存器 */
uint8_t RDSCTRL_buf[4 + MAX_MT9805_CHIP_SIZE * 8]; /* 读S寄存器 */

// ADC模式
uint16_t ADCOPT_MD_MAPPER[8][2] = {
	{0, CMD_BITS_MD_27K_14K},
	{1, CMD_BITS_MD_27K_14K},
	{0, CMD_BITS_MD_7K_3K},
	{1, CMD_BITS_MD_7K_3K},
	{1, CMD_BITS_MD_26_2K},
	{1, CMD_BITS_MD_422_1K},
	{0, CMD_BITS_MD_422_1K},
	{0, CMD_BITS_MD_26_2K},
};

const uint8_t DCP_MAPPER[2] = {CMD_BITS_DCP_0, CMD_BITS_DCP_1};
const uint8_t ST_Sel[2] = {CMD_BITS_ST_1, CMD_BITS_ST_2};
const uint8_t DCP_Sel[2] = {CMD_BITS_DCP_0, CMD_BITS_DCP_1};

static const uint8_t WRCFGA_CMD[4] = {0x00, 0x01, 0x3D, 0x6E};
static const uint8_t WRCFGB_CMD[4] = {0x00, 0x24, 0xB1, 0x9E};
static const uint8_t RDCFGA_CMD[4] = {0x00, 0x02, 0x2B, 0x0A};
static const uint8_t RDCFGB_CMD[4] = {0x00, 0x26, 0x2C, 0xC8};
static const uint8_t RDCVA_CMD[4] = {0x00, 0x04, 0x07, 0xC2};
static const uint8_t RDCVB_CMD[4] = {0x00, 0x06, 0x9A, 0x94};
static const uint8_t RDCVC_CMD[4] = {0x00, 0x08, 0x5E, 0x52};
static const uint8_t RDCVD_CMD[4] = {0x00, 0x0A, 0xC3, 0x04};
static const uint8_t RDCVE_CMD[4] = {0x00, 0x09, 0xD5, 0x60};
static const uint8_t RDCVF_CMD[4] = {0x00, 0x0B, 0x48, 0x36};
static const uint8_t RDAUXA_CMD[4] = {0x00, 0x0C, 0xEF, 0xCC};
static const uint8_t RDAUXB_CMD[4] = {0x00, 0x0E, 0x72, 0x9A};
static const uint8_t RDAUXC_CMD[4] = {0x00, 0x0D, 0x64, 0xFE};
static const uint8_t RDAUXD_CMD[4] = {0x00, 0x0F, 0xF9, 0xA8};
static const uint8_t RDSTATA_CMD[4] = {0x00, 0x10, 0xED, 0x72};
static const uint8_t RDSTATB_CMD[4] = {0x00, 0x12, 0x70, 0x24};
static const uint8_t WRSCTRL_CMD[4] = {0x00, 0x14, 0x5c, 0xec};
static const uint8_t WRPSB_CMD[4] = {0x00, 0x1c, 0xb4, 0xe2};
static const uint8_t RDSCTRL_CMD[4] = {0x00, 0x16, 0xc1, 0xba};
static const uint8_t CLRCELL_CMD[4] = {0x07, 0x11, 0xC9, 0xC0};
static const uint8_t CLRAUX_CMD[4] = {0x07, 0x12, 0xDF, 0xA4};
static const uint8_t CLRSTAT_CMD[4] = {0x07, 0x13, 0x54, 0x96};
static const uint8_t PLADC_CMD[4] = {0x07, 0x14, 0xF3, 0x6C};
static const uint8_t WRCOMM_CMD[4] = {0x07, 0x21, 0x24, 0xB2};
static const uint8_t RDCOMM_CMD[4] = {0x07, 0x22, 0x32, 0xD6};
static const uint8_t CLRSCTRL_CMD[4] = {0x00, 0x18, 0x05, 0x7C};
static const uint8_t WRPWM_CMD[4] = {0x00, 0x20, 0x00, 0x00};
static const uint8_t WRPWMS_CMD[4] = {0x00, 0x1c, 0xb4, 0xe2};
static const uint8_t RDPWM_CMD[4] = {0x00, 0x22, 0x9D, 0x56};
static const uint8_t RDPWMS_CMD[4] = {0x00, 0x1e, 0x29, 0xb4};

static void MT9805_Cmd(uint8_t *pCmd);
/*MT9805 Pec code value calculation*/
static uint16_t MT9805_pec_calc(uint8_t *data, uint8_t len);
static void MT9805_delayMS(uint8_t ms);
/***********************************************************************************************
 *
 * //@brief   MT9805_Config_Register_A_Write: CFGA write 
 * //@param    uint8_t chipSize：IC size
 * //@return   none
 *
 ************************************************************************************************/
void MT9805_Config_Register_A_Write(uint8_t ChipSize)
{
	uint8_t chip;
	uint8_t i;
	uint16_t crc;
	/*计算PEC,每次需要重新计算，config可能被别的数据修改*/
	for (chip = 0; chip < ChipSize; chip++)
	{
		crc = MT9805_pec_calc(&WCFG_A_buf[4 + 8 * chip], 6);
		WCFG_A_buf[4 + 8 * chip + 6] = (crc >> 8) & 0x00ff;
		WCFG_A_buf[4 + 8 * chip + 7] = (crc) & 0x00ff;
	}

	/* 发送配置指令 */
	SPI_CS_LOW();
	for (i = 0; i < (4 + ChipSize * 8); i++)
	{
		SPI_WriteReadByte(WCFG_A_buf[i]);
	}
	SPI_CS_HIGH();
}
/***********************************************************************************************
 *
 * //@brief   MT9805_Config_Register_B_Write: CFGB write 
 * //@param    uint8_t chipSize：IC size
 * //@return   none
 *
 ************************************************************************************************/
void MT9805_Config_Register_B_Write(uint8_t ChipSize)
{
	uint8_t chip;
	uint8_t i;
	uint16_t crc;
	/*计算PEC,每次需要重新计算，config可能被别的数据修改*/
	for (chip = 0; chip < ChipSize; chip++)
	{
		if (ChipSize > MAX_MT9805_CHIP_SIZE)
			return;

		crc = MT9805_pec_calc(&WCFG_B_buf[4 + 8 * chip], 6);
		WCFG_B_buf[4 + 8 * chip + 6] = (crc >> 8) & 0x00ff;
		WCFG_B_buf[4 + 8 * chip + 7] = (crc) & 0x00ff;
	}

	/* 发送配置指令 */
	SPI_CS_LOW();
	for (i = 0; i < (4 + ChipSize * 8); i++)
	{
		SPI_WriteReadByte(WCFG_B_buf[i]);
	}
	SPI_CS_HIGH();
}
/***********************************************************************************************
 *
 * //@brief   MT9805_Config_Register_A_Read: CFGA read 
 * //@param    uint8_t chipSize：IC size
 * //@return   none
 *
 ************************************************************************************************/
void MT9805_Config_Register_A_Read(uint8_t ChipSize)
{
	uint8_t i;
	uint16_t MsgPec;

	SPI_CS_LOW();
	/* 读配置指令 */
	SPI_WriteReadByte(RCFG_A_buf[0]);
	SPI_WriteReadByte(RCFG_A_buf[1]);
	SPI_WriteReadByte(RCFG_A_buf[2]);
	SPI_WriteReadByte(RCFG_A_buf[3]);

	/* 读配置内容 */
	for (i = 4; i < (4 + ChipSize * 8); i++)
	{
		RCFG_A_buf[i] = SPI_WriteReadByte(0xff);
	}

	for (uint8_t chip = 0; chip < ChipSize; chip++)
	{
		MT9805DataErrorFlag[chip].ConfigAPec = 0;
		MsgPec = (uint16_t)RCFG_A_buf[4 + 8 * chip + 6] * 256 + RCFG_A_buf[4 + 8 * chip + 7];
		if (MsgPec != MT9805_pec_calc(&RCFG_A_buf[4 + 8 * chip], 6))
		{
			MT9805DataErrorFlag[chip].ConfigAPec++;
		}
	}
	SPI_CS_HIGH();
}
/***********************************************************************************************
 *
 * //@brief   MT9805_Config_Register_B_Read: CFGB read 
 * //@param    uint8_t chipSize：IC size
 * //@return   none
 *
 ************************************************************************************************/
void MT9805_Config_Register_B_Read(uint8_t ChipSize)
{
	uint8_t i;
	uint16_t MsgPec;

	SPI_CS_LOW();
	/* 读配置指令 */
	SPI_WriteReadByte(RCFG_B_buf[0]);
	SPI_WriteReadByte(RCFG_B_buf[1]);
	SPI_WriteReadByte(RCFG_B_buf[2]);
	SPI_WriteReadByte(RCFG_B_buf[3]);
	/* 读配置内容 */
	for (i = 4; i < (4 + ChipSize * 8); i++)
	{
		RCFG_B_buf[i] = SPI_WriteReadByte(0xff);
	}

	for (uint8_t chip = 0; chip < ChipSize; chip++)
	{
		MT9805DataErrorFlag[chip].ConfigBPec = 0;
		MsgPec = (uint16_t)RCFG_B_buf[4 + 8 * chip + 6] * 256 + RCFG_B_buf[4 + 8 * chip + 7];
		if (MsgPec != MT9805_pec_calc(&RCFG_B_buf[4 + 8 * chip], 6))
		{
			MT9805DataErrorFlag[chip].ConfigBPec++;
		}
	}
	SPI_CS_HIGH();
}

/***********************************************************************************************
 *
 * //@brief   MT9805_Read_VolReg: battery config read
 * //@param    uint8_t chipSize：IC size
 * //@param    MT9805_AdcValGroup group:ADREG_A_Group\ADREG_B_Group\ADREG_C_Group\ADREG_D_Group\ADREG_E_Group\ADREG_F_Group
 * //@return   none
 *
 ************************************************************************************************/
void MT9805_Read_VolReg(uint8_t ChipSize, MT9805_AdcValGroup group)
{
	uint8_t i;
	uint8_t chip;
	uint16_t MsgPec;

	/* buf清零 */
	memset(RD_X_buf, 0, (4 + 8 * ChipSize));
	/* 填入命令 */
	if (group == ADREG_A_Group)
	{
		memcpy(&RD_X_buf[0], &RDCVA_CMD[0], 4);
	}
	else if (group == ADREG_B_Group)
	{
		memcpy(&RD_X_buf[0], &RDCVB_CMD[0], 4);
	}
	else if (group == ADREG_C_Group)
	{
		memcpy(&RD_X_buf[0], &RDCVC_CMD[0], 4);
	}
	else if (group == ADREG_D_Group)
	{
		memcpy(&RD_X_buf[0], &RDCVD_CMD[0], 4);
	}
	else if (group == ADREG_E_Group)
	{
		memcpy(&RD_X_buf[0], &RDCVE_CMD[0], 4);
	}
	else if (group == ADREG_F_Group)
	{
		memcpy(&RD_X_buf[0], &RDCVF_CMD[0], 4);
	}
	else
	{
		return;
	}

	/* 读取 */
	SPI_CS_LOW();
	for (i = 0; i < (4 + 8 * ChipSize); i++)
	{
		RD_X_buf[i] = SPI_WriteReadByte(RD_X_buf[i]);
	}
	SPI_CS_HIGH();
	for (chip = 0; chip < ChipSize; chip++)
	{
		if (chip > MAX_MT9805_CHIP_SIZE)
			return;

		MsgPec = (uint16_t)RD_X_buf[4 + 8 * chip + 6] * 256 + RD_X_buf[4 + 8 * chip + 7];
		/* 数据解析 */
		if (group == ADREG_A_Group)
		{
			MT9805DataErrorFlag[chip].VolConfigAPec = 0;
			if (MsgPec != MT9805_pec_calc(&RD_X_buf[4 + 8 * chip], 6))
			{
				MT9805DataErrorFlag[chip].VolConfigAPec++;
			}
			MT9805DataBase[chip].VoltageData[0] = RD_X_buf[4 + 8 * chip + 0] + (uint16_t)RD_X_buf[4 + 8 * chip + 1] * 256;
			MT9805DataBase[chip].VoltageData[1] = RD_X_buf[4 + 8 * chip + 2] + (uint16_t)RD_X_buf[4 + 8 * chip + 3] * 256;
			MT9805DataBase[chip].VoltageData[2] = RD_X_buf[4 + 8 * chip + 4] + (uint16_t)RD_X_buf[4 + 8 * chip + 5] * 256;
		}
		else if (group == ADREG_B_Group)
		{
			MT9805DataErrorFlag[chip].VolConfigBPec = 0;
			if (MsgPec != MT9805_pec_calc(&RD_X_buf[4 + 8 * chip], 6))
				MT9805DataErrorFlag[chip].VolConfigBPec++;
			MT9805DataBase[chip].VoltageData[3] = RD_X_buf[4 + 8 * chip + 0] + (uint16_t)RD_X_buf[4 + 8 * chip + 1] * 256;
			MT9805DataBase[chip].VoltageData[4] = RD_X_buf[4 + 8 * chip + 2] + (uint16_t)RD_X_buf[4 + 8 * chip + 3] * 256;
			MT9805DataBase[chip].VoltageData[5] = RD_X_buf[4 + 8 * chip + 4] + (uint16_t)RD_X_buf[4 + 8 * chip + 5] * 256;
		}
		else if (group == ADREG_C_Group)
		{
			MT9805DataErrorFlag[chip].VolConfigCPec = 0;
			if (MsgPec != MT9805_pec_calc(&RD_X_buf[4 + 8 * chip], 6))
				MT9805DataErrorFlag[chip].VolConfigCPec++;
			MT9805DataBase[chip].VoltageData[6] = RD_X_buf[4 + 8 * chip + 0] + (uint16_t)RD_X_buf[4 + 8 * chip + 1] * 256;
			MT9805DataBase[chip].VoltageData[7] = RD_X_buf[4 + 8 * chip + 2] + (uint16_t)RD_X_buf[4 + 8 * chip + 3] * 256;
			MT9805DataBase[chip].VoltageData[8] = RD_X_buf[4 + 8 * chip + 4] + (uint16_t)RD_X_buf[4 + 8 * chip + 5] * 256;
		}
		else if (group == ADREG_D_Group)
		{
			MT9805DataErrorFlag[chip].VolConfigDPec = 0;
			if (MsgPec != MT9805_pec_calc(&RD_X_buf[4 + 8 * chip], 6))
				MT9805DataErrorFlag[chip].VolConfigDPec++;
			MT9805DataBase[chip].VoltageData[9] = RD_X_buf[4 + 8 * chip + 0] + (uint16_t)RD_X_buf[4 + 8 * chip + 1] * 256;
			MT9805DataBase[chip].VoltageData[10] = RD_X_buf[4 + 8 * chip + 2] + (uint16_t)RD_X_buf[4 + 8 * chip + 3] * 256;
			MT9805DataBase[chip].VoltageData[11] = RD_X_buf[4 + 8 * chip + 4] + (uint16_t)RD_X_buf[4 + 8 * chip + 5] * 256;
		}
		else if (group == ADREG_E_Group)
		{
			MT9805DataErrorFlag[chip].VolConfigEPec = 0;
			if (MsgPec != MT9805_pec_calc(&RD_X_buf[4 + 8 * chip], 6))
				MT9805DataErrorFlag[chip].VolConfigEPec++;
			MT9805DataBase[chip].VoltageData[12] = RD_X_buf[4 + 8 * chip + 0] + (uint16_t)RD_X_buf[4 + 8 * chip + 1] * 256;
			MT9805DataBase[chip].VoltageData[13] = RD_X_buf[4 + 8 * chip + 2] + (uint16_t)RD_X_buf[4 + 8 * chip + 3] * 256;
			MT9805DataBase[chip].VoltageData[14] = RD_X_buf[4 + 8 * chip + 4] + (uint16_t)RD_X_buf[4 + 8 * chip + 5] * 256;
		}
		else if (group == ADREG_F_Group)
		{
			MT9805DataErrorFlag[chip].VolConfigFPec = 0;
			if (MsgPec != MT9805_pec_calc(&RD_X_buf[4 + 8 * chip], 6))
				MT9805DataErrorFlag[chip].VolConfigFPec++;
			MT9805DataBase[chip].VoltageData[15] = RD_X_buf[4 + 8 * chip + 0] + (uint16_t)RD_X_buf[4 + 8 * chip + 1] * 256;
			MT9805DataBase[chip].VoltageData[16] = RD_X_buf[4 + 8 * chip + 2] + (uint16_t)RD_X_buf[4 + 8 * chip + 3] * 256;
			MT9805DataBase[chip].VoltageData[17] = RD_X_buf[4 + 8 * chip + 4] + (uint16_t)RD_X_buf[4 + 8 * chip + 5] * 256;
		}
		else
		{
			return;
		}
	}
}

/***********************************************************************************************
 *
 * //@brief   MT9805_Read_PDOL 启动对电池7和电池13电压的重叠测量
 * //@param    uint8_t chipSize：菊花链芯片个数
 * //@param    MT9805_AdcValGroup group：ADREG_C_Group\ADREG_E_Group
 * //@return   none
 *
 ************************************************************************************************/
void MT9805_Read_PDOL(uint8_t ChipSize, MT9805_AdcValGroup group)
{
	uint8_t i;
	uint8_t chip;
	uint16_t MsgPec;

	/* buf清零 */
	memset(RD_X_buf, 0, (4 + 8 * ChipSize));
	/* 填入命令 */
	if (group == ADREG_C_Group)
	{
		memcpy(&RD_X_buf[0], &RDCVC_CMD[0], 4);
	}
	else if (group == ADREG_E_Group)
	{
		memcpy(&RD_X_buf[0], &RDCVE_CMD[0], 4);
	}
	else
	{
		return;
	}

	/* 读取 */
	SPI_CS_LOW();
	for (i = 0; i < (4 + 8 * ChipSize); i++)
	{
		RD_X_buf[i] = SPI_WriteReadByte(RD_X_buf[i]);
	}
	SPI_CS_HIGH();
	for (chip = 0; chip < ChipSize; chip++)
	{
		if (chip > MAX_MT9805_CHIP_SIZE)
			return;

		MsgPec = (uint16_t)RD_X_buf[4 + 8 * chip + 6] * 256 + RD_X_buf[4 + 8 * chip + 7];

		/* 数据解析 */
		if (group == ADREG_C_Group)
		{
			if (MsgPec != MT9805_pec_calc(&RD_X_buf[4 + 8 * chip + 0], 6))
			{
				MT9805DataErrorFlag[chip].VolConfigCPec++;
			}
			MT9805DataBase[chip].VoltageData[6] = RD_X_buf[4 + 8 * chip + 0] + (uint16_t)RD_X_buf[4 + 8 * chip + 1] * 256;
			MT9805DataBase[chip].VoltageData[7] = RD_X_buf[4 + 8 * chip + 2] + (uint16_t)RD_X_buf[4 + 8 * chip + 3] * 256;
		}
		else if (group == ADREG_E_Group)
		{
			if (MsgPec != MT9805_pec_calc(&RD_X_buf[4 + 8 * chip + 0], 6))
			{
				MT9805DataErrorFlag[chip].VolConfigEPec++;
			}
			MT9805DataBase[chip].VoltageData[12] = RD_X_buf[4 + 8 * chip + 0] + (uint16_t)RD_X_buf[4 + 8 * chip + 1] * 256;
			MT9805DataBase[chip].VoltageData[13] = RD_X_buf[4 + 8 * chip + 2] + (uint16_t)RD_X_buf[4 + 8 * chip + 3] * 256;
		}
		else
		{
			return;
		}
	}
}

/***********************************************************************************************
 * //@brief   Read_AuxReg:AUX config read
 * //@param    uint8_t chipSize：IC size
 * //@param    MT9805_AuxGroup group:AUXREG_A_Group\AUXREG_B_Group\AUXREG_C_Group\AUXREG_D_Group
 * //@return   none
 ************************************************************************************************/
void MT9805_Read_AuxReg(uint8_t ChipSize, MT9805_AuxGroup group)
{
	uint8_t i;
	uint8_t chip;
	uint32_t bit;
	uint16_t MsgPec = 0;

	/* buf清零 */
	memset(RD_X_buf, 0, (4 + 8 * ChipSize));
	/* 填入命令 */
	if (group == AUXREG_A_Group)
	{
		memcpy(&RD_X_buf[0], &RDAUXA_CMD[0], 4);
	}
	else if (group == AUXREG_B_Group)
	{
		memcpy(&RD_X_buf[0], &RDAUXB_CMD[0], 4);
	}
	else if (group == AUXREG_C_Group)
	{
		memcpy(&RD_X_buf[0], &RDAUXC_CMD[0], 4);
	}
	else if (group == AUXREG_D_Group)
	{
		memcpy(&RD_X_buf[0], &RDAUXD_CMD[0], 4);
	}
	else
	{
	}

	/* 读取 */
	SPI_CS_LOW();
	for (i = 0; i < (4 + 8 * ChipSize); i++)
	{
		RD_X_buf[i] = SPI_WriteReadByte(RD_X_buf[i]);
	}
	SPI_CS_HIGH();
	/* 数据解析 */
	for (chip = 0; chip < ChipSize; chip++)
	{
		if (chip > MAX_MT9805_CHIP_SIZE)
			return;

		MsgPec = (uint16_t)RD_X_buf[4 + 8 * chip + 6] * 256 + RD_X_buf[4 + 8 * chip + 7];

		if (group == AUXREG_A_Group)
		{
			MT9805DataErrorFlag[chip].AuxConfigAPec = 0;
			if (MsgPec != MT9805_pec_calc(&RD_X_buf[4 + 8 * chip + 0], 6))
			{
				MT9805DataErrorFlag[chip].AuxConfigAPec++;
			}
			MT9805DataBase[chip].GPIO_Voltage[0] = RD_X_buf[4 + 8 * chip + 0] + (uint16_t)RD_X_buf[4 + 8 * chip + 1] * 256;
			MT9805DataBase[chip].GPIO_Voltage[1] = RD_X_buf[4 + 8 * chip + 2] + (uint16_t)RD_X_buf[4 + 8 * chip + 3] * 256;
			MT9805DataBase[chip].GPIO_Voltage[2] = RD_X_buf[4 + 8 * chip + 4] + (uint16_t)RD_X_buf[4 + 8 * chip + 5] * 256;
		}
		else if (group == AUXREG_B_Group)
		{
			MT9805DataErrorFlag[chip].AuxConfigBPec = 0;
			if (MsgPec != MT9805_pec_calc(&RD_X_buf[4 + 8 * chip + 0], 6))
			{
				MT9805DataErrorFlag[chip].AuxConfigBPec++;
			}
			MT9805DataBase[chip].GPIO_Voltage[3] = RD_X_buf[4 + 8 * chip + 0] + (uint16_t)RD_X_buf[4 + 8 * chip + 1] * 256;
			MT9805DataBase[chip].GPIO_Voltage[4] = RD_X_buf[4 + 8 * chip + 2] + (uint16_t)RD_X_buf[4 + 8 * chip + 3] * 256;
			MT9805DataBase[chip].REF = RD_X_buf[4 + 8 * chip + 4] + (uint16_t)RD_X_buf[4 + 8 * chip + 5] * 256;
		}
		else if (group == AUXREG_C_Group)
		{
			MT9805DataErrorFlag[chip].AuxConfigCPec = 0;
			if (MsgPec != MT9805_pec_calc(&RD_X_buf[4 + 8 * chip + 0], 6))
			{
				MT9805DataErrorFlag[chip].AuxConfigCPec++;
			}
			MT9805DataBase[chip].GPIO_Voltage[5] = RD_X_buf[4 + 8 * chip + 0] + (uint16_t)RD_X_buf[4 + 8 * chip + 1] * 256;
			MT9805DataBase[chip].GPIO_Voltage[6] = RD_X_buf[4 + 8 * chip + 2] + (uint16_t)RD_X_buf[4 + 8 * chip + 3] * 256;
			MT9805DataBase[chip].GPIO_Voltage[7] = RD_X_buf[4 + 8 * chip + 4] + (uint16_t)RD_X_buf[4 + 8 * chip + 5] * 256;
		}
		else if (group == AUXREG_D_Group)
		{
			MT9805DataErrorFlag[chip].AuxConfigDPec = 0;
			if (MsgPec != MT9805_pec_calc(&RD_X_buf[4 + 8 * chip + 0], 6))
			{
				MT9805DataErrorFlag[chip].AuxConfigDPec++;
			}
			MT9805DataBase[chip].GPIO_Voltage[8] = RD_X_buf[4 + 8 * chip + 0] + (uint16_t)RD_X_buf[4 + 8 * chip + 1] * 256;
			MT9805DataBase[chip].RSVD1 = (RD_X_buf[4 + 8 * chip + 5] & 0xf0) >> 4;
			MT9805DataBase[chip].ID = RD_X_buf[4 + 8 * chip + 2] * 256 + (uint16_t)RD_X_buf[4 + 8 * chip + 3];
			for (bit = 13; bit <= 18; bit++)
			{
				/* CxUV */
				if (bit < 17)
				{
					if (RD_X_buf[4 + 8 * chip + 4] & (0x01 << ((bit - 13) * 2)))
					{
						MT9805DataBase[chip].CxUV |= (0x00000001 << (bit - 1));
					}
					else
					{
						MT9805DataBase[chip].CxUV &= (~(0x00000001 << (bit - 1)));
					}
				}
				else
				{
					if (RD_X_buf[4 + 8 * chip + 5] & (0x01 << ((bit - 17) * 2)))
					{
						MT9805DataBase[chip].CxUV |= (0x00000001 << (bit - 1));
					}
					else
					{
						MT9805DataBase[chip].CxUV &= (~(0x00000001 << (bit - 1)));
					}
				}
				/* CxOV */
				if (bit < 17)
				{
					if (RD_X_buf[4 + 8 * chip + 4] & (0x02 << ((bit - 13) * 2)))
					{
						MT9805DataBase[chip].CxOV |= (0x00000001 << (bit - 1));
					}
					else
					{
						MT9805DataBase[chip].CxOV &= (~(0x00000001 << (bit - 1)));
					}
				}
				else
				{
					if (RD_X_buf[4 + 8 * chip + 5] & (0x02 << ((bit - 17) * 2)))
					{
						MT9805DataBase[chip].CxOV |= (0x00000001 << (bit - 1));
					}
					else
					{
						MT9805DataBase[chip].CxOV &= (~(0x00000001 << (bit - 1)));
					}
				}
			}
		}
		else
		{
		}
	}
}

/***********************************************************************************************
 *
 * //@brief   MT9805_Read_StaReg 状态寄存器读取
 * //@param    uint8_t chipSize：菊花链芯片个数
 * //@param    MT9805_StatGroup group：寄存器分组，A,B
 * //@return   none
 *
 ************************************************************************************************/
void MT9805_Read_StaReg(uint8_t ChipSize, MT9805_StatGroup group)
{

	uint8_t i;
	uint8_t chip;
	uint8_t cell;
	uint16_t MsgPec;

	/* buf清零 */
	memset(RD_X_buf, 0, (4 + 8 * ChipSize));
	/* 填入命令 */
	if (group == STAREG_A_Group)
	{
		memcpy(&RD_X_buf[0], &RDSTATA_CMD[0], 4);
	}
	else if (group == STAREG_B_Group)
	{
		memcpy(&RD_X_buf[0], &RDSTATB_CMD[0], 4);
	}
	else
	{
		return;
	}

	/* 读取 */
	SPI_CS_LOW();
	for (i = 0; i < (4 + 8 * ChipSize); i++)
	{
		RD_X_buf[i] = SPI_WriteReadByte(RD_X_buf[i]);
	}
	SPI_CS_HIGH();

	for (chip = 0; chip < ChipSize; chip++)
	{

		if (chip > MAX_MT9805_CHIP_SIZE)
			return;

		MsgPec = (uint16_t)RD_X_buf[4 + 8 * chip + 6] * 256 + RD_X_buf[4 + 8 * chip + 7];

		/* 数据解析 */
		if (group == STAREG_A_Group)
		{
			MT9805DataErrorFlag[chip].StatusConfigAPec = 0;
			if (MsgPec != MT9805_pec_calc(&RD_X_buf[4 + 8 * chip + 0], 6))
			{
				MT9805DataErrorFlag[chip].StatusConfigAPec++;
			}

			MT9805DataBase[chip].SOC = RD_X_buf[4 + 8 * chip + 0] + (uint16_t)RD_X_buf[4 + 8 * chip + 1] * 256;
			MT9805DataBase[chip].ITMP = RD_X_buf[4 + 8 * chip + 2] + (uint16_t)RD_X_buf[4 + 8 * chip + 3] * 256;
			MT9805DataBase[chip].VA = RD_X_buf[4 + 8 * chip + 4] + (uint16_t)RD_X_buf[4 + 8 * chip + 5] * 256;
		}
		else if (group == STAREG_B_Group)
		{
			MT9805DataErrorFlag[chip].StatusConfigBPec = 0;
			if (MsgPec != MT9805_pec_calc(&RD_X_buf[4 + 8 * chip + 0], 6))
			{
				MT9805DataErrorFlag[chip].StatusConfigBPec++;
			}

			MT9805DataBase[chip].VD = RD_X_buf[4 + 8 * chip + 0] + (uint16_t)RD_X_buf[4 + 8 * chip + 1] * 256;
			/* STBR2 */
			for (cell = 0; cell < 4; cell++)
			{
				/* CxOV */

				if (RD_X_buf[4 + 8 * chip + 2] & STA_REG_COV_MASK(cell))
				{
					MT9805DataBase[chip].CxOV |= (0x00000001 << (cell));
				}
				else
				{
					MT9805DataBase[chip].CxOV &= (~(0x00000001 << (cell)));
				}

				/* CxUV */
				if ((RD_X_buf[4 + 8 * chip + 2]) & STA_REG_CUV_MASK(cell))
				{
					MT9805DataBase[chip].CxUV |= (0x00000001 << (cell));
				}
				else
				{
					MT9805DataBase[chip].CxUV &= (~(0x00000001 << (cell)));
				}
			}

			/* STBR3 */
			for (cell = 4; cell < 8; cell++)
			{
				/* CxOV */
				if ((RD_X_buf[4 + 8 * chip + 3]) & STA_REG_COV_MASK(cell))
				{
					MT9805DataBase[chip].CxOV |= (0x00000001 << (cell));
				}
				else
				{
					MT9805DataBase[chip].CxOV &= (~(0x00000001 << (cell)));
				}

				/* CxUV */
				if ((RD_X_buf[4 + 8 * chip + 3]) & STA_REG_CUV_MASK(cell))
				{
					MT9805DataBase[chip].CxUV |= (0x00000001 << (cell));
				}
				else
				{
					MT9805DataBase[chip].CxUV &= (~(0x00000001 << (cell)));
				}
			}

			/* STBR4 */
			for (cell = 8; cell < 12; cell++)
			{
				/* CxOV */
				if ((RD_X_buf[4 + 8 * chip + 4]) & STA_REG_COV_MASK(cell))
				{
					MT9805DataBase[chip].CxOV |= (0x00000001 << (cell));
				}
				else
				{
					MT9805DataBase[chip].CxOV &= (~(0x00000001 << (cell)));
				}

				/* CxUV */
				if ((RD_X_buf[4 + 8 * chip + 4]) & STA_REG_CUV_MASK(cell))
				{
					MT9805DataBase[chip].CxUV |= (0x00000001 << (cell));
				}
				else
				{
					MT9805DataBase[chip].CxUV &= (~(0x00000001 << (cell)));
				}
			}
			MT9805DataBase[chip].MUXFAIL = (RD_X_buf[4 + 8 * chip + 5] & 0x02) >> 1;
			MT9805DataBase[chip].REV_RSVD_MUXFAIL_THSD = RD_X_buf[4 + 8 * chip + 5];
		}
		else
		{
			return;
		}
	}
}

void MT9805_Config_Register_SCTRL_Write(uint8_t ChipSize)
{
	uint8_t chip;
	uint8_t i;
	uint16_t crc;
	/*计算PEC,每次需要重新计算，config可能被别的数据修改*/
	for (chip = 0; chip < ChipSize; chip++)
	{
		crc = MT9805_pec_calc(&WRSCTRL_buf[4 + 8 * chip], 6);
		WRSCTRL_buf[4 + 8 * chip + 6] = (crc >> 8) & 0x00ff;
		WRSCTRL_buf[4 + 8 * chip + 7] = (crc) & 0x00ff;
	}

	/* 发送配置指令 */
	SPI_CS_LOW();
	for (i = 0; i < (4 + ChipSize * 8); i++)
	{
		SPI_WriteReadByte(WRSCTRL_buf[i]);
	}
	SPI_CS_HIGH();
}

void MT9805_Config_Register_PWM_Write(uint8_t ChipSize)
{
	uint8_t chip;
	uint8_t i;
	uint16_t crc;
	/*计算PEC,每次需要重新计算，config可能被别的数据修改*/
	for (chip = 0; chip < ChipSize; chip++)
	{
		crc = MT9805_pec_calc(&WPWM_buf[4 + 8 * chip], 6);
		WPWM_buf[4 + 8 * chip + 6] = (crc >> 8) & 0x00ff;
		WPWM_buf[4 + 8 * chip + 7] = (crc) & 0x00ff;
	}

	/* 发送配置指令 */
	SPI_CS_LOW();
	for (i = 0; i < (4 + ChipSize * 8); i++)
	{
		SPI_WriteReadByte(WPWM_buf[i]);
	}
	SPI_CS_HIGH();
}

void MT9805_Config_Register_PWMS_Write(uint8_t ChipSize)
{
	uint8_t chip;
	uint8_t i;
	uint16_t crc;
	/*计算PEC,每次需要重新计算，config可能被别的数据修改*/
	for (chip = 0; chip < ChipSize; chip++)
	{
		crc = MT9805_pec_calc(&WPWM_S_buf[4 + 8 * chip], 6);
		WPWM_S_buf[4 + 8 * chip + 6] = (crc >> 8) & 0x00ff;
		WPWM_S_buf[4 + 8 * chip + 7] = (crc) & 0x00ff;
	}

	/* 发送配置指令 */
	SPI_CS_LOW();
	for (i = 0; i < (4 + ChipSize * 8); i++)
	{
		SPI_WriteReadByte(WPWM_S_buf[i]);
	}
	SPI_CS_HIGH();
}

/***********************************************************************************************
 *
 * //@brief   MT9805_delayMS ??
 * //@param    int ms: ?????ms
 * //@return   none
 *
 ************************************************************************************************/
static void MT9805_delayMS(uint8_t ms)
{
	uint16_t i;
	while (ms--)
		for (i = 0; i < 3000; i++)
			;
}

/***********************************************************************************************
 * //@brief      MT9805_Set_DTMEN DTMEN位配置
 * //@param      ChipSize:菊链AFE数  val:设定值，不可大于1
 * //@return     none
 ************************************************************************************************/
void MT9805_Set_DTMEN(uint8_t ChipSize, MT9805_DTMENBIT val)
{
	if (ChipSize > MAX_MT9805_CHIP_SIZE)
		return;
	MT9805DataBase[ChipSize].ConfigureData_B->DTMEN = val;
}

void MT9805_Set_PS(uint8_t ChipSize, MT9805_PSBIT val)
{
	if (ChipSize > MAX_MT9805_CHIP_SIZE)
		return;
	MT9805DataBase[ChipSize].ConfigureData_B->PS0_1 = val;
}

void MT9805_Set_REFON(uint8_t ChipSize, MT9805_REFONBIT val)
{
	if (ChipSize > MAX_MT9805_CHIP_SIZE)
		return;
	MT9805DataBase[ChipSize].ConfigureData_A->REFON = val;
}

void MT9805_Set_FDRF(uint8_t ChipSize, MT9805_FDRFBIT val)
{
	if (ChipSize > MAX_MT9805_CHIP_SIZE)
		return;
	MT9805DataBase[ChipSize].ConfigureData_B->FDRF = val;
}

/***********************************************************************************************
 * //@brief   MT9805_Set_VOV 设置过压值
 * //@param    uint8_t ChipSize: 需要配置的片数
 * //@param    uint16_t val: 需要配置的过压值，unit：mv
 * //@return   none
 ************************************************************************************************/
void MT9805_Set_VOV(uint8_t ChipSize, uint32_t val)
{
	if (ChipSize > MAX_MT9805_CHIP_SIZE)
		return;
	uint32_t mVal;
	/* check */
	mVal = val * 10 / 16;
	if (mVal > 0xfff)
	{
		return;
	}
	MT9805DataBase[ChipSize].ConfigureData_A->VOV0_3 = mVal & 0xf;
	MT9805DataBase[ChipSize].ConfigureData_A->VOV4_11 = ((mVal >> 4) & 0xff);
}

/***********************************************************************************************
 * //@brief   MT9805_Set_VUV 设置欠压值
 * //@param    uint8_t ChipSize: 需要配置的片数
 * //@param    uint16_t val: 需要配置的欠压值，unit：mv
 * //@return   none
 ************************************************************************************************/
void MT9805_Set_VUV(uint8_t ChipSize, uint32_t val)
{
	uint32_t mVal;
	if (ChipSize > MAX_MT9805_CHIP_SIZE)
		return;
	/* check */
	if (val < 2)
	{
		return;
	}
	mVal = val * 10 / 16 - 1;
	if (mVal > 0xfff)
	{
		return;
	}

	MT9805DataBase[ChipSize].ConfigureData_A->VUV0_7 = mVal & 0xff;
	MT9805DataBase[ChipSize].ConfigureData_A->VUV8_11 = ((mVal >> 8) & 0xf);
}

/***********************************************************************************************
 * //@brief   MT9805_Set_GPIOX 设置GPIO的值
 * //@param   MT9805DataPackageTypeDef *pMT9805DataPackage: 需要延时的ms
 * //@param   uint8_t gpio: 需要配置的通道
 * //@param   uint8_t val: 需要配置的值
 * //@return  none
 ************************************************************************************************/
void MT9805_Set_GPIOX(uint8_t ChipSize, MT9805_GPIO_VAL gpio, MT9805_GPIOBIT val)
{
	if (ChipSize > MAX_MT9805_CHIP_SIZE)
		return;
	if (gpio <= MT9805_GPIO_5)
	{
		if (val)
		{
			MT9805DataBase[ChipSize].ConfigureData_A->GPIO1_5 |= (0x01 << gpio);
		}
		else
		{
			MT9805DataBase[ChipSize].ConfigureData_A->GPIO1_5 &= (~(0x01 << gpio));
		}
	}
	else if (gpio >= MT9805_GPIO_6)
	{
		if (val)
		{
			MT9805DataBase[ChipSize].ConfigureData_B->GPIO6_9 |= (0x01 << (gpio - MT9805_GPIO_6));
		}
		else
		{
			MT9805DataBase[ChipSize].ConfigureData_B->GPIO6_9 &= (~(0x01 << (gpio - MT9805_GPIO_6)));
		}
	}
}

/***********************************************************************************************
 *
 * //@brief    MT9805_Set_DCTO 设置放电时间
 * //@param    MT9805DataPackageTypeDef *TYPEDEF: AFE对应的数组
 * //@param    MT9805_DCT0_VAL val: 放电时间 min
 * //@return   none
 *
 ************************************************************************************************/
void MT9805_Set_DCTO(uint8_t ChipSize, MT9805_DCT0_VAL val)
{
	if (ChipSize > MAX_MT9805_CHIP_SIZE)
		return;
	MT9805DataBase[ChipSize].ConfigureData_A->DCTO0_3 = (val >> 4);
}

/***********************************************************************************************
 *
 * //@brief    MT9805_Set_S 设置S通道脉冲个数
 * //@param    uint8_t CH: S通道
 * //@param    MT9805_S_VAL VAL: 脉冲个数
 * //@return   none
 *
 ************************************************************************************************/
void MT9805_Set_S(uint8_t ChipSize, MT9805_BalanceSW CH, MT9805_S_VAL VAL)
{
	if (ChipSize > MAX_MT9805_CHIP_SIZE)
		return;
	switch (CH)
	{
	case SW_S1:
		MT9805DataBase[ChipSize].Wconfig_S->SCTL1 = VAL;
		break;
	case SW_S2:
		MT9805DataBase[ChipSize].Wconfig_S->SCTL2 = VAL;
		break;
	case SW_S3:
		MT9805DataBase[ChipSize].Wconfig_S->SCTL3 = VAL;
		break;
	case SW_S4:
		MT9805DataBase[ChipSize].Wconfig_S->SCTL4 = VAL;
		break;
	case SW_S5:
		MT9805DataBase[ChipSize].Wconfig_S->SCTL5 = VAL;
		break;
	case SW_S6:
		MT9805DataBase[ChipSize].Wconfig_S->SCTL6 = VAL;
		break;
	case SW_S7:
		MT9805DataBase[ChipSize].Wconfig_S->SCTL7 = VAL;
		break;
	case SW_S8:
		MT9805DataBase[ChipSize].Wconfig_S->SCTL8 = VAL;
		break;
	case SW_S9:
		MT9805DataBase[ChipSize].Wconfig_S->SCTL9 = VAL;
		break;
	case SW_S10:
		MT9805DataBase[ChipSize].Wconfig_S->SCTL10 = VAL;
		break;
	case SW_S11:
		MT9805DataBase[ChipSize].Wconfig_S->SCTL11 = VAL;
		break;
	case SW_S12:
		MT9805DataBase[ChipSize].Wconfig_S->SCTL12 = VAL;
		break;
	case SW_S13:
		MT9805DataBase[ChipSize].Wconfigdata_PWMS->SCTL13 = VAL;
		break;
	case SW_S14:
		MT9805DataBase[ChipSize].Wconfigdata_PWMS->SCTL14 = VAL;
		break;
	case SW_S15:
		MT9805DataBase[ChipSize].Wconfigdata_PWMS->SCTL15 = VAL;
		break;
	case SW_S16:
		MT9805DataBase[ChipSize].Wconfigdata_PWMS->SCTL16 = VAL;
		break;
	case SW_S17:
		MT9805DataBase[ChipSize].Wconfigdata_PWMS->SCTL17 = VAL;
		break;
	case SW_S18:
		MT9805DataBase[ChipSize].Wconfigdata_PWMS->SCTL18 = VAL;
		break;
	case SW_AllOn:
		MT9805DataBase[ChipSize].Wconfig_S->SCTL1 = VAL;
		MT9805DataBase[ChipSize].Wconfig_S->SCTL2 = VAL;
		MT9805DataBase[ChipSize].Wconfig_S->SCTL3 = VAL;
		MT9805DataBase[ChipSize].Wconfig_S->SCTL4 = VAL;
		MT9805DataBase[ChipSize].Wconfig_S->SCTL5 = VAL;
		MT9805DataBase[ChipSize].Wconfig_S->SCTL6 = VAL;
		MT9805DataBase[ChipSize].Wconfig_S->SCTL7 = VAL;
		MT9805DataBase[ChipSize].Wconfig_S->SCTL8 = VAL;
		MT9805DataBase[ChipSize].Wconfig_S->SCTL9 = VAL;
		MT9805DataBase[ChipSize].Wconfig_S->SCTL10 = VAL;
		MT9805DataBase[ChipSize].Wconfig_S->SCTL11 = VAL;
		MT9805DataBase[ChipSize].Wconfig_S->SCTL12 = VAL;
		MT9805DataBase[ChipSize].Wconfigdata_PWMS->SCTL13 = VAL;
		MT9805DataBase[ChipSize].Wconfigdata_PWMS->SCTL14 = VAL;
		MT9805DataBase[ChipSize].Wconfigdata_PWMS->SCTL15 = VAL;
		MT9805DataBase[ChipSize].Wconfigdata_PWMS->SCTL16 = VAL;
		MT9805DataBase[ChipSize].Wconfigdata_PWMS->SCTL17 = VAL;
		MT9805DataBase[ChipSize].Wconfigdata_PWMS->SCTL18 = VAL;
		break;
	default:
		break;
	}
}

/***********************************************************************************************
 *
 * //@brief    MT9805_Set_PWM 设置对应通道PWM占空比
 * //@param    uint8_t CH: S通道
 * //@param    MT9805_S_VAL VAL: PWM占空比
 * //@return   none
 *
 ************************************************************************************************/
void MT9805_Set_PWM(uint8_t ChipSize, MT9805_BalanceSW CH, MT9805_PWM_VAL VAL)
{
	if (ChipSize > MAX_MT9805_CHIP_SIZE)
		return;
	switch (CH)
	{
	case SW_S1:
		MT9805DataBase[ChipSize].Wconfigdata_PWM->PWM1 = VAL;
		break;
	case SW_S2:
		MT9805DataBase[ChipSize].Wconfigdata_PWM->PWM2 = VAL;
		break;
	case SW_S3:
		MT9805DataBase[ChipSize].Wconfigdata_PWM->PWM3 = VAL;
		break;
	case SW_S4:
		MT9805DataBase[ChipSize].Wconfigdata_PWM->PWM4 = VAL;
		break;
	case SW_S5:
		MT9805DataBase[ChipSize].Wconfigdata_PWM->PWM5 = VAL;
		break;
	case SW_S6:
		MT9805DataBase[ChipSize].Wconfigdata_PWM->PWM6 = VAL;
		break;
	case SW_S7:
		MT9805DataBase[ChipSize].Wconfigdata_PWM->PWM7 = VAL;
		break;
	case SW_S8:
		MT9805DataBase[ChipSize].Wconfigdata_PWM->PWM8 = VAL;
		break;
	case SW_S9:
		MT9805DataBase[ChipSize].Wconfigdata_PWM->PWM9 = VAL;
		break;
	case SW_S10:
		MT9805DataBase[ChipSize].Wconfigdata_PWM->PWM10 = VAL;
		break;
	case SW_S11:
		MT9805DataBase[ChipSize].Wconfigdata_PWM->PWM11 = VAL;
		break;
	case SW_S12:
		MT9805DataBase[ChipSize].Wconfigdata_PWM->PWM12 = VAL;
		break;
	case SW_S13:
		MT9805DataBase[ChipSize].Wconfigdata_PWMS->PWM13 = VAL;
		break;
	case SW_S14:
		MT9805DataBase[ChipSize].Wconfigdata_PWMS->PWM14 = VAL;
		break;
	case SW_S15:
		MT9805DataBase[ChipSize].Wconfigdata_PWMS->PWM15 = VAL;
		break;
	case SW_S16:
		MT9805DataBase[ChipSize].Wconfigdata_PWMS->PWM16 = VAL;
		break;
	case SW_S17:
		MT9805DataBase[ChipSize].Wconfigdata_PWMS->PWM17 = VAL;
		break;
	case SW_S18:
		MT9805DataBase[ChipSize].Wconfigdata_PWMS->PWM18 = VAL;
		break;
	case SW_AllOn:
		MT9805DataBase[ChipSize].Wconfigdata_PWM->PWM1 = VAL;
		MT9805DataBase[ChipSize].Wconfigdata_PWM->PWM2 = VAL;
		MT9805DataBase[ChipSize].Wconfigdata_PWM->PWM3 = VAL;
		MT9805DataBase[ChipSize].Wconfigdata_PWM->PWM4 = VAL;
		MT9805DataBase[ChipSize].Wconfigdata_PWM->PWM5 = VAL;
		MT9805DataBase[ChipSize].Wconfigdata_PWM->PWM6 = VAL;
		MT9805DataBase[ChipSize].Wconfigdata_PWM->PWM7 = VAL;
		MT9805DataBase[ChipSize].Wconfigdata_PWM->PWM8 = VAL;
		MT9805DataBase[ChipSize].Wconfigdata_PWM->PWM9 = VAL;
		MT9805DataBase[ChipSize].Wconfigdata_PWM->PWM10 = VAL;
		MT9805DataBase[ChipSize].Wconfigdata_PWM->PWM11 = VAL;
		MT9805DataBase[ChipSize].Wconfigdata_PWM->PWM12 = VAL;
		MT9805DataBase[ChipSize].Wconfigdata_PWMS->PWM13 = VAL;
		MT9805DataBase[ChipSize].Wconfigdata_PWMS->PWM14 = VAL;
		MT9805DataBase[ChipSize].Wconfigdata_PWMS->PWM15 = VAL;
		MT9805DataBase[ChipSize].Wconfigdata_PWMS->PWM16 = VAL;
		MT9805DataBase[ChipSize].Wconfigdata_PWMS->PWM17 = VAL;
		MT9805DataBase[ChipSize].Wconfigdata_PWMS->PWM18 = VAL;
		break;
	default:
		break;
	}
}

/***********************************************************************************************
 *
 * //@brief    Print9805_PWM PWM寄存器值打印函数
 * //@param    uint8_t ChipSize: 菊链的芯片个数
 * //@param    MT9805_ConfgGroup group: PWM寄存器组
 * //@return   none
 *
 ************************************************************************************************/
void MT9805_Set_ADCOPT(uint8_t ChipSize, uint8_t val)
{
	for (uint8_t chip = 0; chip < ChipSize; chip++)
	{
		if (chip > MAX_MT9805_CHIP_SIZE)
			return;
		MT9805DataBase[chip].ConfigureData_A->ADCOPT = val;
	}
}

/****************************************************************
 * //@brief MT9805_Set_DCC MT9805均衡设置函数
 * //@param uint8_t sw 均衡通道数
 * //@return none
 *****************************************************************/
void MT9805_Set_DCC(uint8_t Chip, MT9805_BalanceSW sw)
{
	if (Chip > MAX_MT9805_CHIP_SIZE)
		return;
	if (sw == SW_AllOn)
	{
		MT9805DataBase[Chip].ConfigureData_A->DCC1_8 = 0xff;
		MT9805DataBase[Chip].ConfigureData_A->DCC9_12 |= 0x0f;
		MT9805DataBase[Chip].ConfigureData_B->DCC13_16 = 0x0f;
		MT9805DataBase[Chip].ConfigureData_B->DCC17_18 = 0x03;
	}
	else if (sw == SW_AllOff)
	{
		MT9805DataBase[Chip].ConfigureData_A->DCC1_8 = 0x00;
		MT9805DataBase[Chip].ConfigureData_A->DCC9_12 = 0x00;
		MT9805DataBase[Chip].ConfigureData_B->DCC13_16 = 0x00;
		MT9805DataBase[Chip].ConfigureData_B->DCC17_18 = 0x00;
	}
	else if ((sw >= SW_S1) && (sw <= SW_S8))
	{
		MT9805DataBase[Chip].ConfigureData_A->DCC1_8 |= (0x01 << (sw - SW_S1));
	}
	else if ((sw >= SW_S9) && (sw <= SW_S12))
	{
		MT9805DataBase[Chip].ConfigureData_A->DCC9_12 |= (0x01 << (sw - SW_S9));
	}
	else if ((sw >= SW_S13) && (sw <= SW_S16))
	{
		MT9805DataBase[Chip].ConfigureData_B->DCC13_16 |= (0x01 << (sw - SW_S13));
	}
	else if ((sw >= SW_S17) && (sw <= SW_S18))
	{
		MT9805DataBase[Chip].ConfigureData_B->DCC17_18 |= (0x01 << (sw - SW_S17));
	}
	else if (sw == DCC_0)
	{
		MT9805DataBase[Chip].ConfigureData_B->DCC0 = 1;
	}
	else
	{
		return;
	}
}

// 强制关闭均衡通道
void MT9805_Close_Balance_Channel(uint8_t Chip, MT9805_BalanceSW sw)
{
	if ((sw >= SW_S1) && (sw <= SW_S8))
	{
		MT9805DataBase[Chip].ConfigureData_A->DCC1_8 &= ~(0x01 << (sw - SW_S1));
	}
	else if ((sw >= SW_S9) && (sw <= SW_S12))
	{
		MT9805DataBase[Chip].ConfigureData_A->DCC9_12 &= ~(0x01 << (sw - SW_S9));
	}
	else if ((sw >= SW_S13) && (sw <= SW_S16))
	{
		MT9805DataBase[Chip].ConfigureData_B->DCC13_16 &= ~(0x01 << (sw - SW_S13));
	}
	else if ((sw >= SW_S17) && (sw <= SW_S18))
	{
		MT9805DataBase[Chip].ConfigureData_B->DCC17_18 &= ~(0x01 << (sw - SW_S17));
	}
}

/**********************************************************/
//@brief  MT9805_OWcheck MT9805断线检测函数
//@param   uint8_t ChipSize 菊链数量
//@return  none
/**********************************************************/
unsigned long MT9805E_OWcheck(uint8_t ChipSize, uint8_t VolCell)
{
	uint8_t chip;
	chip = ChipSize;
	unsigned long OwChekRlt = 0;
	long int Difference[18] = {0};

	if (chip > MAX_MT9805_CHIP_SIZE)
		return 0;

	for (uint8_t CH = 0; CH < VolCell; CH++)
	{
		Difference[CH] = MT9805DataBase[chip].CellPup1[CH] - MT9805DataBase[chip].CellPup0[CH];
	}

	for (uint8_t CH = 0; CH < VolCell - 1; CH++)
	{
		if (Difference[CH + 1] < -400)
		{
			OwChekRlt = 0x00000001 << (CH + 1);
		}
	}

	if (MT9805DataBase[chip].CellPup1[0] == 0)
	{
		OwChekRlt = 0x00000001 << 0;
	}

	if (MT9805DataBase[chip].CellPup0[17] == 0)
	{
		OwChekRlt = 0x00000001 << VolCell;
	}
	return OwChekRlt;
}

/***********************************************************************************************
 *
 * //@brief   MT9805_pec_calc MT9805校验函数，查表法
 * //@param    uint8_t *data：校验数组指针
 * //@param    uint8_t len：校验数组长度
 * //@return   uint16_t: 校验结果
 *
 ************************************************************************************************/
static uint16_t MT9805_pec_calc(uint8_t *data, uint8_t len)
{
	uint16_t remainder;
	uint16_t address;
	uint8_t i;
	remainder = 16; // PEC seed
	for (i = 0; i < len; i++)
	{
		address = ((remainder >> 7) ^ data[i]) & 0xff; // calculate PEC table address
		remainder = (remainder << 8) ^ PEC_Table[address];
	}
	return (remainder * 2); // The CRC15 has a 0 in the LSB so the final value must be multiplied by 2
}

/***********************************************************************************************
 * //@brief      MT9805_PollADC 转换状态查询
 * //@param      void
 * //@return     none
 * //@defgroup   发送状态查询指令 正在转换返回：0  转换完毕返回：1
 ************************************************************************************************/
void MT9805_PollADC(void)
{
	uint8_t mByte = 0;

	SPI_CS_LOW();
	SPI_WriteReadByte(PLADC_CMD[0]);
	SPI_WriteReadByte(PLADC_CMD[1]);
	SPI_WriteReadByte(PLADC_CMD[2]);
	SPI_WriteReadByte(PLADC_CMD[3]);

	do
	{
		mByte = SPI_WriteReadByte(0xFF);

	} while (!mByte);

	SPI_CS_HIGH();
}

/***********************************************************************************************
 * //@brief   MT9805_Cmd 清除电压寄存器内容
 * //@param    int ms: 需要延时的ms
 * //@return   none
 ************************************************************************************************/
static void MT9805_Cmd(uint8_t *pCmd)
{
	/* 发送配置指令 */
	SPI_CS_LOW();
	SPI_WriteReadByte(pCmd[0]);
	SPI_WriteReadByte(pCmd[1]);
	SPI_WriteReadByte(pCmd[2]);
	SPI_WriteReadByte(pCmd[3]);
	SPI_CS_HIGH();
}


static void default_ov_uv_limit(uint16_t* ov_limit, uint16_t* uv_limit)
{
	cmu_config_t* global_cfg = get_cmu_config();

	switch (global_cfg->cell_type)
	{
	case Ternary_lithium: /* 三元锂 */
		*ov_limit = 4150 * 10; /* 过压阈值4150mV，转到100uV */
		*uv_limit = 2950 * 10; /* 欠压阈值2950mV，转到100uV */
		/* code */
		break;
	
	case Lithium_Iron_Phosphate:
		*ov_limit = 3750 * 10; /* 过压阈值3750mV，转到100uV */
		*uv_limit = 2250 * 10; /* 欠压阈值2250mV，转到100uV */
		break;

	default:
		*ov_limit = 3750 * 10; /* 过压阈值3750mV，转到100uV */
		*uv_limit = 2250 * 10; /* 欠压阈值2250mV，转到100uV */
		break;
	}
}


/***********************************************************************************************
 *
 * //@brief   MT9805_GlobeVaribleInit MT9805软件数据初始化
 * //@param    none
 * //@return   none
 *
 ************************************************************************************************/
void MT9805_GlobeVaribleInit(uint8_t ChipSize)
{
	uint8_t chip = 0;

	uint16_t ov_limit;
	uint16_t uv_limit;

	default_ov_uv_limit(&ov_limit, &uv_limit);

	memcpy(&WCFG_A_buf[0], &WRCFGA_CMD[0], 4);
	memcpy(&WCFG_B_buf[0], &WRCFGB_CMD[0], 4);
	memcpy(&RCFG_A_buf[0], &RDCFGA_CMD[0], 4);
	memcpy(&RCFG_B_buf[0], &RDCFGB_CMD[0], 4);
	memcpy(&WRSCTRL_buf[0], &WRSCTRL_CMD[0], 4);
	memcpy(&RDSCTRL_buf[0], &RDSCTRL_CMD[0], 4);
	memcpy(&WPWM_S_buf[0], &WRPSB_CMD[0], 4);
	memcpy(&WPWM_buf[0], &WRPWM_CMD[0], 4);
	memcpy(&WPWM_S_buf[0], &WRPWMS_CMD[0], 4);
	memcpy(&RPWM_buf[0], &RDPWM_CMD[0], 4);
	memcpy(&RPWM_S_buf[0], &RDPWMS_CMD[0], 4);
	memcpy(&WCOMM_buf[0], &WRCOMM_CMD, 4);
	memcpy(&RCOMM_buf[0], &RDCOMM_CMD, 4);

	for (chip = 0; chip < ChipSize; chip++)
	{
		if (chip > MAX_MT9805_CHIP_SIZE)
			return;

		/*写配置指针分配*/
		MT9805DataBase[chip].ConfigureData_A = (MT9805Confg_A_TypeDef *)&WCFG_A_buf[4 + 8 * (ChipSize - chip - 1)];

		MT9805DataBase[chip].ConfigureData_A->ADCOPT = 0;
		MT9805DataBase[chip].ConfigureData_A->DTEN = 1;
		MT9805DataBase[chip].ConfigureData_A->REFON = 1;
		MT9805DataBase[chip].ConfigureData_A->GPIO1_5 = 0x1f;
		MT9805DataBase[chip].ConfigureData_A->VUV0_7 = uv_limit & 0xff; // 读取配置，初始化MT9805关于过压阈值和欠压阈值信息
		MT9805DataBase[chip].ConfigureData_A->VUV8_11 = uv_limit >> 8;
		MT9805DataBase[chip].ConfigureData_A->VOV0_3 = ov_limit & 0x0f;
		MT9805DataBase[chip].ConfigureData_A->VOV4_11 = ov_limit >> 4;
		MT9805DataBase[chip].ConfigureData_A->DCC1_8 = 0;
		MT9805DataBase[chip].ConfigureData_A->DCC9_12 = 0;
		MT9805DataBase[chip].ConfigureData_A->DCTO0_3 = 0;

		MT9805DataBase[chip].ConfigureData_B = (MT9805Confg_B_TypeDef *)&WCFG_B_buf[4 + 8 * (ChipSize - chip - 1)];
		MT9805DataBase[chip].ConfigureData_B->GPIO6_9 = 0x0f;
		MT9805DataBase[chip].ConfigureData_B->DCC13_16 = 0;
		MT9805DataBase[chip].ConfigureData_B->DCC17_18 = 0;
		MT9805DataBase[chip].ConfigureData_B->DCC0 = 0;
		MT9805DataBase[chip].ConfigureData_B->DTMEN = 0;
		MT9805DataBase[chip].ConfigureData_B->PS0_1 = 0;
		MT9805DataBase[chip].ConfigureData_B->FDRF = 0;
		MT9805DataBase[chip].ConfigureData_B->MUTE = 0;
		MT9805DataBase[chip].ConfigureData_B->CFGBR2 = 0;
		MT9805DataBase[chip].ConfigureData_B->CFGBR3 = 0;
		MT9805DataBase[chip].ConfigureData_B->CFGBR4 = 0;
		MT9805DataBase[chip].ConfigureData_B->CFGBR5 = 0;

		/*读配置指针分配*/
		MT9805DataBase[chip].ReConfigureDataA = (MT9805Confg_A_TypeDef *)&RCFG_A_buf[4 + 8 * chip];
		MT9805DataBase[chip].ReConfigureDataB = (MT9805Confg_B_TypeDef *)&RCFG_B_buf[4 + 8 * chip];

		/*写PWM指针分配*/
		MT9805DataBase[chip].Wconfigdata_PWM = (MT9805_PWM_TypeDef *)&WPWM_buf[4 + 8 * (ChipSize - chip - 1)];
		/*写PWMS指针分配*/
		MT9805DataBase[chip].Wconfigdata_PWMS = (MT9805_PWM_S_TypeDef *)&WPWM_S_buf[4 + 8 * (ChipSize - chip - 1)];

		/*读PWM指针分配*/
		MT9805DataBase[chip].Rconfigdata_PWM = (MT9805_PWM_TypeDef *)&RPWM_buf[4 + 8 * chip];
		/*读PWMS指针分配*/
		MT9805DataBase[chip].Rconfigdata_PWMS = (MT9805_PWM_S_TypeDef *)&RPWM_S_buf[4 + 8 * chip];

		/*SCTRL寄存器配置指针分配*/
		MT9805DataBase[chip].Wconfig_S = (MT9805_S_TypeDef *)&WRSCTRL_buf[4 + 8 * (ChipSize - chip - 1)];
		MT9805DataBase[chip].Rconfig_S = (MT9805_S_TypeDef *)&RDSCTRL_buf[4 + 8 * chip];

		/*写comm指针分配*/
		MT9805DataBase[chip].Comm = &WCOMM_buf[4 + 8 * (ChipSize - chip - 1)];
		/*读comm指针分配*/
		MT9805DataBase[chip].ReComm = &RCOMM_buf[4 + 8 * chip];

		/* 均衡总标志位 */
		MT9805DataBase[chip].BalanceSW = 0;
	}
}

/***********************************************************************************************
 * //@brief   MT9805_CmdOption MT9805 指令内容配置
 * //@param    uint8_t chipSize：菊花链芯片个数
 * //@return   none
 ************************************************************************************************/
void MT9805_CmdOption(MT9805_CmdType type, uint16_t MD, uint8_t PUP, uint8_t St, uint8_t DCP, uint8_t CHx)
{
	uint16_t CRC;
	uint8_t CMD[4];

	if (type == ADCV)
	{
		CMD[0] = 0x02 | (MD >> 8);
		CMD[1] = 0x60 | (MD & 0xff) | DCP | CHx;
	}
	else if (type == ADOW)
	{
		CMD[0] = 0x02 | (MD >> 8);
		CMD[1] = 0x28 | (MD & 0xff) | CHx | PUP | DCP;
	}
	else if (type == CVST)
	{
		CMD[0] = 0x02 | (MD >> 8);
		CMD[1] = 0x07 | (MD & 0xff) | CHx | St;
	}
	else if (type == ADOL)
	{
		CMD[0] = 0x02 | (MD >> 8);
		CMD[1] = 0x01 | (MD & 0xff) | DCP;
	}
	else if (type == ADAX)
	{
		CMD[0] = 0x04 | (MD >> 8);
		CMD[1] = 0x60 | (MD & 0xff) | CHx;
	}
	else if (type == ADAXD)
	{
		CMD[0] = 0x04 | (MD >> 8);
		CMD[1] = 0x00 | (MD & 0xff) | CHx;
	}
	else if (type == AXOW)
	{
		CMD[0] = 0x04 | (MD >> 8);
		CMD[1] = 0x10 | (MD & 0xff) | CHx | PUP;
	}
	else if (type == AXST)
	{
		CMD[0] = 0x04 | (MD >> 8);
		CMD[1] = 0x07 | (MD & 0xff) | St;
	}
	else if (type == ADSTAT)
	{
		CMD[0] = 0x04 | (MD >> 8);
		CMD[1] = 0x68 | (MD & 0xff) | CHx;
	}
	else if (type == ADSTATD)
	{
		CMD[0] = 0x04 | (MD >> 8);
		CMD[1] = 0x08 | (MD & 0xff) | CHx;
	}
	else if (type == STATST)
	{
		CMD[0] = 0x04 | (MD >> 8);
		CMD[1] = 0x0F | (MD & 0xff) | St;
	}
	else if (type == ADCVAX)
	{
		CMD[0] = 0x04 | (MD >> 8);
		CMD[1] = 0x6f | (MD & 0xff) | DCP;
	}
	else if (type == ADCVSC)
	{
		CMD[0] = 0x04 | (MD >> 8);
		CMD[1] = 0x67 | (MD & 0xff) | DCP;
	}
	else if (type == STSCTRL)
	{
		CMD[0] = 0x00;
		CMD[1] = 0x19;
	}
	else if (type == CLRSCTRL)
	{
		CMD[0] = 0x00;
		CMD[1] = 0x18;
	}
	else if (type == DIAGN)
	{
		CMD[0] = 0x07;
		CMD[1] = 0x15;
	}
	else if (type == MUTE)
	{
		CMD[0] = 0x00;
		CMD[1] = 0x28;
	}
	else if (type == UNMUTE)
	{
		CMD[0] = 0x00;
		CMD[1] = 0x29;
	}
	else if (type == READ_CFGA)
	{
		CMD[0] = 0x00;
		CMD[1] = 0x02;
	}
	else if (type == READ_CFGB)
	{
		CMD[0] = 0x00;
		CMD[1] = 0x26;
	}
	else
	{
		return;
	}

	/* 计算cmd的PEC */
	CRC = MT9805_pec_calc(&CMD[0], 2);
	CMD[2] = (CRC >> 8) & 0xff;
	CMD[3] = (CRC >> 0) & 0xff;

	/* 发送指令 */
	MT9805_Cmd(CMD);
}

/***********************************************************************************************
 *
 * //@brief   MT9805_Awake MT9805 spi唤醒
 * //@param    uint8_t chipSize：菊花链芯片个数
 * //@return   none
 *
 ************************************************************************************************/
void MT9805_Awake(uint8_t ChipSize)
{
	uint8_t chip;
	chip = ChipSize * 2;
	while (chip--)
	{
		SPI_CS_LOW();
		SPI_WriteReadByte(0xff);
		SPI_CS_HIGH();
	}
}

void MT9805_Config_Register_COMM_Read(uint8_t ChipSize)
{
	uint8_t i;
	uint16_t MsgPec;
	SPI_CS_LOW();
	/* 读配置指令 */
	SPI_WriteReadByte(RCOMM_buf[0]);
	SPI_WriteReadByte(RCOMM_buf[1]);
	SPI_WriteReadByte(RCOMM_buf[2]);
	SPI_WriteReadByte(RCOMM_buf[3]);
	/* 读配置内容 */
	for (i = 4; i < (4 + ChipSize * 8); i++)
	{
		RCOMM_buf[i] = SPI_WriteReadByte(0xff);
	}

	for (uint8_t chip = 0; chip < ChipSize; chip++)
	{
		MsgPec = (uint16_t)RCOMM_buf[4 + 8 * chip + 6] * 256 + RCOMM_buf[4 + 8 * chip + 7];
		if (MsgPec != MT9805_pec_calc(&RCOMM_buf[4 + 8 * chip], 6))
		{
			MT9805DataErrorFlag[chip].ConfigAPec++;
		}
	}
	SPI_CS_HIGH();
}

void MT9805_Config_Register_SCTRL_Read(uint8_t ChipSize)
{
	uint8_t i;
	uint16_t MsgPec;

	SPI_CS_LOW();
	/* 读配置指令 */
	SPI_WriteReadByte(RDSCTRL_buf[0]);
	SPI_WriteReadByte(RDSCTRL_buf[1]);
	SPI_WriteReadByte(RDSCTRL_buf[2]);
	SPI_WriteReadByte(RDSCTRL_buf[3]);
	/* 读配置内容 */
	for (i = 4; i < (4 + ChipSize * 8); i++)
	{
		RDSCTRL_buf[i] = SPI_WriteReadByte(0xff);
	}

	for (uint8_t chip = 0; chip < ChipSize; chip++)
	{
		MT9805DataErrorFlag[chip].SConfigPec = 0;
		MsgPec = (uint16_t)RDSCTRL_buf[4 + 8 * chip + 6] * 256 + RDSCTRL_buf[4 + 8 * chip + 7];
		if (MsgPec != MT9805_pec_calc(&RDSCTRL_buf[4 + 8 * chip], 6))
		{
			MT9805DataErrorFlag[chip].SConfigPec++;
		}
	}
	SPI_CS_HIGH();
}

void MT9805_Config_Register_PWMS_Read(uint8_t ChipSize)
{
	uint8_t i;
	uint16_t MsgPec;

	SPI_CS_LOW();
	/* 读配置指令 */
	SPI_WriteReadByte(RPWM_S_buf[0]);
	SPI_WriteReadByte(RPWM_S_buf[1]);
	SPI_WriteReadByte(RPWM_S_buf[2]);
	SPI_WriteReadByte(RPWM_S_buf[3]);
	/* 读配置内容 */
	for (i = 4; i < (4 + ChipSize * 8); i++)
	{
		RPWM_S_buf[i] = SPI_WriteReadByte(0xff);
	}

	for (uint8_t chip = 0; chip < ChipSize; chip++)
	{
		MT9805DataErrorFlag[chip].PwmsConfigPec = 0;
		MsgPec = (uint16_t)RPWM_S_buf[4 + 8 * chip + 6] * 256 + RPWM_S_buf[4 + 8 * chip + 7];
		if (MsgPec != MT9805_pec_calc(&RPWM_S_buf[4 + 8 * chip], 6))
		{
			MT9805DataErrorFlag[chip].PwmsConfigPec++;
		}
	}
	SPI_CS_HIGH();
}

void MT9805_Config_Register_PWM_Read(uint8_t ChipSize)
{
	uint8_t i;
	uint16_t MsgPec;

	SPI_CS_LOW();
	/* 读配置指令 */
	SPI_WriteReadByte(RPWM_buf[0]);
	SPI_WriteReadByte(RPWM_buf[1]);
	SPI_WriteReadByte(RPWM_buf[2]);
	SPI_WriteReadByte(RPWM_buf[3]);
	/* 读配置内容 */
	for (i = 4; i < (4 + ChipSize * 8); i++)
	{
		RPWM_buf[i] = SPI_WriteReadByte(0xff);
	}

	for (uint8_t chip = 0; chip < ChipSize; chip++)
	{
		MT9805DataErrorFlag[chip].PwmConfigPec = 0;
		MsgPec = (uint16_t)RPWM_buf[4 + 8 * chip + 6] * 256 + RPWM_buf[4 + 8 * chip + 7];
		if (MsgPec != MT9805_pec_calc(&RPWM_buf[4 + 8 * chip], 6))
		{
			MT9805DataErrorFlag[chip].PwmConfigPec++;
		}
	}

	SPI_CS_HIGH();
}

void MT9805_Config_Register_COMM_Write(uint8_t ChipSize)
{
	uint8_t chip;
	uint8_t i;
	uint16_t crc;
	/*计算PEC,每次需要重新计算，config可能被别的数据修改*/
	for (chip = 0; chip < ChipSize; chip++)
	{
		crc = MT9805_pec_calc(&WCOMM_buf[4 + 8 * chip], 6);
		WCOMM_buf[4 + 8 * chip + 6] = (crc >> 8) & 0x00ff;
		WCOMM_buf[4 + 8 * chip + 7] = (crc) & 0x00ff;
	}

	/* 发送配置指令 */
	SPI_CS_LOW();
	for (i = 0; i < (4 + ChipSize * 8); i++)
	{
		SPI_WriteReadByte(WCOMM_buf[i]);
	}
	SPI_CS_HIGH();
}

/***********************************************************************************************
 *
 * //@brief    Compare_CFRG_A 比较配置寄存器
 * //@param    uint8_t ChipSize 菊链芯片的个数
 * //@return   none
 * //@defgroup 对CFGA的写入数据和读取数据比较，GPIO状态和PEC码值除外
 ************************************************************************************************/
void Compare_CFRG_A(uint8_t ChipSize)
{
	uint8_t chip;
	uint8_t Data_num;

	MT9805_Awake(ChipSize);
	MT9805_Awake(ChipSize); // 多次唤醒以稳定运行IC
	MT9805_delayMS(1);
	MT9805_Config_Register_A_Write(ChipSize);
	MT9805_delayMS(1);

	MT9805_Awake(ChipSize);
	MT9805_delayMS(1);
	MT9805_Config_Register_A_Read(ChipSize);
	MT9805_delayMS(10);
	for (chip = 0; chip < ChipSize; chip++)
	{
		MT9805DataErrorFlag[chip].ConfigAData = 0;
		if (chip > MAX_MT9805_CHIP_SIZE)
			return;

		for (Data_num = 0; Data_num < 6; Data_num++)
		{
			if (Data_num == 0)
			{
				// DEMO的CFGA0的高5位是GPIO引脚状态，受外部电平影响，会存在写入的值和返回的值不一样的情况，
				// DEMO的GPIO1/2用作控制，需要比较下，因此与1f剔除其他GPIO再做比较
				if ((WCFG_A_buf[4 + 8 * (ChipSize - chip - 1) + Data_num] & 0x07) != (RCFG_A_buf[4 + 8 * chip + Data_num] & 0x07))
					MT9805DataErrorFlag[chip].ConfigAData++;
			}
			else
			{
				if (WCFG_A_buf[4 + 8 * (ChipSize - chip - 1) + Data_num] != RCFG_A_buf[4 + 8 * chip + Data_num])
					MT9805DataErrorFlag[chip].ConfigAData++;
			}
		}
	}
}

/***********************************************************************************************
 * //@brief    Compare_CFRG_B 比较配置寄存器B
 * //@param    uint8_t ChipSize 菊链芯片的个数
 * //@return   none
 * //@defgroup 对CFGB的写入数据和读取数据比较，GPIO状态和PEC码值除外
 ************************************************************************************************/
void Compare_CFRG_B(uint8_t ChipSize)
{
	uint8_t chip;
	uint8_t Data_num;

	MT9805_Awake(ChipSize);
	MT9805_Config_Register_B_Write(ChipSize);

	MT9805_Awake(ChipSize);
	MT9805_Config_Register_B_Read(ChipSize);

	for (chip = 0; chip < ChipSize; chip++)
	{
		if (chip > MAX_MT9805_CHIP_SIZE)
			return;
		MT9805DataErrorFlag[chip].ConfigBData = 0;
		for (Data_num = 0; Data_num < 6; Data_num++)
		{
			if (Data_num == 0)
			{
				// CFGB0的低四位是GPIO引脚状态，受外部电平影响，会存在写入的值和返回的值不一样的情况，与f0剔除GPIO再做比较
				if ((WCFG_B_buf[4 + 8 * (ChipSize - chip - 1) + Data_num] & 0xf0) != (RCFG_B_buf[4 + 8 * chip + Data_num] & 0xf0))
					MT9805DataErrorFlag[chip].ConfigBData++;
			}
			else
			{
				if (WCFG_B_buf[4 + 8 * (ChipSize - chip - 1) + Data_num] != RCFG_B_buf[4 + 8 * chip + Data_num])
					MT9805DataErrorFlag[chip].ConfigBData++;
			}
		}
	}
}

/***********************************************************************************************
 *
 * //@brief    Compare_COMM 比较COMM寄存器
 * //@param    uint8_t ChipSize 菊链芯片的个数
 * //@return   none
 *
 ************************************************************************************************/
void Compare_COMM(uint8_t ChipSize)
{

	uint8_t chip;
	uint8_t Data_num;

	MT9805_Awake(ChipSize);
	MT9805_Config_Register_COMM_Write(ChipSize);
	MT9805_Awake(ChipSize);
	MT9805_Config_Register_COMM_Read(ChipSize);

	for (chip = 0; chip < ChipSize; chip++)
	{
		if (chip > MAX_MT9805_CHIP_SIZE)
			return;
		MT9805DataErrorFlag[chip].CommConfigData = 0;
		for (Data_num = 0; Data_num < 8; Data_num++)
		{
			if (WCOMM_buf[4 + 8 * (ChipSize - chip - 1) + Data_num] != RCOMM_buf[4 + 8 * chip + Data_num])
				MT9805DataErrorFlag[chip].CommConfigData++;
		}
	}
}

void STCOMM_IIC_SPI(uint8_t ChipSize)
{
	uint8_t cmd[4];
	uint8_t i;

	volatile uint16_t CRC;
	cmd[0] = 0x07;
	cmd[1] = 0x23;

	/* 计算校验 */
	CRC = MT9805_pec_calc(&cmd[0], 2);
	cmd[2] = (CRC >> 8) & 0xff;
	cmd[3] = (CRC >> 0) & 0xff;

	/* 发送配置指令 */
	SPI_CS_LOW();
	for (i = 0; i < sizeof(cmd); i++)
	{
		SPI_WriteReadByte(cmd[i]);
	}
	for (i = 0; i < 9; i++)
	{
		SPI_WriteReadByte(0xff);
	}

	SPI_CS_HIGH();
}

void MT9805_Clear_Collecting_registers(MT9805_CLEAR_REGISTER Register)
{
	switch (Register)
	{
	case Voltage_Register:
		MT9805_Awake(MAX_MT9805_CHIP_SIZE);
		MT9805_Cmd((uint8_t *)CLRCELL_CMD);
		break;
	case Temperature_Register:
		MT9805_Awake(MAX_MT9805_CHIP_SIZE);
		MT9805_Cmd((uint8_t *)CLRAUX_CMD);
		break;
	case Status_Register:
		MT9805_Awake(MAX_MT9805_CHIP_SIZE);
		MT9805_Cmd((uint8_t *)CLRSTAT_CMD);
		break;
	case S_Register:
		MT9805_Awake(MAX_MT9805_CHIP_SIZE);
		MT9805_Cmd((uint8_t *)CLRSCTRL_CMD);
		break;
	default:
		break;
	}
}

void MT9805_OwCheck_A_D(uint8_t cellSize, uint16_t *pPupUpVolt, uint16_t *pPupDownVolt, uint32_t *pOwChckRlt)
{
	uint8_t cell;
	volatile uint16_t delta;

	(*pOwChckRlt) = 0xffffffff;
	for (cell = 0; cell < cellSize; cell++)
	{
		if (0 == pPupUpVolt[cell])
		{
			if (cell == 0)
			{
				if (pPupDownVolt[cell] == 0)
				{
					(*pOwChckRlt) &= (~(0x00000001 << 0));
				}
				else
				{
					(*pOwChckRlt) &= (~(0x00000001 << 1));
				}
			}
			/* C18 特殊检测逻辑 */
			else if (cell == (cellSize - 1))
			{
				if (pPupDownVolt[cell] == 0)
				{
					(*pOwChckRlt) &= (~(0x00000001 << cellSize));
				}
			}
			else
			{
				/* 连续2个0 */
				if (0 == pPupUpVolt[cell + 1])
				{
					if ((cell + 1) == (cellSize - 1))
					{
						(*pOwChckRlt) &= (~(0x00000001 << (cellSize)));
					}
					else
					{
						(*pOwChckRlt) &= (~(0x00000001 << (cell + 1)));
					}
					break;
				}

				delta = pPupUpVolt[cell - 1] > pPupDownVolt[cell - 1] ? (pPupUpVolt[cell - 1] - pPupDownVolt[cell - 1]) : (pPupDownVolt[cell - 1] - pPupUpVolt[cell - 1]);
				if (delta < 100)
				{
					(*pOwChckRlt) &= (~(0x00000001 << (cell + 1)));
					break;
				}

				delta = pPupUpVolt[cell + 1] > pPupDownVolt[cell + 1] ? (pPupUpVolt[cell + 1] - pPupDownVolt[cell + 1]) : (pPupDownVolt[cell + 1] - pPupUpVolt[cell + 1]);
				if (delta < 100)
				{
					(*pOwChckRlt) &= (~(0x00000001 << (cell)));
					break;
				}
			}
		}
	}

	/* C17 特殊检测逻辑 <800mv*/
	if ((*pOwChckRlt & (0x00000001 << (cellSize - 1))) != 0)
	{
		if ((pPupUpVolt[cellSize - 2] > 10000 + pPupDownVolt[cellSize - 2]) && (pPupUpVolt[cellSize - 1] + 10000 < pPupDownVolt[cellSize - 1]))
		{
			*pOwChckRlt &= (~(0x00000001 << (cellSize - 1)));
		}
		else if ((pPupUpVolt[cellSize - 2] > 10000 + pPupDownVolt[cellSize - 2]) && (0 == pPupDownVolt[cellSize - 1]))
		{
			*pOwChckRlt &= (~(0x00000001 << (cellSize - 1)));
		}
	}
}
