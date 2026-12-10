#include "gpio.h"
#include "driver/gpio.h"

void gpio_init()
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

uint8_t gpio_get(uint8_t pin)
{
    return (uint8_t)gpio_get_level((gpio_num_t)pin);
}
void gpio_set(uint8_t pin, uint32_t level)
{
    (void)gpio_set_level((gpio_num_t)pin, level);
}
