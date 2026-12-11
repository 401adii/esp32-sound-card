#ifndef I2S_H_
#define I2S_H_

#include <stdint.h>

void i2s_init(uint8_t is_tx);
void i2s_transmit(uint8_t *buffer, size_t buffer_size);
void i2s_receive(uint8_t *buffer, size_t buffer_size);

#endif // I2S_H_
