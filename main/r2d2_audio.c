#include "r2d2_audio.h"
#include "driver/uart.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define DF_TX_PIN 4
#define DF_RX_PIN 5
#define BUF_SIZE 1024

static const char* TAG = "R2D2_C_AUDIO";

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

    ESP_ERROR_CHECK(uart_set_pin(UART_NUM_1, DF_TX_PIN, DF_RX_PIN, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE));

    ESP_ERROR_CHECK(uart_driver_install(UART_NUM_1, BUF_SIZE, 0, 0, NULL, 0));

    ESP_LOGI(TAG, "UART 1 init successful. GPIO: %d (TX) & %d (RX)", DF_TX_PIN, DF_RX_PIN);

}

void play_sound(uint8_t folder, uint8_t track, uint8_t volume)
{

    if (volume > 30) volume = 30;

    uint8_t vol_packet[10] = {
        0x7E,
        0xFF,
        0x06,
        0x06,
        0x00,
        0x00,
        volume,
        0x00, 
        0x00,
        0xEF
    };

    uint16_t vol_checksum = 0 - (0xFF+0x06+0x06+0x00+0x00+volume);
    vol_packet[7] = (uint16_t)(vol_checksum>>8);
    vol_packet[8] = (uint16_t)(vol_checksum & 0xFF);

    ESP_LOGI(TAG, "Setting volume to %d/30", volume);
    uart_write_bytes(UART_NUM_1, (const char*)vol_packet, sizeof(vol_packet));

    vTaskDelay(pdMS_TO_TICKS(20));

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