#include "i2s.h"
#include "driver/i2s_common.h"
#include "driver/i2s_std.h"
#include "hal/i2s_types.h"

#define I2S_BCLK_GPIO_PIN 22
#define I2S_WS_GPIO_PIN 21
#define I2S_DIN_DOUT_PIN 19

#define I2S_CLK_DEFAULT_RATE 16000

#define I2S_MAX_DELAY_MS 1000

static i2s_chan_handle_t g_tx_chan;
static i2s_chan_handle_t g_rx_chan;
static uint8_t g_is_tx = 0;

static void i2s_init_tx();
static void i2s_init_rx();

void i2s_init(uint8_t is_tx)
{
    if(is_tx == 1)
    {
        i2s_init_tx();
        g_is_tx = 1;
    }
    else
    {
        i2s_init_rx();
        g_is_tx = 0;
    }
}

void i2s_transmit(uint8_t *buffer, size_t buffer_size)
{
    if(g_is_tx != 1)
    {
        return;
    }

    size_t bytes_written;
    i2s_channel_write(g_tx_chan, buffer, buffer_size, &bytes_written, I2S_MAX_DELAY_MS);
}

void i2s_receive(uint8_t *buffer, size_t buffer_size)
{
    if(g_is_tx == 1)
    {
        return;
    }

    size_t bytes_written;
    i2s_channel_read(g_rx_chan, buffer, buffer_size, &bytes_written, I2S_MAX_DELAY_MS);
}

static void i2s_init_tx()
{
    i2s_chan_config_t chan_cfg = I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM_AUTO, I2S_ROLE_MASTER);
    i2s_new_channel(&chan_cfg, &g_tx_chan, NULL);
    i2s_std_config_t std_cfg = {
        .clk_cfg = I2S_STD_CLK_DEFAULT_CONFIG(I2S_CLK_DEFAULT_RATE),
        .slot_cfg = I2S_STD_MSB_SLOT_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_STEREO),
        .gpio_cfg =
            {
                .mclk = I2S_GPIO_UNUSED,
                .bclk = I2S_BCLK_GPIO_PIN,
                .ws = I2S_WS_GPIO_PIN,
                .dout = I2S_DIN_DOUT_PIN,
                .din = I2S_GPIO_UNUSED,
                .invert_flags =
                    {
                        .mclk_inv = 0,
                        .bclk_inv = 0,
                        .ws_inv = 0,
                    },
            },
    };

    i2s_channel_init_std_mode(g_tx_chan, &std_cfg);
    i2s_channel_enable(g_tx_chan);
}

static void i2s_init_rx()
{
    i2s_chan_config_t chan_cfg = I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM_AUTO, I2S_ROLE_SLAVE);
    i2s_new_channel(&chan_cfg, NULL, &g_rx_chan);
    i2s_std_config_t std_cfg = {
        .clk_cfg = I2S_STD_CLK_DEFAULT_CONFIG(I2S_CLK_DEFAULT_RATE),
        .slot_cfg = I2S_STD_MSB_SLOT_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_STEREO),
        .gpio_cfg =
            {
                .mclk = I2S_GPIO_UNUSED,
                .bclk = I2S_BCLK_GPIO_PIN,
                .ws = I2S_WS_GPIO_PIN,
                .dout = I2S_GPIO_UNUSED,
                .din = I2S_DIN_DOUT_PIN,
                .invert_flags =
                    {
                        .mclk_inv = 0,
                        .bclk_inv = 0,
                        .ws_inv = 0,
                    },
            },
    };

    i2s_channel_init_std_mode(g_rx_chan, &std_cfg);
    i2s_channel_enable(g_rx_chan);
}
