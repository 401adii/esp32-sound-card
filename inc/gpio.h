#ifndef GPIO_H_
#define GPIO_H_

#include <stdint.h>

#define GPIO_PIN_ID 23
#define GPIO_PIN_LED 2

#define GPIO_MASK_ID (1ULL << GPIO_PIN_ID)
#define GPIO_MASK_LED (1ULL << GPIO_PIN_LED)

void gpio_init();
uint8_t gpio_get(uint8_t pin);
void gpio_set(uint8_t pin, uint32_t level);

#endif // GPIO_H_
