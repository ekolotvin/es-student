#include "stdio-text-protocol/stdio-text-protocol.h"

#include "pico/stdlib.h"
#include <stdio.h>
#include <string.h>

static char line[STDIO_TEXT_PROTOCOL_LINE_SIZE];
static uint32_t line_length = 0;
static bool truncated = false;

static command_t command;


void stdio_text_protocol_init(void)
{
    line_length = 0;
    truncated = false;
}


static const command_t *parse_line(void)
{
    memset(&command, 0, sizeof(command));

    command.truncated = truncated;

    char *p = line;

    while (*p != '\0')
    {
        while (*p == ' ')
        {
            *p = '\0';
            p++;
        }

        if (*p == '\0')
        {
            break;
        }

        char *word = p;

        while (*p != '\0' && *p != ' ')
        {
            p++;
        }

        if (*p == ' ')
        {
            *p = '\0';
            p++;
        }

        if (command.name == NULL)
        {
            command.name = word;
        }
        else if (command.argc < STDIO_TEXT_PROTOCOL_MAX_ARGS)
        {
            command.argv[command.argc++] = word;
        }
        else
        {
            command.truncated = true;
        }
    }

    if (command.name == NULL && !command.truncated)
    {
        return NULL;
    }

    return &command;
}


const command_t *stdio_text_protocol_handle(void)
{
    int ch = getchar_timeout_us(0);

    if (ch == PICO_ERROR_TIMEOUT)
    {
        return NULL;
    }

    // Конец строки
    if (ch == '\r' || ch == '\n')
    {
        if (line_length == 0 && !truncated)
        {
            return NULL;
        }

        putchar('\n');

        line[line_length] = '\0';

        const command_t *result = parse_line();

        line_length = 0;
        truncated = false;

        return result;
    }

    // Backspace
    if (ch == 0x08 || ch == 0x7f)
    {
        if (line_length > 0 && !truncated)
        {
            line_length--;

            printf("\b \b");
        }

        return NULL;
    }

    // Печатные символы
    if (ch >= 32 && ch <= 126)
    {
        if (line_length < STDIO_TEXT_PROTOCOL_LINE_SIZE - 1
            && !truncated)
        {
            line[line_length++] = (char)ch;

            putchar(ch);
        }
        else
        {
            truncated = true;
        }
    }

    return NULL;
}