#include <stdio.h>
#include "pico/stdlib.h"

#include "driver/uart.h"
#include "driver/gpio.h"
#include "esp_timer.h"
#include "esp_system.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "freertos/semphr.h"

#define UART_ID UART_NUM_1
#define BAUD_RATE 115200
#define UART_TX_PIN 4
#define UART_RX_PIN 5
#define IOO_INDICATOR 6

static QueueHandle_t uart_queue;
uint16_t uartrecvcounter;
uint8_t recv_data[1024];

void X_InitIO()
{
    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << IOO_INDICATOR),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };
    gpio_config(&io_conf);
    gpio_set_level(IOO_INDICATOR, 1);
}

static void IRAM_ATTR uart_event_task(void *pvParameters)
{
    uart_event_t event;
    size_t buffered_size;
    while (1) {
        if (xQueueReceive(uart_queue, (void *)&event, (TickType_t)portMAX_DELAY)) {
            if (event.type == UART_DATA) {
                int len = uart_read_bytes(UART_ID, recv_data + uartrecvcounter, event.size, portMAX_DELAY);
                uartrecvcounter += len;
                // Call handler after receiving data
                X_RecvHandle();
                uartrecvcounter = 0;
            }
        }
    }
}

void X_InitUart1()
{
    uart_config_t uart_config = {
        .baud_rate = BAUD_RATE,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_APB
    };
    uart_driver_install(UART_ID, 1024, 0, 20, &uart_queue, 0);
    uart_param_config(UART_ID, &uart_config);
    uart_set_pin(UART_ID, UART_TX_PIN, UART_RX_PIN, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);
    xTaskCreate(uart_event_task, "uart_event_task", 2048, NULL, 12, NULL);
}

int app_main()
{
    X_InitIO();
    X_InitUart1();
    while (1) {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
