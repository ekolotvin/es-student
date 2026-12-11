#include "button-task/button-task.h"

#include "systime/systime.h"

#include <stddef.h>


static const uint64_t DEBOUNCE_US = 20000;

static const uint64_t LONG_PRESS_US = 1000000;


typedef enum
{
    BUTTON_STATE_RELEASED,
    BUTTON_STATE_PRESSING,
    BUTTON_STATE_PRESSED,
    BUTTON_STATE_RELEASING,

} button_state_t;


typedef struct
{
    button_state_t state;

    uint64_t transition_us;

    uint64_t press_start_us;

    uint32_t press_count;

    bool long_press_reported;

    button_task_callback_t press_callback;

    button_task_callback_t long_press_callback;

} button_data_t;


static button_data_t buttons[PLATFORM_BUTTON_COUNT];


void button_task_init(
    platform_button_t button,
    button_task_callback_t on_press,
    button_task_callback_t on_long_press)
{
    if ((unsigned)button >= PLATFORM_BUTTON_COUNT)
    {
        return;
    }

    buttons[button] = (button_data_t)
    {
        .state = BUTTON_STATE_RELEASED,

        .transition_us = 0,

        .press_start_us = 0,

        .press_count = 0,

        .long_press_reported = false,

        .press_callback = on_press,

        .long_press_callback = on_long_press,
    };
}


static void button_handle_one(platform_button_t button)
{
    button_data_t *data = &buttons[button];

    bool pressed = platform_button_read(button);

    uint64_t now_us = systime_us();


    switch (data->state)
    {
        case BUTTON_STATE_RELEASED:

            if (pressed)
            {
                data->transition_us = now_us;

                data->state = BUTTON_STATE_PRESSING;
            }

            break;


        case BUTTON_STATE_PRESSING:

            if (!pressed)
            {
                data->state = BUTTON_STATE_RELEASED;
            }

            else if (now_us - data->transition_us >=
                     DEBOUNCE_US)
            {
                data->state = BUTTON_STATE_PRESSED;

                data->press_count++;

                data->press_start_us = now_us;

                data->long_press_reported = false;


                // Если долгое действие отсутствует,
                // сообщаем о нажатии сразу.

                if (data->long_press_callback == NULL &&
                    data->press_callback != NULL)
                {
                    data->press_callback();
                }
            }

            break;


        case BUTTON_STATE_PRESSED:

            if (!pressed)
            {
                data->transition_us = now_us;

                data->state = BUTTON_STATE_RELEASING;
            }

            else if (
                data->long_press_callback != NULL &&
                !data->long_press_reported &&
                now_us - data->press_start_us >=
                    LONG_PRESS_US)
            {
                data->long_press_reported = true;

                data->long_press_callback();
            }

            break;


        case BUTTON_STATE_RELEASING:

            if (pressed)
            {
                data->state = BUTTON_STATE_PRESSED;
            }

            else if (now_us - data->transition_us >=
                     DEBOUNCE_US)
            {
                data->state = BUTTON_STATE_RELEASED;


                // Короткое нажатие выполняется
                // только при подтверждённом отпускании.

                if (data->long_press_callback != NULL &&
                    !data->long_press_reported &&
                    data->press_callback != NULL)
                {
                    data->press_callback();
                }
            }

            break;
    }
}


void button_task_handle(void)
{
    for (uint32_t i = 0;
         i < PLATFORM_BUTTON_COUNT;
         i++)
    {
        button_handle_one((platform_button_t)i);
    }
}


bool button_task_is_pressed(platform_button_t button)
{
    if ((unsigned)button >= PLATFORM_BUTTON_COUNT)
    {
        return false;
    }

    return buttons[button].state == BUTTON_STATE_PRESSED ||
           buttons[button].state == BUTTON_STATE_RELEASING;
}


uint32_t button_task_get_press_count(
    platform_button_t button)
{
    if ((unsigned)button >= PLATFORM_BUTTON_COUNT)
    {
        return 0;
    }

    return buttons[button].press_count;
}