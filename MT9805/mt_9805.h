#ifndef _MT_9805_H
#define _MT_9805_H

#include <stdint.h>

/*The number of ICs in the daisy chain*/
#define MAX_MT9805_CHIP_SIZE 1
#define DEMO_NTC_SIZE 8

/*STATUS REGISTER MASK*/
#define STA_REG_COV_MASK(x) (0x02 << ((x % 4) * 2))
#define STA_REG_CUV_MASK(x) (0x01 << ((x % 4) * 2))
#define STA_REGB_REV(x) ((x >> 4) & 0x0f)
#define STA_REGB_RSVD(x) ((x >> 2) & 0x03)
#define STA_REGB_MUXFAIL(x) ((x >> 1) & 0x01)
#define STA_REGB_THSD(x) ((x >> 0) & 0x01)

/*MT9805 COMM FLAG*/
#define MT9805_ICOM_START 0x60
#define MT9805_ICOM_STOP 0x10
#define MT9805_ICOM_BLANK 0x00
#define MT9805_FCOM_NO_TRANS 0x07
#define MT9805_FCOM_ACK 0x00
#define MT9805_FCOM_NACK 0x08
#define MT9805_FCOM_NACK_STOP 0x09
/*MD BIT*/
#define CMD_BITS_MD_422_1K (0x0000 << 7)
#define CMD_BITS_MD_27K_14K (0x0001 << 7)
#define CMD_BITS_MD_7K_3K (0x0002 << 7)
#define CMD_BITS_MD_26_2K (0x0003 << 7)
/*DCP BIT*/
#define CMD_BITS_DCP_0 0x00
#define CMD_BITS_DCP_1 0x80
/*PUP BIT*/
#define CMD_BITS_PUP_0 (0x00 << 6)
#define CMD_BITS_PUP_1 (0x01 << 6)
/*ST BIT*/
#define CMD_BITS_ST_1 (0x01 << 5)
#define CMD_BITS_ST_2 (0x02 << 5)
/*ADCV CH BIT*/
#define CMD_BITS_CH_ALL 0x00
#define CMD_BITS_CH_1_7_13 0x01
#define CMD_BITS_CH_2_8_14 0x02
#define CMD_BITS_CH_3_9_15 0x03
#define CMD_BITS_CH_4_10_16 0x04
#define CMD_BITS_CH_5_11_17 0x05
#define CMD_BITS_CH_6_12_18 0x06
/*ADAX CHG BIT*/
#define CMD_BITS_CHG_1to9_2ndREF 0x00
#define CMD_BITS_CHG_1_6 0x01
#define CMD_BITS_CHG_2_7 0x02
#define CMD_BITS_CHG_3_8 0x03
#define CMD_BITS_CHG_4_9 0x04
#define CMD_BITS_CHG_5 0x05
#define CMD_BITS_CHG_2ndREF 0x06
/*STATUS CHST BIT*/
#define CMD_BITS_CHST_SC_ITMP_VA_VD 0x00
#define CMD_BITS_CHST_SC 0x01
#define CMD_BITS_CHST_ITMP 0x02
#define CMD_BITS_CHST_VA 0x03
#define CMD_BITS_CHST_VD 0x04


extern uint16_t ADCOPT_MD_MAPPER[8][2];

typedef enum
{
	MT9805_GPIO_1 = 0,
	MT9805_GPIO_2,
	MT9805_GPIO_3,
	MT9805_GPIO_4,
	MT9805_GPIO_5,
	MT9805_GPIO_6,
	MT9805_GPIO_7,
	MT9805_GPIO_8,
	MT9805_GPIO_9,
} MT9805_GPIO_VAL;

typedef enum
{
	ADREG_A_Group = 0,
	ADREG_B_Group,
	ADREG_C_Group,
	ADREG_D_Group,
	ADREG_E_Group,
	ADREG_F_Group,
	ADREG_ALL_Group
} MT9805_AdcValGroup;

typedef enum
{
	AUXREG_A_Group = 0,
	AUXREG_B_Group,
	AUXREG_C_Group,
	AUXREG_D_Group,
	AUXREG_ALL_Group
} MT9805_AuxGroup;

typedef enum
{
	STAREG_A_Group = 0,
	STAREG_B_Group,
	STAREG_ALL_Group
} MT9805_StatGroup;

typedef enum
{
	CFGREG_A_Group = 0,
	CFGREG_B_Group,
	PWM_Group,
	PWMS_Group,
	S_Group,
} MT9805_ConfgGroup;

typedef enum
{
	ADCOPT_MD_27KHZ = 0,
	ADCOPT_MD_14KHZ,
	ADCOPT_MD_7KHZ,
	ADCOPT_MD_3KHZ,
	ADCOPT_MD_2KHZ,
	ADCOPT_MD_1KHZ,
	ADCOPT_MD_422HZ,
	ADCOPT_MD_26HZ
} MT9805_ADC_Freq;

typedef struct
{
	uint8_t ADCOPT : 1;
	uint8_t DTEN : 1;
	uint8_t REFON : 1;
	uint8_t GPIO1_5 : 5;
	uint8_t VUV0_7 : 8;
	uint8_t VUV8_11 : 4;
	uint8_t VOV0_3 : 4;
	uint8_t VOV4_11 : 8;
	uint8_t DCC1_8 : 8;
	uint8_t DCC9_12 : 4;
	uint8_t DCTO0_3 : 4;
} MT9805Confg_A_TypeDef;

typedef struct
{
	uint8_t GPIO6_9 : 4;
	uint8_t DCC13_16 : 4;
	uint8_t DCC17_18 : 2;
	uint8_t DCC0 : 1;
	uint8_t DTMEN : 1;
	uint8_t PS0_1 : 2;
	uint8_t FDRF : 1;
	uint8_t MUTE : 1;
	uint8_t CFGBR2 : 8;
	uint8_t CFGBR3 : 8;
	uint8_t CFGBR4 : 8;
	uint8_t CFGBR5 : 8;
} MT9805Confg_B_TypeDef;

typedef struct
{
	uint8_t PWM1 : 4;
	uint8_t PWM2 : 4;
	uint8_t PWM3 : 4;
	uint8_t PWM4 : 4;
	uint8_t PWM5 : 4;
	uint8_t PWM6 : 4;
	uint8_t PWM7 : 4;
	uint8_t PWM8 : 4;
	uint8_t PWM9 : 4;
	uint8_t PWM10 : 4;
	uint8_t PWM11 : 4;
	uint8_t PWM12 : 4;
} MT9805_PWM_TypeDef;

typedef struct
{
	uint8_t PWM13 : 4;
	uint8_t PWM14 : 4;
	uint8_t PWM15 : 4;
	uint8_t PWM16 : 4;
	uint8_t PWM17 : 4;
	uint8_t PWM18 : 4;
	uint8_t SCTL13 : 4;
	uint8_t SCTL14 : 4;
	uint8_t SCTL15 : 4;
	uint8_t SCTL16 : 4;
	uint8_t SCTL17 : 4;
	uint8_t SCTL18 : 4;
} MT9805_PWM_S_TypeDef;

typedef struct
{
	uint8_t SCTL1 : 4;
	uint8_t SCTL2 : 4;
	uint8_t SCTL3 : 4;
	uint8_t SCTL4 : 4;
	uint8_t SCTL5 : 4;
	uint8_t SCTL6 : 4;
	uint8_t SCTL7 : 4;
	uint8_t SCTL8 : 4;
	uint8_t SCTL9 : 4;
	uint8_t SCTL10 : 4;
	uint8_t SCTL11 : 4;
	uint8_t SCTL12 : 4;
} MT9805_S_TypeDef;

typedef struct
{
	uint16_t VoltageData[18];
	uint16_t STATST[6];
	uint16_t CVST[18];
	uint16_t AXST[12];
	uint16_t CellPup1[18];
	uint16_t CellPup0[18];
	uint16_t IIC_COMM[3];
	uint16_t GPIO_Voltage[9];
	uint8_t ntcTemp[DEMO_NTC_SIZE];
	uint16_t REF;
	uint16_t RSVD1;
	uint8_t *SCTLX_REG;
	MT9805Confg_A_TypeDef *ConfigureData_A;
	MT9805Confg_B_TypeDef *ConfigureData_B;
	MT9805Confg_A_TypeDef *ReConfigureDataA;
	MT9805Confg_B_TypeDef *ReConfigureDataB;
	MT9805_PWM_TypeDef *Wconfigdata_PWM;
	MT9805_PWM_S_TypeDef *Wconfigdata_PWMS;
	MT9805_PWM_TypeDef *Rconfigdata_PWM;
	MT9805_PWM_S_TypeDef *Rconfigdata_PWMS;
	MT9805_S_TypeDef *Wconfig_S;
	MT9805_S_TypeDef *Rconfig_S;
	uint8_t *Comm;
	uint8_t *ReComm;
	uint16_t SOC;
	uint16_t ITMP;
	uint16_t VA;
	uint16_t VD;
	uint32_t CxOV;
	uint32_t CxUV;
	uint16_t ID;
	uint8_t REV_RSVD_MUXFAIL_THSD;
	uint8_t MUXFAIL;
	uint8_t BalanceSW;
	uint8_t *configdata_S;
	uint8_t *Rconfigdata_S;
	uint8_t *configdata_PWM;
	uint8_t *configdata_PWMS;
	uint32_t owChekRlt;

} MT9805DataPackageTypeDef;

typedef enum
{
	SW_AllOn = 1,
	SW_AllOff,
	SW_S1,
	SW_S2,
	SW_S3,
	SW_S4,
	SW_S5,
	SW_S6,
	SW_S7,
	SW_S8,
	SW_S9,
	SW_S10,
	SW_S11,
	SW_S12,
	SW_S13,
	SW_S14,
	SW_S15,
	SW_S16,
	SW_S17,
	SW_S18,
	DCC_0,
} MT9805_BalanceSW;

typedef enum
{
	ADCV = 0,
	ADOW,
	CVST,
	ADOL,
	ADAX,
	ADAXD,
	AXOW,
	AXST,
	ADSTAT,
	ADSTATD,
	STATST,
	ADCVAX,
	ADCVSC,
	STSCTRL,
	CLRSCTRL,
	DIAGN,
	MUTE,
	UNMUTE,
	READ_CFGA,
	READ_CFGB
} MT9805_CmdType;

typedef enum
{
	DCT0_30s = 0x10,
	DCT0_1min = 0x20,
	DCT0_2min = 0x30,
	DCT0_3min = 0x40,
	DCT0_4min = 0x50,
	DCT0_5min = 0x60,
	DCT0_10min = 0x70,
	DCT0_15min = 0x80,
	DCT0_20min = 0x90,
	DCT0_30min = 0xa0,
	DCT0_40min = 0xb0,
	DCT0_60min = 0xc0,
	DCT0_75min = 0xd0,
	DCT0_90min = 0xe0,
	DCT0_120min = 0xf0
} MT9805_DCT0_VAL;

typedef enum
{
	PWM_0 = 0,
	PWM_100 = 0xf,
	PWM_93_3 = 0xe,
	PWM_86_7 = 0xd,
	PWM_80 = 0xc,
	PWM_73_3 = 0xb,
	PWM_66_7 = 0xa,
	PWM_60 = 0x9,
	PWM_53_3 = 0x8,
	PWM_46_7 = 0x7,
	PWM_40 = 0x6,
	PWM_33_3 = 0x5,
	PWM_26_7 = 0x4,
	PWM_20 = 0x3,
	PWM_13_3 = 0x2,
	PWM_6_7 = 0x1
} MT9805_PWM_VAL;

typedef enum
{
	Voltage_Register,
	Temperature_Register,
	Status_Register,
	S_Register,
} MT9805_CLEAR_REGISTER;

typedef enum
{
	S_0 = 0, // S连续高电平
	S_1 = 0x1,
	S_2 = 0x2,
	S_3 = 0x3,
	S_4 = 0x4,
	S_5 = 0x5,
	S_6 = 0x6,
	S_7 = 0x7,
	S_8 = 0x8, // S连续低电平
} MT9805_S_VAL;

typedef enum
{
	DTEN_CLOSE = 0,
	DTEN_OPEN,
} MT9805_DTMENBIT;

typedef enum
{
	REFON_DISABLE = 0,
	REFON_EN,
} MT9805_REFONBIT;

typedef enum
{
	ADCOPT_0 = 0,
	ADCOPT_1,
} MT9805_ADCOPTBIT;

typedef enum
{
	GPIOx_0 = 0,
	GPIOx_1,
} MT9805_GPIOBIT;

typedef enum
{
	FDRF_0,
	FDRF_1, // 强制数字冗余诊断
} MT9805_FDRFBIT;

typedef enum
{
	PS_00 = 0,
	PS_01,
	PS_10,
	PS_11
} MT9805_PSBIT;

typedef struct
{
	uint8_t ConfigAData; // 0
	uint8_t ConfigBData;
	uint8_t ConfigAPec;
	uint8_t ConfigBPec;
	uint8_t VolConfigAPec;
	uint8_t VolConfigBPec;
	uint8_t VolConfigCPec;
	uint8_t VolConfigDPec;
	uint8_t VolConfigEPec;
	uint8_t VolConfigFPec;
	uint8_t AuxConfigAPec;
	uint8_t AuxConfigBPec;
	uint8_t AuxConfigCPec;
	uint8_t AuxConfigDPec;
	uint8_t StatusConfigAPec;
	uint8_t StatusConfigBPec;
	uint8_t SConfigData;
	uint8_t SConfigPec;
	uint8_t PwmConfigData;
	uint8_t PwmsConfigData;
	uint8_t CommConfigData;
	uint8_t PwmConfigPec;
	uint8_t PwmsConfigPec;
	uint8_t CommConfigPec; // 21
								 /* data */
} MT9805DATAERRORFLAG;

/*Modify MT9805 to write register pointer position*/
void MT9805_Set_DTMEN(uint8_t ChipSize, MT9805_DTMENBIT val);
void MT9805_Set_PS(uint8_t ChipSize, MT9805_PSBIT val);
void MT9805_Set_REFON(uint8_t ChipSize, MT9805_REFONBIT val);
void MT9805_Set_FDRF(uint8_t ChipSize, MT9805_FDRFBIT val);
void MT9805_Set_VOV(uint8_t ChipSize, uint32_t val);
void MT9805_Set_VUV(uint8_t ChipSize, uint32_t val);
void MT9805_Set_GPIOX(uint8_t chip, MT9805_GPIO_VAL gpio, MT9805_GPIOBIT val);
void MT9805_Set_DCTO(uint8_t chip, MT9805_DCT0_VAL val);
void MT9805_Set_S(uint8_t ChipSize, MT9805_BalanceSW CH, MT9805_S_VAL VAL);
void MT9805_Set_PWM(uint8_t ChipSize, MT9805_BalanceSW CH, MT9805_PWM_VAL VAL);
void MT9805_Set_ADCOPT(uint8_t ChipSize, uint8_t val);
void MT9805_Set_DCC(uint8_t Chip, MT9805_BalanceSW sw);

void MT9805_Close_Balance_Channel(uint8_t ChipSize, MT9805_BalanceSW sw);

/*MT9805 ADC conversion status query waiting*/
void MT9805_PollADC(void);

/*Initialize MT9805 to write register related parameters*/
void MT9805_GlobeVaribleInit(uint8_t ChipSize);

/*Start MT9805 ADC conversion*/
void MT9805_CmdOption(MT9805_CmdType type, uint16_t MD, uint8_t PUP, uint8_t St, uint8_t DCP, uint8_t CHx);

/*MT9805 wake-up*/
void MT9805_Awake(uint8_t ChipSize);

/*Comparison of MT9805 Writeable Register Configuration*/
void Compare_CFRG_A(uint8_t ChipSize);
void Compare_CFRG_B(uint8_t ChipSize);
void Compare_COMM(uint8_t ChipSize);

/*Activate MT9805 GPIO Reuse I2C Function Transmission*/
void STCOMM_IIC_SPI(uint8_t ChipSize);

/*Configure MT9805 to be able to write to registers*/
void MT9805_Config_Register_A_Write(uint8_t ChipSize);
void MT9805_Config_Register_B_Write(uint8_t ChipSize);
void MT9805_Config_Register_COMM_Write(uint8_t ChipSize);
void MT9805_Config_Register_SCTRL_Write(uint8_t ChipSize);
void MT9805_Config_Register_PWMS_Write(uint8_t ChipSize);
void MT9805_Config_Register_PWM_Write(uint8_t ChipSize);

/*Read MT9805 and write to register*/
void MT9805_Config_Register_A_Read(uint8_t ChipSize);
void MT9805_Config_Register_B_Read(uint8_t ChipSize);
void MT9805_Config_Register_COMM_Read(uint8_t ChipSize);
void MT9805_Config_Register_SCTRL_Read(uint8_t ChipSize);
void MT9805_Config_Register_PWMS_Read(uint8_t ChipSize);
void MT9805_Config_Register_PWM_Read(uint8_t ChipSize);

/*Read MT9805 temperature register*/
void MT9805_Read_AuxReg(uint8_t ChipSize, MT9805_AuxGroup group);

/*Read MT9805 status register*/
void MT9805_Read_StaReg(uint8_t ChipSize, MT9805_StatGroup group);

/*Read MT9805 voltage register*/
void MT9805_Read_VolReg(uint8_t ChipSize, MT9805_AdcValGroup group);

/*Read overlapping measurement results*/
void MT9805_Read_PDOL(uint8_t ChipSize, MT9805_AdcValGroup group);

/*Clear MT9805 acquisition value register*/
void MT9805_Clear_Collecting_registers(MT9805_CLEAR_REGISTER Register);

/*Wire breakage detection function before MT9805E version*/
void MT9805_OwCheck_A_D(uint8_t cellSize, uint16_t *pPupUpVolt, uint16_t *pPupDownVolt, uint32_t *pOwChckRlt);

/*MT9805E version after the disconnection detection function*/
unsigned long MT9805E_OWcheck(uint8_t ChipSize, uint8_t VolCell);

extern MT9805DataPackageTypeDef MT9805DataBase[MAX_MT9805_CHIP_SIZE];
extern MT9805DATAERRORFLAG MT9805DataErrorFlag[MAX_MT9805_CHIP_SIZE];
extern uint8_t isochipSize;


#endif
