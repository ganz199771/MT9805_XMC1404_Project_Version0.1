

#include "cmu_spi.h"
#include "xmc_spi.h"
#include "cycfg.h"
#include "xmc_gpio.h"

#if USE_SOFT_SPI 

#define SPI_SCK_PIN                     SPI_CLK_Pin_PIN
#define SPI_SCK_GPIO_PORT               SPI_CLK_Pin_PORT
#define SPI_MOSI_PIN                    SPI_MOSI_Pin_PIN
#define SPI_MOSI_GPIO_PORT              SPI_MOSI_Pin_PORT
#define SPI_MISO_PIN                    SPI_MISO_Pin_PIN
#define SPI_MISO_GPIO_PORT              SPI_MISO_Pin_PORT
#define SPI_NSS_PIN                     SPI_CS_Pin_PIN
#define SPI_NSS_GPIO_PORT               SPI_CS_Pin_PORT
 
#define MOSI_H  XMC_GPIO_SetOutputHigh(SPI_MOSI_Pin_PORT, SPI_MOSI_Pin_PIN)
#define MOSI_L  XMC_GPIO_SetOutputLow(SPI_MOSI_Pin_PORT, SPI_MOSI_Pin_PIN) 
#define SCK_H   XMC_GPIO_SetOutputHigh(SPI_CLK_Pin_PORT, SPI_CLK_Pin_PIN) 
#define SCK_L   XMC_GPIO_SetOutputLow(SPI_CLK_Pin_PORT, SPI_CLK_Pin_PIN) 
#define MISO    XMC_GPIO_GetInput(SPI_MISO_Pin_PORT, SPI_MISO_Pin_PIN) 
#define NSS_H   XMC_GPIO_SetOutputHigh(SPI_NSS_GPIO_PORT, SPI_NSS_PIN) 
#define NSS_L   XMC_GPIO_SetOutputLow(SPI_NSS_GPIO_PORT, SPI_NSS_PIN) 
 
void SPI_CS_LOW(void)
{
    XMC_DelayCycles(800);
    NSS_L;
    XMC_DelayCycles(400);
}

void SPI_CS_HIGH(void)
{
    XMC_DelayCycles(800);
    NSS_H;
    XMC_DelayCycles(400);
}

/* CPOL = 0, CPHA = 0, MSB first */
uint8_t SOFT_SPI_RW_MODE0( uint8_t write_dat )
{
    uint8_t i, read_dat = 0;
    for( i = 0; i < 8; i++ )
    {
        if( write_dat & 0x80 )
            MOSI_H;  
        else                    
            MOSI_L;  
        write_dat <<= 1;
        XMC_DelayCycles(400);
        SCK_H; 
        read_dat <<= 1;  
        if(MISO) 
            read_dat++; 
		XMC_DelayCycles(800);
        SCK_L; 
        XMC_DelayCycles(800);
    }
	
    return read_dat;
}

/* CPOL = 1, CPHA = 1, MSB first */
uint8_t SOFT_SPI_RW_MODE3( uint8_t write_dat )
{
    uint8_t i, read_dat = 0;
    for( i = 0; i < 8; i++ )
    {
        SCK_L; 
        if( write_dat & 0x80 )
            MOSI_H;  
        else                    
            MOSI_L;  
        write_dat <<= 1;
        XMC_DelayCycles(800);   
        SCK_H; 
        read_dat <<= 1;  
        if( MISO ) 
            read_dat++; 
        XMC_DelayCycles(800);
    }
    return read_dat;
}

uint8_t SPI_WriteReadByte(uint8_t byte)
{
    uint8_t rx_u8_data;
    rx_u8_data = SOFT_SPI_RW_MODE3(byte);
    return rx_u8_data;
}

#else
void SPI_CS_LOW(void)
{
    XMC_SPI_CH_EnableSlaveSelect(SPI_Node_HW, XMC_SPI_CH_SLAVE_SELECT_0);
}

void SPI_CS_HIGH(void)
{
    XMC_SPI_CH_DisableSlaveSelect(SPI_Node_HW);
}

uint8_t SPI_WriteReadByte(uint8_t byte)
{
    uint16_t i = 0;

    XMC_SPI_CH_Transmit(SPI_Node_HW, byte, XMC_SPI_CH_MODE_STANDARD); // CMU板上XMC1404和MT9805采用4线标准SPI
    while((XMC_SPI_CH_GetStatusFlag(SPI_Node_HW) & XMC_SPI_CH_STATUS_FLAG_TRANSMIT_SHIFT_INDICATION) == 0U) 
    {
    }
    XMC_SPI_CH_ClearStatusFlag(SPI_Node_HW, XMC_SPI_CH_STATUS_FLAG_TRANSMIT_SHIFT_INDICATION);
    
    for(i=0;i<50;i++); // 等待接收字节
    return XMC_SPI_CH_GetReceivedData(SPI_Node_HW); // 返回读取字节
}
#endif



