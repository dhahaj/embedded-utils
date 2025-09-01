#ifndef EMBUTIL_HAL_H
#define EMBUTIL_HAL_H

#include <stdbool.h>
#include <stdint.h>

// Bind these to your existing HAL in one .c file of your app.
typedef struct {
    bool     (*gpio_read)(int pin);
    void     (*gpio_write)(int pin, bool level);
    uint16_t (*adc_read)(int channel);
    void     (*delay_ms)(uint16_t ms);
    uint32_t (*millis)(void);
} emb_hal_t;

// Define this exactly once in your application module.
extern emb_hal_t EMB_HAL;

#endif
