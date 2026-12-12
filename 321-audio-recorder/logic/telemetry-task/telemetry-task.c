#include "telemetry-task.h"

#include "platform/platform.h"
#include "systime/systime.h"

#include <stddef.h>

#define TELEMETRY_MIN_PERIOD_MS 10

static telemetry_state_t state = TELEMETRY_STATE_IDLE;

static telemetry_task_callback_t record_callback = NULL;

static uint32_t period_ms = 100;
static uint64_t last_us = 0;

static bool first_record = false;


void telemetry_task_init(
    telemetry_task_callback_t on_record)
{
    record_callback = on_record;

    state = TELEMETRY_STATE_IDLE;
    period_ms = 100;
    last_us = 0;
    first_record = false;
}


bool telemetry_task_start(uint32_t new_period_ms)
{
    if (new_period_ms < TELEMETRY_MIN_PERIOD_MS)
    {
        return false;
    }

    period_ms = new_period_ms;

    first_record = true;

    state = TELEMETRY_STATE_RUN;

    return true;
}


void telemetry_task_stop(void)
{
    state = TELEMETRY_STATE_IDLE;
}


void telemetry_task_handle(void)
{
    switch (state)
    {
        case TELEMETRY_STATE_IDLE:
            break;

        case TELEMETRY_STATE_RUN:
        {
            uint64_t period_us =
                (uint64_t)period_ms * 1000;

            if (first_record)
            {
                last_us = systime_us();
                first_record = false;
            }
            else if (!systime_period_elapsed(
                         &last_us, period_us))
            {
                break;
            }

            telemetry_record_t record;

            record.time_us = systime_us();
            record.voltage_v = platform_voltage_read();
            record.temp_c = platform_temp_read();

            if (record_callback != NULL)
            {
                record_callback(&record);
            }

            break;
        }
    }
}


telemetry_state_t telemetry_task_get_state(void)
{
    return state;
}


uint32_t telemetry_task_get_period_ms(void)
{
    return period_ms;
}