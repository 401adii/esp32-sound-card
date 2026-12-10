#ifndef APP_H_
#define APP_H_

typedef enum
{
    APP_RX = 0,
    APP_TX,
} app_device_t;

void app_identify_device();

#endif // APP_H_
