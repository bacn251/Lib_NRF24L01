/*
 * NRF24L01.c
 *
 *  Created on: Feb 7, 2026
 *      Author: Bacnk
 */
#include "NRF24L01.h"
#include "main.h"
void NRF24L01_InitHandle(NRF24L01_HandleTypeDef *h,
                         SPI_HandleTypeDef *hspi,
                         GPIO_TypeDef *CE_port, uint16_t CE_pin,
                         GPIO_TypeDef *CSN_port, uint16_t CSN_pin,
                         uint8_t payload_len)
{

    h->hspi = hspi;
    h->CE_port = CE_port;
    h->CE_pin = CE_pin;
    h->CSN_port = CSN_port;
    h->CSN_pin = CSN_pin;
    h->payload_length = payload_len;
}
static void cs_high(NRF24L01_HandleTypeDef *h)
{
    HAL_GPIO_WritePin(h->CSN_port, h->CSN_pin, GPIO_PIN_SET);
}
static void cs_low(NRF24L01_HandleTypeDef *h)
{
    HAL_GPIO_WritePin(h->CSN_port, h->CSN_pin, GPIO_PIN_RESET);
}
static void ce_high(NRF24L01_HandleTypeDef *h)
{
    HAL_GPIO_WritePin(h->CE_port, h->CE_pin, GPIO_PIN_SET);
}
static void ce_low(NRF24L01_HandleTypeDef *h)
{
    HAL_GPIO_WritePin(h->CE_port, h->CE_pin, GPIO_PIN_RESET);
}
void nrf24l01p_tx_init(NRF24L01_HandleTypeDef *h,channel MHz,NRF24L01_DataRateTypeDef bps,NRF24L01_OutputPowerTypeDef dBm)
{
    nrf24l01p_reset(h);
    nrf24l01p_ptx_mode(h);
    nrf24l01p_power_up(h);
    nrf24l01p_set_rf_channel(h,MHz);
    nrf24l01p_set_rf_air_data_rate(h,bps);
    nrf24l01p_set_rf_tx_output_power(h,dBm);
    nrf24l01p_set_crc_length(h,1);
    nrf24l01p_set_address_widths(h,5);
    nrf24l01p_auto_retransmit_count(h,3);
    nrf24l01p_auto_retransmit_delay(h,250);
    ce_high(h);
}
void nrf24l01p_rx_init(NRF24L01_HandleTypeDef *h,channel MHz,NRF24L01_DataRateTypeDef bps,NRF24L01_OutputPowerTypeDef dBm)
{
    nrf24l01p_reset(h);
    nrf24l01p_prx_mode(h);
    nrf24l01p_power_up(h);
    nrf24l01p_rx_set_payload_widths(h,h->payload_length);
    nrf24l01p_set_rf_channel(h,MHz);
    nrf24l01p_set_rf_air_data_rate(h,bps);
    nrf24l01p_set_rf_tx_output_power(h,dBm);
    nrf24l01p_set_crc_length(h,1);
    nrf24l01p_set_address_widths(h,5);
    nrf24l01p_auto_retransmit_count(h,3);
    nrf24l01p_auto_retransmit_delay(h,250);
    ce_high(h);
}
static uint8_t read_register(NRF24L01_HandleTypeDef *h, uint8_t reg)
{
    uint8_t cmd = NRF24L01_R_REGISTER | (reg & 0x1F);
    uint8_t value = 0;
    cs_low(h);
    HAL_SPI_Transmit(h->hspi, &cmd, 1, HAL_MAX_DELAY);
    HAL_SPI_Receive(h->hspi, &value, 1, HAL_MAX_DELAY);
    cs_high(h);
    return value;
}
static uint8_t write_register(NRF24L01_HandleTypeDef *h, uint8_t reg, uint8_t value)
{
    uint8_t cmd = NRF24L01_W_REGISTER | (reg & 0x1F);
    uint8_t status;
    uint8_t write_val = value;
    cs_low(h);
    HAL_SPI_TransmitReceive(h->hspi, &cmd, &status, 1, HAL_MAX_DELAY);
    HAL_SPI_Transmit(h->hspi, &write_val, 1, HAL_MAX_DELAY);
    cs_high(h);
    return status;
}
uint8_t nrf24l01p_get_status(NRF24L01_HandleTypeDef *h)
{
    uint8_t command = NRF24L01_NOP;
    uint8_t status;

    cs_low(h);
    HAL_SPI_TransmitReceive(h->hspi, &command, &status, 1, 2000);
    cs_high(h);

    return status;
}
uint8_t  nrf24l01p_read_rx_fifo(NRF24L01_HandleTypeDef *h, uint8_t* rx_payload)
{
    uint8_t command = NRF24L01_R_RX_PAYLOAD;
    uint8_t status;

    cs_low(h);
    HAL_SPI_TransmitReceive(h->hspi, &command, &status, 1, HAL_MAX_DELAY);
    HAL_SPI_Receive(h->hspi, rx_payload, h->payload_length, HAL_MAX_DELAY);
    cs_high(h);

    return status;
}
uint8_t nrf24l01p_write_tx_fifo(NRF24L01_HandleTypeDef *h, uint8_t* tx_payload)
{
    uint8_t command = NRF24L01_W_TX_PAYLOAD;
    uint8_t status;

    cs_low(h);
    HAL_SPI_TransmitReceive(h->hspi, &command, &status, 1, HAL_MAX_DELAY);
    HAL_SPI_Transmit(h->hspi, tx_payload, h->payload_length, HAL_MAX_DELAY);
    cs_high(h);

    return status; 
}
void nrf24l01p_flush_tx_fifo(NRF24L01_HandleTypeDef *h)
{
    uint8_t command = NRF24L01_FLUSH_TX;
    uint8_t status;
    cs_low(h);
    HAL_SPI_TransmitReceive(h->hspi, &command, &status, 1, HAL_MAX_DELAY);
    cs_high(h);
}
void nrf24l01p_flush_rx_fifo(NRF24L01_HandleTypeDef *h)
{
    uint8_t command = NRF24L01_FLUSH_RX;
    uint8_t status;
    cs_low(h);
    HAL_SPI_TransmitReceive(h->hspi, &command, &status, 1, HAL_MAX_DELAY);
    cs_high(h);
}
void nrf24l01p_ptx_mode(NRF24L01_HandleTypeDef *h)
{
    uint8_t new_config = read_register(h, NRF24L01_CONFIG) & 0xFE;
    write_register(h, NRF24L01_CONFIG, new_config);
}
void nrf24l01p_prx_mode(NRF24L01_HandleTypeDef *h)
{
    uint8_t new_config = read_register(h, NRF24L01_CONFIG) | 0x01;
    write_register(h, NRF24L01_CONFIG, new_config);
}
void  nrf24l01p_tx_transmit(NRF24L01_HandleTypeDef *h, uint8_t* tx_payload)
{
    nrf24l01p_write_tx_fifo(h, tx_payload);
}
void nrf24l01p_rx_receive(NRF24L01_HandleTypeDef *h, uint8_t* rx_payload)
{
    nrf24l01p_read_rx_fifo(h, rx_payload);
    nrf24l01p_clear_rx_dr(h);

}
void nrf24l01p_tx_irq(NRF24L01_HandleTypeDef *h)
{
    uint8_t tx_ds = nrf24l01p_get_status(h);
    tx_ds &= 0x20;
    if (tx_ds)
    {
        nrf24l01p_clear_tx_ds(h);
    }
    else
    {
        nrf24l01p_clear_max_rt(h);
    }
}
void nrf24l01p_reset(NRF24L01_HandleTypeDef *h)
{
    cs_high(h);
    ce_low(h);
    write_register(h, NRF24L01_CONFIG, 0x08);     // Default CONFIG value
    write_register(h, NRF24L01_EN_AA, 0x3F);      // Enable Auto Acknowledgment on all pipes
    write_register(h, NRF24L01_EN_RXADDR, 0x03);  //
    write_register(h, NRF24L01_SETUP_AW, 0x03);   // 5-byte address width
    write_register(h, NRF24L01_SETUP_RETR, 0x03); // Auto Retransmit Delay: 1000us, Auto Retransmit Count: 3
    write_register(h, NRF24L01_RF_CH, 0x02);      // Set RF channel to 2
    write_register(h, NRF24L01_RF_SETUP, 0x07);   // 2Mbps, 0dBm
    write_register(h, NRF24L01_STATUS, 0x7E);
    write_register(h, NRF24L01_OBSERVE_TX, 0x00);
    write_register(h, NRF24L01_RX_PW_P0, 0x00);
    write_register(h, NRF24L01_RX_PW_P1, 0x00);
    write_register(h, NRF24L01_RX_PW_P2, 0x00);
    write_register(h, NRF24L01_RX_PW_P3, 0x00);
    write_register(h, NRF24L01_RX_PW_P4, 0x00);
    write_register(h, NRF24L01_RX_PW_P5, 0x00);
    write_register(h, NRF24L01_FIFO_STATUS, 0x11);
    write_register(h, NRF24L01_DYNPD, 0x00);
    write_register(h, NRF24L01_FEATURE, 0x00);
    nrf24l01p_flush_rx_fifo(h);
    nrf24l01p_flush_tx_fifo(h);
}
void nrf24l01p_set_rf_air_data_rate(NRF24L01_HandleTypeDef *h, NRF24L01_DataRateTypeDef bps)
{
    uint8_t new_rf_setup = read_register(h, NRF24L01_RF_SETUP) & 0xD7;
    switch (bps)
    {
    case _1Mbps:
        break;
    case _2Mbps:
        new_rf_setup |= 1 << 3;
        break;
    case _250kbps:
        new_rf_setup |= 1 << 5;
        break;
    }
    write_register(h, NRF24L01_RF_SETUP, new_rf_setup);
}
void nrf24l01p_set_rf_tx_output_power(NRF24L01_HandleTypeDef *h, NRF24L01_OutputPowerTypeDef dBm)
{
    uint8_t new_rf_setup = read_register(h, NRF24L01_RF_SETUP) & 0xF9;
    new_rf_setup |= (dBm << 1);
    write_register(h, NRF24L01_RF_SETUP, new_rf_setup);
}
void nrf24l01p_set_rf_channel(NRF24L01_HandleTypeDef *h, channel MHz)
{
    uint16_t new_rf_ch = MHz - 2400;
    write_register(h, NRF24L01_RF_CH, (uint8_t)(new_rf_ch & 0xFF));
}
void nrf24l01p_auto_retransmit_count(NRF24L01_HandleTypeDef *h, count cnt)
{
    uint8_t new_setup = read_register(h, NRF24L01_SETUP_RETR) & 0xF0;
    new_setup |= (cnt & 0x0F);
    write_register(h, NRF24L01_SETUP_RETR, new_setup);
}
void nrf24l01p_auto_retransmit_delay(NRF24L01_HandleTypeDef *h, delay us)
{
    uint8_t delay_val = (us / 250) - 1;
    uint8_t new_setup = read_register(h, NRF24L01_SETUP_RETR) & 0x0F;
    new_setup |= (delay_val << 4);
    write_register(h, NRF24L01_SETUP_RETR, new_setup);
}
void nrf24l01p_set_address_widths(NRF24L01_HandleTypeDef *h, widths bytes)
{
    write_register(h, NRF24L01_SETUP_AW, (bytes - 2));
}
void nrf24l01p_set_crc_length(NRF24L01_HandleTypeDef *h, length bytes)
{
    uint8_t new_config = read_register(h, NRF24L01_CONFIG);
    switch (bytes)
    {
    // CRCO bit in CONFIG resiger set 0
    case 1:
        new_config &= 0xFB;
        break;
    // CRCO bit in CONFIG resiger set 1
    case 2:
        new_config |= 1 << 2;
        break;
    }
    write_register(h, NRF24L01_CONFIG, new_config);
}
void nrf24l01p_power_down(NRF24L01_HandleTypeDef *h)
{
    uint8_t new_config = read_register(h, NRF24L01_CONFIG);
    new_config &= 0xFD; // PWR_UP bit set to 0
    write_register(h, NRF24L01_CONFIG, new_config);
}
void nrf24l01p_power_up(NRF24L01_HandleTypeDef *h)
{
    uint8_t new_config = read_register(h, NRF24L01_CONFIG);
    new_config |= 1 << 1; // PWR_UP bit set to 1
    write_register(h, NRF24L01_CONFIG, new_config);
}
void nrf24l01p_clear_max_rt(NRF24L01_HandleTypeDef *h)
{
    uint8_t status = nrf24l01p_get_status(h);
    status |= 1 << 4; // Set MAX_RT bit to 1 to clear it
    write_register(h, NRF24L01_STATUS, status);
}
void nrf24l01p_clear_tx_ds(NRF24L01_HandleTypeDef *h)
{
    uint8_t status = nrf24l01p_get_status(h);
    status |= 1 << 5; // Set TX_DS bit to 1 to clear it
    write_register(h, NRF24L01_STATUS, status);
}
void nrf24l01p_clear_rx_dr(NRF24L01_HandleTypeDef *h)
{
    uint8_t status = nrf24l01p_get_status(h);
    status |= 1 << 6; // Set RX_DR bit to 1 to clear it
    write_register(h, NRF24L01_STATUS, status);
}
void nrf24l01p_rx_set_payload_widths(NRF24L01_HandleTypeDef *h, widths bytes)
{
    write_register(h, NRF24L01_RX_PW_P0, bytes);
}
uint8_t nrf24l01p_get_fifo_status(NRF24L01_HandleTypeDef *h)
{
    return read_register(h, NRF24L01_FIFO_STATUS);
}
