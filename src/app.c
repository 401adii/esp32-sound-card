#include "app.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/projdefs.h"
#include "freertos/task.h"
#include "gpio.h"
#include "i2s.h"

#define APP_TAG "APP"
static app_device_t g_device_type = APP_WIFI_CONTROLLER;

static void app_init_wifi_controller();
static void app_init_bt_target();
static void app_rx_task(void *param);
static void app_tx_task(void *param);

void app_identify_device()
{
    g_device_type = (app_device_t)gpio_get(GPIO_PIN_ID);
    if(g_device_type == APP_WIFI_CONTROLLER)
    {
        ESP_LOGI(APP_TAG, "Detected device type: APP_WIFI_CONTROLLER");
    }
    else
    {
        ESP_LOGI(APP_TAG, "Detected device type: APP_BT_TARGET");
    }
}

void app_init()
{
    if(g_device_type == APP_WIFI_CONTROLLER)
    {
        app_init_wifi_controller();
        xTaskCreatePinnedToCore(app_tx_task, "app_tx", 4096, NULL, 5, NULL, 0);
    }
    else
    {
        app_init_bt_target();
        xTaskCreatePinnedToCore(app_rx_task, "app_rx", 4096, NULL, 5, NULL, 0);
    }
}

static void app_init_wifi_controller()
{
    i2s_init(1);
}

static void app_init_bt_target()
{
    i2s_init(0);
}

static void app_rx_task(void *param)
{
    uint8_t buffer[8] = {0};
    size_t buffer_size = 8;
    TickType_t delay_ms = pdMS_TO_TICKS(1000);
    while(1)
    {
        i2s_receive(buffer, buffer_size);
        ESP_LOGI("APP_TAG", "%s", buffer);
        vTaskDelay(delay_ms);
    }

    vTaskDelete(NULL);
}

static void app_tx_task(void *param)
{
    uint8_t buffer[] = "abcdefg";
    size_t buffer_size = 8;
    TickType_t delay_ms = pdMS_TO_TICKS(1000);
    while(1)
    {
        i2s_transmit(buffer, buffer_size);
        vTaskDelay(delay_ms);
    }

    vTaskDelete(NULL);
}
