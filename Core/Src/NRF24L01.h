/*
 * NRF24L01.h
 *
 *  Created on: Feb 7, 2026
 *      Author: Bacnk
 */

#ifndef SRC_NRF24L01_H_
#define SRC_NRF24L01_H_
#include "spi.h"

typedef struct
{
    SPI_HandleTypeDef *hspi;
    GPIO_TypeDef *CE_port;
    uint16_t CE_pin;
    GPIO_TypeDef *CSN_port;
    uint16_t CSN_pin;
    uint8_t payload_length;
} NRF24L01_HandleTypeDef;
typedef enum
{ 
    NRF24L01_OK = 0,
    NRF24L01_ERROR,
    NRF24L01_TIMEOUT
} NRF24L01_StatusTypeDef;

typedef enum
{
    _250kbps = 2,
    _1Mbps = 0,
    _2Mbps = 1
} NRF24L01_DataRateTypeDef;
typedef enum
{
    _0dBm = 3,
    _6dBm = 2,
    _12dBm = 1,
    _18dBm = 0
} NRF24L01_OutputPowerTypeDef;

/* nRF24L01+ typedefs */
typedef uint8_t count;
typedef uint8_t widths;
typedef uint8_t length;
typedef uint16_t delay;
typedef uint16_t channel;
void NRF24L01_InitHandle(NRF24L01_HandleTypeDef *h,
                         SPI_HandleTypeDef *hspi,
                         GPIO_TypeDef *CE_port, uint16_t CE_pin,
                         GPIO_TypeDef *CSN_port, uint16_t CSN_pin,
                         uint8_t payload_len);

void nrf24l01_rx_init(NRF24L01_HandleTypeDef *h,channel Mhz, NRF24L01_DataRateTypeDef bps,NRF24L01_OutputPowerTypeDef dBm);
void nrf24l01_tx_init(NRF24L01_HandleTypeDef *h,channel Mhz, NRF24L01_DataRateTypeDef bps,NRF24L01_OutputPowerTypeDef dBm);
void nrf24l01p_rx_receive(NRF24L01_HandleTypeDef *h,uint8_t* rx_payload);
void nrf24l01p_tx_transmit(NRF24L01_HandleTypeDef *h,uint8_t* tx_payload);
void nrf24l01p_tx_irq(NRF24L01_HandleTypeDef *h); 
void nrf24l01p_reset(NRF24L01_HandleTypeDef *h);

void nrf24l01p_prx_mode(NRF24L01_HandleTypeDef *h);
void nrf24l01p_ptx_mode(NRF24L01_HandleTypeDef *h);

void nrf24l01p_power_up(NRF24L01_HandleTypeDef *h);
void nrf24l01p_power_down(NRF24L01_HandleTypeDef *h);

uint8_t nrf24l01p_get_status(NRF24L01_HandleTypeDef *h);
uint8_t nrf24l01p_get_fifo_status(NRF24L01_HandleTypeDef *h);
void nrf24l01p_rx_set_payload_widths(NRF24L01_HandleTypeDef *h,widths bytes);

uint8_t nrf24l01p_read_rx_fifo(NRF24L01_HandleTypeDef *h,uint8_t* rx_payload);
uint8_t nrf24l01p_write_tx_fifo(NRF24L01_HandleTypeDef *h,uint8_t* tx_payload);

void nrf24l01p_flush_rx_fifo(NRF24L01_HandleTypeDef *h);
void nrf24l01p_flush_tx_fifo(NRF24L01_HandleTypeDef *h);
void nrf24l01p_clear_rx_dr(NRF24L01_HandleTypeDef *h);
void nrf24l01p_clear_tx_ds(NRF24L01_HandleTypeDef *h);
void nrf24l01p_clear_max_rt(NRF24L01_HandleTypeDef *h);

void nrf24l01p_set_rf_channel(NRF24L01_HandleTypeDef *h,channel MHz);
void nrf24l01p_set_rf_tx_output_power(NRF24L01_HandleTypeDef *h,NRF24L01_OutputPowerTypeDef dBm);
void nrf24l01p_set_rf_air_data_rate(NRF24L01_HandleTypeDef *h,NRF24L01_DataRateTypeDef bps);

void nrf24l01p_set_crc_length(NRF24L01_HandleTypeDef *h,length bytes);
void nrf24l01p_set_address_widths(NRF24L01_HandleTypeDef *h,widths bytes);
void nrf24l01p_auto_retransmit_count(NRF24L01_HandleTypeDef *h,count cnt);
void nrf24l01p_auto_retransmit_delay(NRF24L01_HandleTypeDef *h,delay us);
/* nRF24L01+ commands */
#define NRF24L01_R_REGISTER 0b00000000
#define NRF24L01_W_REGISTER 0b00100000
#define NRF24L01_R_RX_PAYLOAD 0b01100001
#define NRF24L01_W_TX_PAYLOAD 0b10100000
#define NRF24L01_FLUSH_TX 0b11100001
#define NRF24L01_FLUSH_RX 0b11100010
#define NRF24L01_REUSE_TX_PL 0b11100011
#define NRF24L01_R_RX_PL_WID 0b01100000
#define NRF24L01_W_ACK_PAYLOAD 0b10100001
#define NRF24L01_W_TX_PAYLOAD_NOACK 0b10110000
#define NRF24L01_NOP 0b11111111
/* nRF24L01+ Registers */
#define NRF24L01_CONFIG 0x00
#define NRF24L01_EN_AA 0x01
#define NRF24L01_EN_RXADDR 0x02
#define NRF24L01_SETUP_AW 0x03
#define NRF24L01_SETUP_RETR 0x04
#define NRF24L01_RF_CH 0x05
#define NRF24L01_RF_SETUP 0x06
#define NRF24L01_STATUS 0x07
#define NRF24L01_OBSERVE_TX 0x08
#define NRF24L01_RPD 0x09
#define NRF24L01_RX_ADDR_P0 0x0A
#define NRF24L01_RX_ADDR_P1 0x0B
#define NRF24L01_RX_ADDR_P2 0x0C
#define NRF24L01_RX_ADDR_P3 0x0D
#define NRF24L01_RX_ADDR_P4 0x0E
#define NRF24L01_RX_ADDR_P5 0x0F
#define NRF24L01_TX_ADDR 0x10
#define NRF24L01_RX_PW_P0 0x11
#define NRF24L01_RX_PW_P1 0x12
#define NRF24L01_RX_PW_P2 0x13
#define NRF24L01_RX_PW_P3 0x14
#define NRF24L01_RX_PW_P4 0x15
#define NRF24L01_RX_PW_P5 0x16
#define NRF24L01_FIFO_STATUS 0x17
#define NRF24L01_DYNPD 0x1C
#define NRF24L01_FEATURE 0x1D
#endif /* SRC_NRF24L01_H_ */
