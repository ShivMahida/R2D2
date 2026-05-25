#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

#include "driver/uart.h"

static const char* TAG = "R2D2_C_BRAIN";

#define DF_TX_PIN 4
#define DF_TX_PIN 5
#define BUF_SIZE 1024

void init_uart_df(void)
{

    //configure uart parameters
    const uart_config_t uart_config = {
        .baud_rate = 9600,  //default speed for DFPLAYER
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_DEFAULT,
    };

    //keep uart 0 free
    ESP_ERROR_CHECK(uart_param_config(UART_NUM_1, &uart_config));

    ESP_ERROR_CHECK(uart_set_pin(UART_NUM_1, &uart_config));

    ESP_ERROR_CHECK(uart_driver_install(UART_NUM_1, BUF_SIZE, 0, 0, NULL, 0));

    ESP_LOGI(TAG, "UART 1 init successful. GPIO: %d (TX) & %d (RX)", DF_TX_PIN, DF_RX_PIN);

}

void play_sound(uint8_t folder, uint8_t track)
{
    uint8_t packet[10] = {
        0x7E,
        0xFF,
        0x06,
        0x0F,
        0x00,
        folder,
        track,
        0x00, 
        0x00,
        0xEF
    };

    uint16_t checksum = 0 - (0xFF+0x06+0x0F+0x00+folder+track);
    packet[7] = (uint16_t)(checksum>>8);
    packet[8] = (uint16_t)(checksum & 0xFF);

    ESP_LOGI(TAG, "Playing Folder %d, Track %d...", folder, track);
    uart_write_bytes(UART_NUM_1, (const char*)packet, sizeof(packet));
}

void app_main(void)
{
    ESP_LOGI(TAG, "RDD2 Booting Up");

    init_uart_df();

    vTaskDelay(pdMS_TO_TICKS(1000));

    play_sound(1,1);

    while(1)
    {
        ESP_LOGI(TAG, "Heartbeat: Dadum");
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}

