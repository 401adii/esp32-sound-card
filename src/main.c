#include "driver/gpio.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/projdefs.h"
#include "freertos/task.h"
#include "hal/gpio_types.h"
#include <stdio.h>

#define APP_TAG "APP"

#define GPIO_PIN_ID 23
#define GPIO_PIN_LED 2

#define GPIO_MASK_ID (1ULL << GPIO_PIN_ID)
#define GPIO_MASK_LED (1ULL << GPIO_PIN_LED)

typedef enum
{
    APP_RX = 0,
    APP_TX,
} app_device_t;

static app_device_t g_device_type = APP_RX;

static void gpio_init()
{
    gpio_config_t input_config = {
        .pin_bit_mask = GPIO_MASK_ID,
        .mode = GPIO_MODE_INPUT,
        .intr_type = GPIO_INTR_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .pull_up_en = GPIO_PULLUP_DISABLE,
    };

    gpio_config_t output_config = {
        .pin_bit_mask = GPIO_MASK_LED,
        .mode = GPIO_MODE_OUTPUT,
        .intr_type = GPIO_INTR_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .pull_up_en = GPIO_PULLUP_DISABLE,
    };

    gpio_config(&input_config);
    gpio_config(&output_config);
}

static void app_identify_device(void *param)
{
    g_device_type = (app_device_t)gpio_get_level(GPIO_PIN_ID);

    ESP_LOGI(APP_TAG, "Detected device type: %" PRIu8, (uint8_t)g_device_type);
}

static void app_rx_task(void *param)
{
    ESP_LOGI(APP_TAG, "Starting RX task");
    while(1)
    {
        gpio_set_level(GPIO_PIN_LED, 0);
        vTaskDelay(pdMS_TO_TICKS(250));
        gpio_set_level(GPIO_PIN_LED, 1);
        vTaskDelay(pdMS_TO_TICKS(250));
    }

    vTaskDelete(NULL);
}

static void app_tx_task(void *param)
{
    ESP_LOGI(APP_TAG, "Starting TX task");
    while(1)
    {
        gpio_set_level(GPIO_PIN_LED, 0);
        vTaskDelay(pdMS_TO_TICKS(1000));
        gpio_set_level(GPIO_PIN_LED, 1);
        vTaskDelay(pdMS_TO_TICKS(1000));
    }

    vTaskDelete(NULL);
}

void app_main(void)
{
    gpio_init();
    app_identify_device(NULL);

    if(g_device_type == APP_RX)
    {
        xTaskCreatePinnedToCore(app_rx_task, "rx_task", 4096, NULL, 2, NULL, 0);
    }
    else
    {
        xTaskCreatePinnedToCore(app_tx_task, "tx_task", 4096, NULL, 2, NULL, 0);
    }
}
