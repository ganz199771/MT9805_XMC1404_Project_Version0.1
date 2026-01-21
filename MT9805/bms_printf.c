
#include "bms_printf.h"
#include "app.h"
#include "stdio.h"

uint8_t ntcTemp[DEMO_NTC_SIZE]; /* ƫ��+40 */

/***********************************************************************************************
 *
 * //@brief    Print9805_PWM PWM�Ĵ���ֵ��ӡ����
 * //@param    uint8_t ChipSize: ������оƬ����
 * //@param    MT9805_ConfgGroup group: PWM�Ĵ�����
 * //@return   none
 *
 ************************************************************************************************/
void Print9805_PWM(uint8_t ChipSize, MT9805_ConfgGroup group)
{
    uint8_t chip;

    for (chip = 0; chip < ChipSize; chip++)
    {
        printf("\n*****Chip-%d*****\n", chip + 1);
        if (group == PWM_Group)
        {
            printf("PWM1:%x  ", MT9805DataBase[chip].Rconfigdata_PWM->PWM1);
            printf("PWM2:%x  ", MT9805DataBase[chip].Rconfigdata_PWM->PWM2);
            printf("PWM3:%x  ", MT9805DataBase[chip].Rconfigdata_PWM->PWM3);
            printf("PWM4:%x  ", MT9805DataBase[chip].Rconfigdata_PWM->PWM4);
            printf("PWM5:%x  ", MT9805DataBase[chip].Rconfigdata_PWM->PWM5);
            printf("PWM6:%x  ", MT9805DataBase[chip].Rconfigdata_PWM->PWM6);
            printf("PWM7:%x  ", MT9805DataBase[chip].Rconfigdata_PWM->PWM7);
            printf("PWM8:%x  ", MT9805DataBase[chip].Rconfigdata_PWM->PWM8);
            printf("PWM9:%x  ", MT9805DataBase[chip].Rconfigdata_PWM->PWM9);
            printf("PWM10:%x  ", MT9805DataBase[chip].Rconfigdata_PWM->PWM10);
            printf("PWM11:%x  ", MT9805DataBase[chip].Rconfigdata_PWM->PWM11);
            printf("PWM12:%x  ", MT9805DataBase[chip].Rconfigdata_PWM->PWM12);
        }
        else if (group == PWMS_Group)
        {
            printf("PWM13:%x  ", MT9805DataBase[chip].Rconfigdata_PWMS->PWM13);
            printf("PWM14:%x  ", MT9805DataBase[chip].Rconfigdata_PWMS->PWM14);
            printf("PWM15:%x  ", MT9805DataBase[chip].Rconfigdata_PWMS->PWM15);
            printf("PWM16:%x  ", MT9805DataBase[chip].Rconfigdata_PWMS->PWM16);
            printf("PWM17:%x  ", MT9805DataBase[chip].Rconfigdata_PWMS->PWM17);
            printf("PWM18:%x  ", MT9805DataBase[chip].Rconfigdata_PWMS->PWM18);
        }
        printf("\n\r");
    }
}

/***********************************************************************************************
 *
 * //@brief    Print9805_S S�Ĵ���ֵ��ӡ����
 * //@param    uint8_t ChipSize: ������оƬ����
 * //@param    MT9805_ConfgGroup group: S�Ĵ�����
 * //@return   none
 *
 ************************************************************************************************/
void Print9805_S(uint8_t ChipSize, MT9805_ConfgGroup group)
{
    uint8_t chip;

    for (chip = 0; chip < ChipSize; chip++)
    {
        printf("\n*****Chip-%d*****\n", chip + 1);
        if (group == S_Group)
        {
            printf("SCTL1:%x  ", MT9805DataBase[chip].Rconfig_S->SCTL1);
            printf("SCTL2:%x  ", MT9805DataBase[chip].Rconfig_S->SCTL2);
            printf("SCTL3:%x  ", MT9805DataBase[chip].Rconfig_S->SCTL3);
            printf("SCTL4:%x  ", MT9805DataBase[chip].Rconfig_S->SCTL4);
            printf("SCTL5:%x  ", MT9805DataBase[chip].Rconfig_S->SCTL5);
            printf("SCTL6:%x  ", MT9805DataBase[chip].Rconfig_S->SCTL6);
            printf("SCTL7:%x  ", MT9805DataBase[chip].Rconfig_S->SCTL7);
            printf("SCTL8:%x  ", MT9805DataBase[chip].Rconfig_S->SCTL8);
            printf("SCTL9:%x  ", MT9805DataBase[chip].Rconfig_S->SCTL9);
            printf("SCTL10:%x  ", MT9805DataBase[chip].Rconfig_S->SCTL10);
            printf("SCTL11:%x  ", MT9805DataBase[chip].Rconfig_S->SCTL11);
            printf("SCTL12:%x  ", MT9805DataBase[chip].Rconfig_S->SCTL12);
        }
        else if (group == PWMS_Group)
        {
            printf("SCTL13:%x  ", MT9805DataBase[chip].Rconfigdata_PWMS->SCTL13);
            printf("SCTL14:%x  ", MT9805DataBase[chip].Rconfigdata_PWMS->SCTL14);
            printf("SCTL15:%x  ", MT9805DataBase[chip].Rconfigdata_PWMS->SCTL15);
            printf("SCTL16:%x  ", MT9805DataBase[chip].Rconfigdata_PWMS->SCTL16);
            printf("SCTL17:%x  ", MT9805DataBase[chip].Rconfigdata_PWMS->SCTL17);
            printf("SCTL18:%x  ", MT9805DataBase[chip].Rconfigdata_PWMS->SCTL18);
        }
        printf("\n\r");
    }
}

// void Print9805_IIC_COMM(uint8_t ChipSize)
// {
//     uint8_t chip;
//     uint8_t i;
//     for (chip = 0; chip < ChipSize; chip++)
//     {
//         printf("\n*****Chip-%d*****\n\r", chip + 1);
//         for (i = 0; i < 3; i++)
//         {
//             printf("EEPROM  addr:%x = %x  ", CMD_BYTE1, MT9805DataBase[chip].IIC_COMM[i]);
//         }
//         printf("\n\r");
//     }
// }
/***********************************************************************************************
 *
 * //@brief   Print9805_COMM ��ӡMT9805 COMM�Ĵ�������
 * //@param    uint8_t ChipSize �ջ���оƬ����
 * //@return   none
 *
 ************************************************************************************************/
void Print9805_COMM(uint8_t ChipSize)
{
    uint8_t chip;
    uint8_t i;
    for (chip = 0; chip < ChipSize; chip++)
    {
        printf("\n*****Chip-%d*****\n", chip + 1);
        for (i = 0; i < 6; i++)
        {
            printf("COMM[%d] is:%x  ", i, MT9805DataBase[chip].ReComm[i]);
        }
        printf("\n");
    }
}

void Print9805_nctTemp(uint8_t ChipSize)
{
    uint8_t chip;
    uint8_t ntc;

    for (chip = 0; chip < ChipSize; chip++)
    {
        printf("\n*****Chip-%d*****\n", chip + 1);
        for (ntc = 0; ntc < (DEMO_NTC_SIZE); ntc++)
        {
            // temp =
            printf("NTC%d =%d  ", ntc + 1, ntcTemp[ntc]);
        }
    }
}

void Print9805_CFGR(uint8_t ChipSize, MT9805_ConfgGroup group)
{
    uint8_t chip;

    uint16_t u16Val;
    for (chip = 0; chip < ChipSize; chip++)
    {
        printf("\n*****Chip-%d*****\n", chip + 1);
        if (group == CFGREG_A_Group)
        {

            printf("CFGRA-ADCOPT:%x  ", MT9805DataBase[chip].ReConfigureDataA->ADCOPT);
            printf("CFGRA-DTEN:%x  ", MT9805DataBase[chip].ReConfigureDataA->DTEN);
            printf("CFGRA-REFON:%x  ", MT9805DataBase[chip].ReConfigureDataA->REFON);
            printf("CFGRA-GPIO1_5:%x  ", MT9805DataBase[chip].ReConfigureDataA->GPIO1_5);
            printf("CFGRA-VUV0_7:%x  ", MT9805DataBase[chip].ReConfigureDataA->VUV0_7);
            printf("CFGRA-VUV8_11:%x  ", MT9805DataBase[chip].ReConfigureDataA->VUV8_11);
            printf("CFGRA-VOV0_3:%x  ", MT9805DataBase[chip].ReConfigureDataA->VOV0_3);
            printf("CFGRA-VOV4_11:%x  ", MT9805DataBase[chip].ReConfigureDataA->VOV4_11);
            u16Val = (MT9805DataBase[chip].ReConfigureDataA->DCC9_12 << 8) + MT9805DataBase[chip].ReConfigureDataA->DCC1_8;
            printf("CFGRA-DCC_1_12:%x  ", u16Val);
            printf("CFGRA-DCTO0_3:%X  ", MT9805DataBase[chip].ReConfigureDataA->DCTO0_3);
        }
        else if (group == CFGREG_B_Group)
        {
            printf("CFGRB-GPIO6_9:%x  ", MT9805DataBase[chip].ReConfigureDataB->GPIO6_9);
            printf("CFGRB-DCC13_16:%x  ", MT9805DataBase[chip].ReConfigureDataB->DCC13_16);
            printf("CFGRB-DCC17_18:%x  ", MT9805DataBase[chip].ReConfigureDataB->DCC17_18);
            printf("CFGRB-DCC0:%x  ", MT9805DataBase[chip].ReConfigureDataB->DCC0);
            printf("CFGRB-DTMEN:%x  ", MT9805DataBase[chip].ReConfigureDataB->DTMEN);
            printf("CFGRB-PS0_1:%x  ", MT9805DataBase[chip].ReConfigureDataB->PS0_1);
            printf("CFGRB-FDRF:%x  ", MT9805DataBase[chip].ReConfigureDataB->FDRF);
            printf("CFGRB-MUTE:%x  ", MT9805DataBase[chip].ReConfigureDataB->MUTE);
        }
        printf("\n\r");
    }
}

/***********************************************************************************************
 *
 * //@brief   Print9805_StaReg ��ӡ״̬�Ĵ�������
 * //@param    uint8_t chipSize���ջ���оƬ����
 * //@param    MT9805_StatGroup group����Ҫ��ӡ�ļĴ����飬A OR B
 * //@return   none
 *
 ************************************************************************************************/
void Print9805_StaReg(uint8_t ChipSize, MT9805_StatGroup group)
{
    uint8_t chip;

    if (group == STAREG_A_Group)
    {
        for (chip = 0; chip < ChipSize; chip++)
        {
            printf("\n*****Chip-%d*****\n", chip + 1);
            printf("SC = %.1f mv\n", (float)MT9805DataBase[chip].SOC / 10 * 30);
            printf("ITMP = %.1f\n", (float)MT9805DataBase[chip].ITMP / 76 - 276);
            printf("AV = %.1f mv\n", (float)MT9805DataBase[chip].VA / 10);
        }
    }
    else if (group == STAREG_B_Group)
    {
        for (chip = 0; chip < ChipSize; chip++)
        {
            printf("\n*****Chip-%d*****\n", chip + 1);
            printf("DV = %.1fmv\n", (float)MT9805DataBase[chip].VD / 10);
            printf("CxOV_1_12 = 0x%x \n", 0xfff & (unsigned int)MT9805DataBase[chip].CxOV);
            printf("CxUV_1_12 = 0x%x \n", 0xfff & (unsigned int)MT9805DataBase[chip].CxUV);

            printf("REV is:%x\n", (STA_REGB_REV(MT9805DataBase[chip].REV_RSVD_MUXFAIL_THSD)));
            printf("RSVD is:%x\n", (STA_REGB_RSVD(MT9805DataBase[chip].REV_RSVD_MUXFAIL_THSD)));
            printf("MUXFAIL is:%x\n", (STA_REGB_MUXFAIL(MT9805DataBase[chip].REV_RSVD_MUXFAIL_THSD)));
            printf("THSD is:%x\n", (STA_REGB_THSD(MT9805DataBase[chip].REV_RSVD_MUXFAIL_THSD)));
        }
    }
    else if (group == STAREG_ALL_Group)
    {
        for (chip = 0; chip < ChipSize; chip++)
        {
            printf("\n*****Chip-%d*****\n", chip + 1);
            printf("SC = %.1f mv\n", (float)MT9805DataBase[chip].SOC / 10 * 30);
            printf("ITMP = %.1f\n", (float)MT9805DataBase[chip].ITMP / 76 - 276);
            printf("AV = %.1f mv\n", (float)MT9805DataBase[chip].VA / 10);

            printf("DV = %.1fmv\n", (float)MT9805DataBase[chip].VD / 10);
            printf("CxOV_1_12 = 0x%x \n", 0xfff & (unsigned int)MT9805DataBase[chip].CxOV & 0xfff);
            printf("CxUV_1_12 = 0x%x \n", 0xfff & (unsigned int)MT9805DataBase[chip].CxUV & 0xfff);
            printf("REV =:0x%x\n", (STA_REGB_REV(MT9805DataBase[chip].REV_RSVD_MUXFAIL_THSD)));
            printf("RSVD = 0x%x\n", (STA_REGB_RSVD(MT9805DataBase[chip].REV_RSVD_MUXFAIL_THSD)));
            printf("MUXFAIL = 0x%x\n", (STA_REGB_MUXFAIL(MT9805DataBase[chip].REV_RSVD_MUXFAIL_THSD)));
            printf("THSD = 0x%x\n", (STA_REGB_THSD(MT9805DataBase[chip].REV_RSVD_MUXFAIL_THSD)));
        }
    }
    else
    {
        return;
    }
}

/***********************************************************************************************
 *
 * //@brief   Print9805_AuxReg ��ӡ�����Ĵ�������
 * //@param    uint8_t chipSize���ջ���оƬ����
 * //@param    MT9805_AuxGroup group����Ҫ��ӡ�ļĴ����飬A OR B
 * //@return   none
 *
 ************************************************************************************************/
void Print9805_AuxReg(uint8_t ChipSize, MT9805_AuxGroup group)
{
    uint8_t chip;
    uint8_t num;
    uint8_t gpio;

    if (group == AUXREG_A_Group)
    {
        for (chip = 0; chip < ChipSize; chip++)
        {
            printf("\n*****Chip-%d*****\n", chip + 1);
            for (gpio = 0; gpio < 3; gpio++)
            {
                printf("GPIO%d = %.1f mv\n", gpio + 1, (float)MT9805DataBase[chip].GPIO_Voltage[gpio] / 10);
            }
        }
    }
    if (group == AUXREG_B_Group)
    {
        for (chip = 0; chip < ChipSize; chip++)
        {
            printf("\n*****Chip-%d*****\n", chip + 1);
            for (gpio = 3; gpio < 5; gpio++)
            {
                printf("GPIO%d= %.1fmv\n", gpio + 1, (float)MT9805DataBase[chip].GPIO_Voltage[gpio] / 10);
            }
            printf("REF2 = %.1fmv\n", (float)MT9805DataBase[chip].REF / 10);
        }
    }
    if (group == AUXREG_C_Group)
    {
        for (chip = 0; chip < ChipSize; chip++)
        {
            for (gpio = 5; gpio < 8; gpio++)
            {
                printf("GPIO%d= %.1fmv\n", gpio + 1, (float)MT9805DataBase[chip].GPIO_Voltage[gpio] / 10);
            }
        }
    }
    if (group == AUXREG_D_Group)
    {
        for (chip = 0; chip < ChipSize; chip++)
        {
            printf("\n*****Chip-%d*****\n", chip + 1);
            printf("GPIO9= %.1f mv\n", (float)MT9805DataBase[chip].GPIO_Voltage[MT9805_GPIO_9] / 10);
            printf("GPIO9= %.1f mv\n", (float)MT9805DataBase[chip].GPIO_Voltage[MT9805_GPIO_9] / 10);
            printf("CUV13_18 = 0x%x\n", (unsigned int)(MT9805DataBase[chip].CxUV >> 12) & 0x0000003f);
            printf("RSVD1 =0x%x\n", MT9805DataBase[chip].RSVD1);
            printf("ID=");
        }
    }
    if (group == AUXREG_ALL_Group)
    {
        for (chip = 0; chip < ChipSize; chip++)
        {
            printf("\n*****Chip-%d*****\n", chip + 1);
            for (num = 0; num < 9; num++)
            {
                printf("GPIO%d = %.1f mv\n", num + 1, (float)MT9805DataBase[chip].GPIO_Voltage[num] / 10);
            }
            printf("REF2 = %.1f mv\n", (float)MT9805DataBase[chip].REF / 10);
            printf("RSVD1 = 0x%x  \n", MT9805DataBase[chip].RSVD1);
            printf("CUV13_18 = 0x%x \n", (unsigned int)(MT9805DataBase[chip].CxUV >> 12) & 0x0000003f);
            printf("COV13_18 = 0x%x \n", (unsigned int)(MT9805DataBase[chip].CxOV >> 12) & 0x0000003f);
        }
    }
    else
    {
        return;
    }
}

void Print9805_CVST(uint8_t ChipSize, MT9805_AdcValGroup group)
{

    uint8_t chip;
    uint8_t cell;

    for (chip = 0; chip < ChipSize; chip++)
    {

        printf("\n*****Chip-%d*****\n\r", chip + 1);
        if (group == ADREG_A_Group)
        {
            printf("\n*****Chip-%d*****\n\r", chip + 1);
            for (cell = 0; cell < 3; cell++)
            {
                printf("CVST%d = %x\n\r", cell + 1, MT9805DataBase[chip].VoltageData[cell]);
            }
        }
        else if (group == ADREG_B_Group)
        {
            printf("\n*****Chip-%d*****\n\r", chip + 1);
            for (cell = 3; cell < 6; cell++)
            {
                printf("CVST%d = %x\n\r", cell + 1, MT9805DataBase[chip].VoltageData[cell]);
            }
        }
        else if (group == ADREG_C_Group)
        {
            printf("\n*****Chip-%d*****\n\r", chip + 1);
            for (cell = 6; cell < 9; cell++)
            {
                printf("CVST%d = %x\n\r", cell + 1, MT9805DataBase[chip].VoltageData[cell]);
            }
        }
        else if (group == ADREG_D_Group)
        {
            printf("\n*****Chip-%d*****\n\r", chip + 1);
            for (cell = 9; cell < 12; cell++)
            {
                printf("CVST%d = %x\n\r", cell + 1, MT9805DataBase[chip].VoltageData[cell]);
            }
        }
        else if (group == ADREG_E_Group)
        {
            printf("\n*****Chip-%d*****\n\r", chip + 1);
            for (cell = 12; cell < 15; cell++)
            {
                printf("CVST%d = %x\n\r", cell + 1, MT9805DataBase[chip].VoltageData[cell]);
            }
        }
        else if (group == ADREG_F_Group)
        {
            printf("\n*****Chip-%d*****\n\r", chip + 1);
            for (cell = 15; cell < 18; cell++)
            {
                printf("CVST%d = %x\n\r", cell + 1, MT9805DataBase[chip].VoltageData[cell]);
            }
        }
        else if (group == ADREG_ALL_Group)
        {
            printf("\n*****Chip-%d*****\n\r", chip + 1);
            for (cell = 0; cell < 18; cell++)
            {
                printf("CVST%d = %x\n\r", cell + 1, MT9805DataBase[chip].VoltageData[cell]);
            }
        }
        else
        {
            return;
        }
    }
}

void Print9805_PDOL(uint8_t ChipSize, MT9805_AdcValGroup group)
{

    uint8_t chip;
    uint8_t cell;
    if (group == ADREG_ALL_Group)
    {
        for (chip = 0; chip < ChipSize; chip++)
        {
            printf("\n*****Chip-%d*****\n\r", chip + 1);
            for (cell = 6; cell < 13; cell++)
            {
                printf("battery%d = %.1fmv\n\r", cell + 1, (float)MT9805DataBase[chip].VoltageData[cell] / 10);
            }
        }
    }
}

/***********************************************************************************************
 *
 * //@brief   Print9805_VoltReg ��ӡ��ѹ�Ĵ�������
 * //@param    uint8_t chipSize���ջ���оƬ����
 * //@param    MT9805_AdcValGroup group����Ҫ��ӡ�ļĴ����飬A OR B OR C OR D
 * //@return   none
 *
 ************************************************************************************************/
void Print9805_VoltReg(uint8_t ChipSize, MT9805_AdcValGroup group)
{

    uint8_t chip;
    uint8_t cell;
    if (group == ADREG_A_Group)
    {
        for (chip = 0; chip < ChipSize; chip++)
        {
            printf("\n*****Chip-%d*****\n\r", chip + 1);
            for (cell = 0; cell < 3; cell++)
            {
                printf("battery%d = %.1fmv\n\r", cell + 1, (float)MT9805DataBase[chip].VoltageData[cell] / 10);
            }
        }
    }
    else if (group == ADREG_B_Group)
    {
        for (chip = 0; chip < ChipSize; chip++)
        {
            printf("\n*****Chip-%d*****\n\r", chip + 1);
            for (cell = 3; cell < 6; cell++)
            {
                printf("battery%d = %.1fmv\n\r", cell + 1, (float)MT9805DataBase[chip].VoltageData[cell] / 10);
            }
        }
    }
    else if (group == ADREG_C_Group)
    {
        for (chip = 0; chip < ChipSize; chip++)
        {
            printf("\n*****Chip-%d*****\n\r", chip + 1);
            for (cell = 6; cell < 9; cell++)
            {
                printf("battery%d = %.1fmv\n\r", cell + 1, (float)MT9805DataBase[chip].VoltageData[cell] / 10);
            }
        }
    }
    else if (group == ADREG_D_Group)
    {
        for (chip = 0; chip < ChipSize; chip++)
        {
            printf("\n*****Chip-%d*****\n\r", chip + 1);
            for (cell = 9; cell < 12; cell++)
            {
                printf("battery%d = %.1fmv\n\r", cell + 1, (float)MT9805DataBase[chip].VoltageData[cell] / 10);
            }
        }
    }
    else if (group == ADREG_E_Group)
    {
        for (chip = 0; chip < ChipSize; chip++)
        {
            printf("\n*****Chip-%d*****\n\r", chip + 1);
            for (cell = 12; cell < 15; cell++)
            {
                printf("battery%d = %.1fmv\n\r", cell + 1, (float)MT9805DataBase[chip].VoltageData[cell] / 10);
            }
        }
    }
    else if (group == ADREG_F_Group)
    {
        for (chip = 0; chip < ChipSize; chip++)
        {
            printf("\n*****Chip-%d*****\n\r", chip + 1);
            for (cell = 15; cell < 18; cell++)
            {
                printf("battery%d = %.1fmv\n\r", cell + 1, (float)MT9805DataBase[chip].VoltageData[cell] / 10);
            }
        }
    }
    else if (group == ADREG_ALL_Group)
    {
        for (chip = 0; chip < ChipSize; chip++)
        {
            printf("\n*****Chip-%d*****\n", chip + 1);
            for (cell = 0; cell < 18; cell++)
            {
                printf("battery%d = %.1f mv\r", cell + 1, (float)MT9805DataBase[chip].VoltageData[cell] / 10);
            }
        }
    }
    else
    {
        return;
    }
}

/***********************************************************************************************
 *
 * //@brief   Print9805_VoltReg ��ӡ��ѹ�Ĵ�������
 * //@param    uint8_t chipSize���ջ���оƬ����
 * //@param    MT9805_AdcValGroup group����Ҫ��ӡ�ļĴ����飬A OR B OR C OR D
 * //@return   none
 *
 ************************************************************************************************/
void Print9805_ADOL_VoltReg(uint8_t ChipSize, MT9805_AdcValGroup group)
{

    uint8_t chip;
    uint8_t cell;

    if (group == ADREG_C_Group)
    {
        for (chip = 0; chip < ChipSize; chip++)
        {
            printf("\n*****Chip-%d*****\n\r", chip + 1);
            for (cell = 6; cell < 8; cell++)
            {
                printf("ADOL  battery%d = %.1fmv\n\r", 7, (float)MT9805DataBase[chip].VoltageData[cell] / 10);
            }
        }
    }
    else if (group == ADREG_E_Group)
    {
        for (chip = 0; chip < ChipSize; chip++)
        {
            printf("\n*****Chip-%d*****\n\r", chip + 1);
            for (cell = 12; cell < 14; cell++)
            {
                printf("ADOL battery%d = %.1fmv\n\r", 13, (float)MT9805DataBase[chip].VoltageData[cell] / 10);
            }
        }
    }
    else if (group == ADREG_ALL_Group)
    {
        for (chip = 0; chip < ChipSize; chip++)
        {
            printf("\n*****Chip-%d*****\n", chip + 1);
            printf("ADOL battery%d = %.1fmv\n\r", 7, (float)MT9805DataBase[chip].VoltageData[6] / 10);
            printf("ADOL battery%d = %.1fmv\n\r", 7, (float)MT9805DataBase[chip].VoltageData[7] / 10);
            printf("ADOL battery%d = %.1fmv\n\r", 13, (float)MT9805DataBase[chip].VoltageData[12] / 10);
            printf("ADOL battery%d = %.1fmv\n\r", 13, (float)MT9805DataBase[chip].VoltageData[13] / 10);
        }
    }
    else
    {
    }
}

void printf_MT9805DataErrorFlag(unsigned char ChipSize)
{
    for (unsigned char chip = 0; chip < ChipSize; chip++)
    {
        if (chip > MAX_MT9805_CHIP_SIZE)
            return;
        if (MT9805DataErrorFlag[chip].ConfigAData != 0)
            printf("ic-%d ConfigAData Error\r\n", chip + 1);
        if (MT9805DataErrorFlag[chip].ConfigBData != 0)
            printf("ic-%d ConfigBData Error\r\n", chip + 1);
        if (MT9805DataErrorFlag[chip].ConfigAPec != 0)
            printf("ic-%d ConfigAPec Error\r\n", chip + 1);
        if (MT9805DataErrorFlag[chip].ConfigBPec != 0)
            printf("ic-%d ConfigBPec Error\r\n", chip + 1);
        if (MT9805DataErrorFlag[chip].VolConfigAPec != 0)
            printf("ic-%d VolConfigAPec Error\r\n", chip + 1);
        if (MT9805DataErrorFlag[chip].VolConfigBPec != 0)
            printf("ic-%d VolConfigBPec Error\r\n", chip + 1);
        if (MT9805DataErrorFlag[chip].VolConfigCPec != 0)
            printf("ic-%d VolConfigCPec Error\r\n", chip + 1);
        if (MT9805DataErrorFlag[chip].VolConfigDPec != 0)
            printf("ic-%d VolConfigDPec Error\r\n", chip + 1);
        if (MT9805DataErrorFlag[chip].VolConfigEPec != 0)
            printf("ic-%d VolConfigEPec Error\r\n", chip + 1);
        if (MT9805DataErrorFlag[chip].VolConfigFPec != 0)
            printf("ic-%d VolConfigFPec Error\r\n", chip + 1);
        if (MT9805DataErrorFlag[chip].AuxConfigAPec != 0)
            printf("ic-%d AuxConfigAPec Error\r\n", chip + 1);
        if (MT9805DataErrorFlag[chip].AuxConfigBPec != 0)
            printf("ic-%d AuxConfigBPec Error\r\n", chip + 1);
        if (MT9805DataErrorFlag[chip].AuxConfigCPec != 0)
            printf("ic-%d AuxConfigCPec Error\r\n", chip + 1);
        if (MT9805DataErrorFlag[chip].AuxConfigDPec != 0)
            printf("ic-%d AuxConfigDPec Error\r\n", chip + 1);
        if (MT9805DataErrorFlag[chip].StatusConfigAPec != 0)
            printf("ic-%d StatusConfigAPec Error\r\n", chip + 1);
        if (MT9805DataErrorFlag[chip].StatusConfigBPec != 0)
            printf("ic-%d StatusConfigBPec Error\r\n", chip + 1);
        if (MT9805DataErrorFlag[chip].PwmConfigData != 0)
            printf("ic-%d PwmConfigData Error\r\n", chip + 1);
        if (MT9805DataErrorFlag[chip].PwmsConfigData != 0)
            printf("ic-%d PwmsConfigData Error\r\n", chip + 1);
        if (MT9805DataErrorFlag[chip].CommConfigData != 0)
            printf("ic-%d CommConfigData Error\r\n", chip + 1);
        if (MT9805DataErrorFlag[chip].PwmConfigPec != 0)
            printf("ic-%d PwmConfigPec Error\r\n", chip + 1);
        if (MT9805DataErrorFlag[chip].PwmsConfigPec != 0)
            printf("ic-%d PwmsConfigPec Error\r\n", chip + 1);
        if (MT9805DataErrorFlag[chip].CommConfigPec != 0)
            printf("ic-%d CommConfigPec Error\r\n", chip + 1);
    }
}
