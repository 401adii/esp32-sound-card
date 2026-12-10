#include "app.h"
#include "esp_log.h"
#include "gpio.h"

#define APP_TAG "APP"
static app_device_t g_device_type = APP_RX;

void app_identify_device()
{
    g_device_type = (app_device_t)gpio_get(GPIO_PIN_ID);
    if(g_device_type == APP_RX)
    {
        ESP_LOGI(APP_TAG, "Detected device type: APP_RX");
    }
    else
    {
        ESP_LOGI(APP_TAG, "Detected device type: APP_TX");
    }
}
