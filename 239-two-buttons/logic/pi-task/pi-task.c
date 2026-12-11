#include "pi-task/pi-task.h"

#include "systime/systime.h"


// Один член ряда: около 585 тактов.
// При 125 МГц: 585 / 125 = 4.68 мкс.
// 100 членов: около 468 мкс, меньше 0.5 мс.

#define PI_TERMS_PER_CALL 100u


static pi_state_t pi_state = PI_STATE_NOT_STARTED;

static uint32_t pi_terms = 0;

static uint32_t pi_k = 0;

static double pi_sum = 0.0;

static double pi_sign = 1.0;

static double pi_result = 0.0;

static uint64_t pi_start_us = 0;

static uint64_t pi_end_us = 0;


bool pi_task_start(uint32_t terms)
{
    if (pi_state == PI_STATE_RUNNING || terms == 0)
    {
        return false;
    }

    pi_terms = terms;

    pi_k = 0;

    pi_sum = 0.0;

    pi_sign = 1.0;

    pi_result = 0.0;

    pi_start_us = systime_us();

    pi_end_us = 0;

    pi_state = PI_STATE_RUNNING;

    return true;
}


void pi_task_handle(void)
{
    if (pi_state != PI_STATE_RUNNING)
    {
        return;
    }

    uint32_t end = pi_k + PI_TERMS_PER_CALL;

    // Защита от переполнения uint32_t
    // и выхода за заданное число членов.

    if (end < pi_k || end > pi_terms)
    {
        end = pi_terms;
    }

    while (pi_k < end)
    {
        pi_sum += pi_sign / (2.0 * pi_k + 1.0);

        pi_sign = -pi_sign;

        pi_k++;
    }

    if (pi_k == pi_terms)
    {
        pi_result = 4.0 * pi_sum;

        pi_end_us = systime_us();

        pi_state = PI_STATE_DONE;
    }
}


pi_state_t pi_task_get_state(void)
{
    return pi_state;
}


bool pi_task_get_result(double *result,
                        uint64_t *spent_ms)
{
    if (pi_state != PI_STATE_DONE)
    {
        return false;
    }

    *result = pi_result;

    *spent_ms = (pi_end_us - pi_start_us) / 1000;

    return true;
}