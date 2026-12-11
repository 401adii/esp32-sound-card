#include "app.h"
#include "esp_log.h"
#include "gpio.h"

#define APP_TAG "APP"
static app_device_t g_device_type = APP_WIFI_CONTROLLER;

static void app_init_wifi_controller();
static void app_init_bt_target();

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
    }
    else
    {
        app_init_bt_target();
    }
}

static void app_init_wifi_controller()
{
}

static void app_init_bt_target()
{
}
