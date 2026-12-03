
#include "memory.h"

#include <stdio.h>
#include <stdint.h>

#include "hardware/regs/addressmap.h"
#include "pico/stdlib.h"
#include <stdlib.h>
#include "command.h"
#include "device.h"
#include "led.h"
#include "hardware/gpio.h"

#define VECTOR_TABLE 0x10000100
#define GPIO_IN_ADDR 0xd0000004

int main(void);

uint32_t data_variable = 100;
uint32_t bss_variable;
// Символы линкера

extern char __flash_binary_start;
extern char __flash_binary_end;

extern char __boot2_start__;
extern char __boot2_end__;

extern char __etext;

extern char __data_start__;
extern char __data_end__;

extern char __bss_start__;
extern char __bss_end__;

extern char __HeapLimit;

extern char __StackBottom;
extern char __StackTop;


// Размеры памяти RP2040

#define SRAM_SIZE (264u * 1024u)
#define ROM_SIZE  (16u * 1024u)


// Вывод строки таблицы

static void row(const char *name,
                uintptr_t start,
                uintptr_t end)
{
    printf("%-10s 0x%08x 0x%08x %8u\n",
           name,
           (unsigned)start,
           (unsigned)end,
           (unsigned)(end - start));
}


// Информация о памяти

void mem_info(void)
{
    uintptr_t flash_start = XIP_BASE;
    uintptr_t flash_end = XIP_BASE + PICO_FLASH_SIZE_BYTES;

    uintptr_t sram_start = SRAM_BASE;
    uintptr_t sram_end = SRAM_BASE + SRAM_SIZE;

    uintptr_t rom_start = ROM_BASE;
    uintptr_t rom_end = ROM_BASE + ROM_SIZE;

    uintptr_t image_start = (uintptr_t)&__flash_binary_start;
    uintptr_t image_end = (uintptr_t)&__flash_binary_end;

    uintptr_t boot2_start = (uintptr_t)&__boot2_start__;
    uintptr_t boot2_end = (uintptr_t)&__boot2_end__;

    uintptr_t text_start = boot2_end;
    uintptr_t text_end = (uintptr_t)&__etext;

    uintptr_t data_ram_start = (uintptr_t)&__data_start__;
    uintptr_t data_ram_end = (uintptr_t)&__data_end__;

    unsigned data_size = data_ram_end - data_ram_start;

    uintptr_t data_flash_start = text_end;
    uintptr_t data_flash_end = data_flash_start + data_size;

    uintptr_t bss_start = (uintptr_t)&__bss_start__;
    uintptr_t bss_end = (uintptr_t)&__bss_end__;

    uintptr_t heap_start = bss_end;
    uintptr_t heap_end = (uintptr_t)&__HeapLimit;

    uintptr_t stack_start = (uintptr_t)&__StackBottom;
    uintptr_t stack_end = (uintptr_t)&__StackTop;


    // Таблица областей памяти

    printf("area       start      end        size\n");

    row("flash", flash_start, flash_end);
    row("sram", sram_start, sram_end);
    row("rom", rom_start, rom_end);

    row("image", image_start, image_end);
    row("free", image_end, flash_end);

    row("boot2", boot2_start, boot2_end);
    row("text", text_start, text_end);

    row("data flash", data_flash_start, data_flash_end);
    row("data ram", data_ram_start, data_ram_end);

    row("bss", bss_start, bss_end);
    row("heap", heap_start, heap_end);
    row("stack", stack_start, stack_end);


    // Размеры областей

    unsigned image_size = image_end - image_start;
    unsigned flash_free = flash_end - image_end;

    unsigned boot2_size = boot2_end - boot2_start;
    unsigned text_size = text_end - text_start;

    unsigned bss_size = bss_end - bss_start;
    unsigned heap_size = heap_end - heap_start;
    unsigned stack_size = stack_end - stack_start;

    unsigned ram_used = data_size + bss_size;


    // Итоговая информация

    printf("\ntotal\n");

    printf("  flash image %8u = boot2 %u + text %u + data %u\n",
           image_size, boot2_size, text_size, data_size);

    printf("  flash free  %8u of %u\n",
           flash_free, (unsigned)PICO_FLASH_SIZE_BYTES);

    printf("  ram used    %8u = data %u + bss %u\n",
           ram_used, data_size, bss_size);

    printf("  ram free    %8u for heap and %u for stack\n",
           heap_size, stack_size);
}

void fw_info(void)
{
    // Увеличиваем глобальные переменные
    data_variable++;
    bss_variable++;

    // Адреса машинного кода функций
    uint16_t *main_code =
        (uint16_t *)((uintptr_t)main & ~1u);

    uint16_t *fw_info_code =
        (uint16_t *)((uintptr_t)fw_info & ~1u);

    // Переменная на стеке
    uint32_t stack_variable = 1946;

    // Выделение памяти в куче
    uint32_t *heap_variable = malloc(sizeof(uint32_t));

    if (heap_variable != NULL)
    {
        *heap_variable = 1951;
    }

    // Заголовок таблицы
    printf("object          address     value\n");

    // Адреса функций и первые полуслова кода
    printf("%-15s 0x%08x  0x%04x\n",
           "main",
           (unsigned)(uintptr_t)main,
           (unsigned)*main_code);

    printf("%-15s 0x%08x  0x%04x\n",
           "fw_info",
           (unsigned)(uintptr_t)fw_info,
           (unsigned)*fw_info_code);

    // Адрес таблицы команд
    printf("%-15s 0x%08x\n",
           "commands",
           (unsigned)(uintptr_t)commands);

    // Адреса обработчиков команд
    for (uint i = 0; i < command_count; i++)
    {
        printf("- %-13s 0x%08x\n",
               commands[i].name,
               (unsigned)(uintptr_t)commands[i].handler);
    }

    // Константы устройства
    printf("%-15s 0x%08x  %s\n",
           "DEVICE_PROJECT",
           (unsigned)(uintptr_t)DEVICE_PROJECT,
           DEVICE_PROJECT);

    printf("%-15s 0x%08x  %s\n",
           "DEVICE_BOARD",
           (unsigned)(uintptr_t)DEVICE_BOARD,
           DEVICE_BOARD);

    // Глобальная переменная в .data
    printf("%-15s 0x%08x  %u\n",
           "data_variable",
           (unsigned)(uintptr_t)&data_variable,
           (unsigned)data_variable);

    // Глобальная переменная в .bss
    printf("%-15s 0x%08x  %u\n",
           "bss_variable",
           (unsigned)(uintptr_t)&bss_variable,
           (unsigned)bss_variable);

    // Локальная переменная на стеке
    printf("%-15s 0x%08x  %u\n",
           "stack_variable",
           (unsigned)(uintptr_t)&stack_variable,
           (unsigned)stack_variable);

    // Блок памяти в куче
    if (heap_variable != NULL)
    {
        printf("%-15s 0x%08x  %u\n",
               "heap_variable",
               (unsigned)(uintptr_t)heap_variable,
               (unsigned)*heap_variable);
    }
    else
    {
        printf("heap_variable   allocation failed\n");
    }

    // Освобождаем выделенную память
    free(heap_variable);
}


void boot_info(void)
{
    // Указатель на таблицу векторов
    const uint32_t *vectors =
        (const uint32_t *)VECTOR_TABLE;

    // Первые два слова таблицы
    uint32_t stack_top = vectors[0];
    uint32_t reset_handler = vectors[1];

    // Указатель на регистр GPIO_IN
    volatile const uint32_t *gpio_in =
        (volatile const uint32_t *)GPIO_IN_ADDR;

    // Получаем состояние вывода светодиода
    uint32_t level = (*gpio_in >> led_pin()) & 1u;

    // Информация о таблице векторов
    printf("vector table   0x%08x\n",
           (unsigned)VECTOR_TABLE);

    printf("  stack top    0x%08x\n",
           (unsigned)stack_top);

    printf("  reset        0x%08x\n",
           (unsigned)reset_handler);

    printf("  reset (even) 0x%08x\n",
           (unsigned)(reset_handler & ~1u));

    // Информация о регистре GPIO_IN
    printf("gpio in        0x%08x\n",
           (unsigned)GPIO_IN_ADDR);

    printf("  led bit      %u\n",
           (unsigned)level);

    printf("  gpio_get     %u\n",
           (unsigned)gpio_get(led_pin()));
}
