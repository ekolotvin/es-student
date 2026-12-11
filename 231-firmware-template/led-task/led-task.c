#include "led-task.h"

#include "pico/stdlib.h"


static const uint LED_PIN = 25;

static led_state_t led_state = LED_STATE_OFF;

static uint32_t led_period_ms = 1000;

static uint64_t last_toggle_us = 0;


static bool period_elapsed(uint64_t *last_us,
                           uint64_t period_us)
{
    uint64_t now_us = time_us_64();

    if (now_us - *last_us < period_us)
    {
        return false;
    }

    *last_us += period_us;

    // Пропущенные переключения не догоняем
    if (now_us - *last_us >= period_us)
    {
        *last_us = now_us;
    }

    return true;
}


void led_task_init(void)
{
    gpio_init(LED_PIN);

    gpio_set_dir(LED_PIN, GPIO_OUT);

    led_period_ms = 1000;

    led_task_set_state(LED_STATE_BLINK);
}


void led_task_set_state(led_state_t state)
{
    led_state = state;

    switch (led_state)
    {
        case LED_STATE_OFF:

            gpio_put(LED_PIN, false);

            break;

        case LED_STATE_ON:

            gpio_put(LED_PIN, true);

            break;

        case LED_STATE_BLINK:

            gpio_put(LED_PIN, true);

            last_toggle_us = time_us_64();

            break;
    }
}


led_state_t led_task_get_state(void)
{
    return led_state;
}


bool led_task_set_period_ms(uint32_t period_ms)
{
    if (period_ms == 0)
    {
        return false;
    }

    led_period_ms = period_ms;

    last_toggle_us = time_us_64();

    return true;
}


uint32_t led_task_get_period_ms(void)
{
    return led_period_ms;
}


void led_task_handle(void)
{
    switch (led_state)
    {
        case LED_STATE_OFF:

        case LED_STATE_ON:

            break;

        case LED_STATE_BLINK:

            if (period_elapsed(
                &last_toggle_us,
                (uint64_t)led_period_ms * 1000 / 2))
            {
                gpio_put(LED_PIN, !gpio_get(LED_PIN));
            }

            break;
    }
}

void led_task_next_state(void)
{
    switch (led_task_get_state())
    {
        case LED_STATE_OFF:

            led_task_set_state(LED_STATE_ON);

            break;

        case LED_STATE_ON:

            led_task_set_state(LED_STATE_BLINK);

            break;

        case LED_STATE_BLINK:

            led_task_set_state(LED_STATE_OFF);

            break;
    }
}