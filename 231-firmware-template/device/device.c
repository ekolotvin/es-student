#include "device.h"

#include <stdio.h>
#include <stdint.h>

#include "pico/unique_id.h"
#include "pico/version.h"

#include "hardware/regs/addressmap.h"
#include "hardware/regs/sysinfo.h"


void device_info(void)
{
    char serial[17];

    pico_get_unique_board_id_string(
        serial,
        sizeof(serial)
    );

    volatile uint32_t *chip_id =
        (volatile uint32_t *)
        (SYSINFO_BASE + SYSINFO_CHIP_ID_OFFSET);

    uint32_t chip = *chip_id;

    uint32_t manufacturer =
        (chip & SYSINFO_CHIP_ID_MANUFACTURER_BITS)
        >> SYSINFO_CHIP_ID_MANUFACTURER_LSB;

    uint32_t part =
        (chip & SYSINFO_CHIP_ID_PART_BITS)
        >> SYSINFO_CHIP_ID_PART_LSB;

    uint32_t revision =
        (chip & SYSINFO_CHIP_ID_REVISION_BITS)
        >> SYSINFO_CHIP_ID_REVISION_LSB;

    printf("name: %s\n", DEVICE_NAME);

    printf("version: %s\n", FIRMWARE_VERSION);

    printf("project: %s\n", DEVICE_PROJECT);

    printf("repo: %s\n", DEVICE_REPO);

    printf("board: %s\n", DEVICE_BOARD);

    printf("serial: %s\n", serial);

    printf(
        "chip: manufacturer 0x%03x, part 0x%04x, revision %u\n",
        (unsigned)manufacturer,
        (unsigned)part,
        (unsigned)revision
    );

    printf("pico-sdk: %s\n", PICO_SDK_VERSION_STRING);
}