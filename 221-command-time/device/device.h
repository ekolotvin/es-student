
#pragma once

#include <stdint.h>

#define DEVICE_NAME "es-led-module"
#define FIRMWARE_VERSION "1.1.0"
#define DEVICE_PROJECT "221-command-time"
#define DEVICE_REPO "https://github.com/ekolotvin/es-student"

#ifndef DEVICE_BOARD
#define DEVICE_BOARD "unknown"
#endif


// Структура паспорта устройства

struct info_t
{
    uint32_t version;
    char name[13];
    uint8_t revision;
};

// Объявление глобальной переменной

extern struct info_t device_card;


// Функции модуля device

void device_info(void);
void dev_info(void);
