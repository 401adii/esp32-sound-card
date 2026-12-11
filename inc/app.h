#ifndef APP_H_
#define APP_H_

typedef enum
{
    APP_WIFI_CONTROLLER = 0,
    APP_BT_TARGET,
} app_device_t;

void app_identify_device();
void app_init();
void app_process(void *param);

#endif // APP_H_
