#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "driver/uart.h"
#include "esp_log.h"
#include "esp_system.h"

// UART configuration for communication with STM32 (Project: DEM_STM_UART)
#define UART_NUM UART_NUM_2
#define UART_TX_PIN 25
#define UART_RX_PIN 26
#define TX_LED 32
#define RX_LED 33
#define TX_BUF_SIZE 128
#define RX_BUF_SIZE 128
// Initialize UART peripheral
void init(void) {
  const uart_config_t uart_config = {
      .baud_rate = 115200,
      .data_bits = UART_DATA_8_BITS,
      .parity = UART_PARITY_DISABLE,
      .stop_bits = UART_STOP_BITS_1,
      .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
      .source_clk = UART_SCLK_DEFAULT,
  };

  // Install UART driver with RX buffer (no TX buffer)
  uart_driver_install(UART_NUM, RX_BUF_SIZE * 2, 0, 0, NULL, 0);

  // Apply UART configuration
  uart_param_config(UART_NUM, &uart_config);

  // Assign TX and RX pins
  uart_set_pin(UART_NUM, UART_TX_PIN, UART_RX_PIN, UART_PIN_NO_CHANGE,
               UART_PIN_NO_CHANGE);

  // GPIO init
  gpio_reset_pin(TX_LED);
  gpio_set_direction(TX_LED, GPIO_MODE_OUTPUT);
  gpio_reset_pin(RX_LED);
  gpio_set_direction(RX_LED, GPIO_MODE_OUTPUT);
}

// Task that transmits data every 1 second
static void tx_task(void *arg) {
  const char msg[] = "Hello STM\n";

  // TX LED pinini çıkış olarak ayarla
  gpio_reset_pin(TX_LED);
  gpio_set_direction(TX_LED, GPIO_MODE_OUTPUT);
  gpio_set_level(TX_LED, 0);

  while (1) {
    
    uart_write_bytes(UART_NUM, msg, strlen(msg));

    
    gpio_set_level(TX_LED, 1);
    vTaskDelay(5000 / portTICK_PERIOD_MS); 
    gpio_set_level(TX_LED, 0);

    printf("Sent to STM32: %s", msg);

    vTaskDelay(1000 / portTICK_PERIOD_MS); 
  }
}

// Task that continuously receives data from STM32
static void rx_task(void *arg) {
  static const char *RX_TASK_TAG = "RX_TASK";
  esp_log_level_set(RX_TASK_TAG, ESP_LOG_INFO);

  uint8_t *data = (uint8_t *)malloc(RX_BUF_SIZE + 1);
  while (1) {
    // Read incoming UART data (with timeout)
    const int rxBytes =
        uart_read_bytes(UART_NUM, data, RX_BUF_SIZE, 200 / portTICK_PERIOD_MS);
    if (rxBytes > 0) {
      data[rxBytes] = 0; // Null terminate string
      ESP_LOGI(RX_TASK_TAG, "Read %d bytes: '%s'", rxBytes, data);

      // RX LED yan
      gpio_set_level(RX_LED, 1);
      vTaskDelay(200 / portTICK_PERIOD_MS); 
      gpio_set_level(RX_LED, 0);

      printf("Received from STM32: %s\n", data);
    }
  }
  free(data);
}

// Main application entry point
void app_main(void) {
  init();
  // Create RX and TX tasks with different priorities
  xTaskCreate(rx_task, "uart_rx_task", 1024 * 2, NULL, configMAX_PRIORITIES - 1,
              NULL);
  xTaskCreate(tx_task, "uart_tx_task", 1024 * 2, NULL, configMAX_PRIORITIES - 2,
              NULL);
}
