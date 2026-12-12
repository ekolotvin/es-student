#include "stream-task.h"
#include "platform/platform.h"

#include <stddef.h>


static stream_state_t state = STREAM_STATE_IDLE;

static stream_task_callback_t frame_callback = NULL;

static uint8_t stream_bits = 16;

static uint16_t frame_number;

static uint32_t frames;
static uint32_t samples_total;
static uint32_t overruns;


void stream_task_init(stream_task_callback_t on_frame)
{
    frame_callback = on_frame;

    state = STREAM_STATE_IDLE;

    frame_number = 0;
    frames = 0;
    samples_total = 0;
    overruns = 0;
}


bool stream_task_start(uint8_t bits)
{
    if (state == STREAM_STATE_RUN || frame_callback == NULL)
    {
        return false;
    }

    if (!platform_stream_start(bits))
    {
        return false;
    }

    stream_bits = bits;

    frame_number = 0;
    frames = 0;
    samples_total = 0;
    overruns = 0;

    state = STREAM_STATE_RUN;

    return true;
}


void stream_task_stop(void)
{
    if (state == STREAM_STATE_RUN)
    {
        platform_stream_stop();

        overruns = platform_stream_overruns();

        state = STREAM_STATE_IDLE;
    }
}


void stream_task_handle(void)
{
    if (state != STREAM_STATE_RUN)
    {
        return;
    }

    uint32_t samples;

    const uint8_t *data = platform_stream_next(&samples);

    if (data == NULL)
    {
        return;
    }

    stream_header_t header = {
        .sync_word = STREAM_SYNC_WORD,
        .number = frame_number,
        .count = (uint16_t)samples,
    };

    uint32_t bytes = samples * (stream_bits / 8);

    frame_callback(&header, data, bytes);

    platform_stream_release();

    frame_number++;

    frames++;

    samples_total += samples;
}


stream_state_t stream_task_get_state(void)
{
    return state;
}


uint8_t stream_task_get_bits(void)
{
    return stream_bits;
}


uint32_t stream_task_get_frames(void)
{
    return frames;
}


uint32_t stream_task_get_samples(void)
{
    return samples_total;
}


uint32_t stream_task_get_overruns(void)
{
    if (state == STREAM_STATE_RUN)
    {
        return platform_stream_overruns();
    }

    return overruns;
}