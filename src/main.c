#include "app.h"
#include "gpio.h"

void app_main(void)
{
    gpio_init();
    app_identify_device();
    app_init();
}
