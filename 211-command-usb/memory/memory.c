
#include "memory.h"

#include <stdio.h>
#include <stdint.h>

#include "hardware/regs/addressmap.h"
#include "pico/stdlib.h"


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
