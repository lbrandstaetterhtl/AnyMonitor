#ifndef TYPE_00_BIOS_STRUCT_H
#define TYPE_00_BIOS_STRUCT_H

#include "../smbios.h"
#include <stdint.h>
#include <stddef.h>

#define SMBIOS_3_10_BIOS_RAW_SIZE 26

#pragma pack(push, 1)

typedef struct
{
    SMBiosHeader header;                  // 0x00

    // SMBIOS 2.0
    uint8_t vendor;                       // 0x04
    uint8_t bios_version;                 // 0x05
    uint16_t starting_address_segment;    // 0x06
    uint8_t release_date;                 // 0x08
    uint8_t rom_size;                     // 0x09
    uint64_t characteristics;             // 0x0A

    // SMBIOS 2.1
    uint8_t characteristics_extension_1;  // 0x12

    // SMBIOS 2.3
    uint8_t characteristics_extension_2;  // 0x13

    // SMBIOS 2.4
    uint8_t bios_major_release;            // 0x14
    uint8_t bios_minor_release;            // 0x15
    uint8_t ec_major_release;              // 0x16
    uint8_t ec_minor_release;              // 0x17

    // SMBIOS 3.1
    uint16_t extended_rom_size;            // 0x18

} SMBIOS_Struct_BIOSRaw;

#pragma pack(pop)

_Static_assert(
    sizeof(SMBIOS_Struct_BIOSRaw) == SMBIOS_3_10_BIOS_RAW_SIZE,
    "Invalid SMBIOS Type 0 size"
);

// Parsed structs


typedef struct
{
    const char* vendor;
    const char* bios_version;
    const char* release_date;

    int8_t uefi_supported;

} BIOSInfoDefault;


typedef struct
{
    int64_t rom_size_bytes;

    int16_t bios_major_release;
    int16_t bios_minor_release;

    int16_t ec_major_release;
    int16_t ec_minor_release;

    int8_t acpi_supported;
    int8_t bios_upgradeable;
    int8_t virtual_machine_indicated;

} BIOSInfoDetailed;


typedef struct
{
    int32_t handle;
    int32_t starting_address_segment;

    uint64_t characteristics;

    int16_t characteristics_extension_1;
    int16_t characteristics_extension_2;

    int8_t has_characteristics;

} BIOSInfoFull;


typedef struct
{
    BIOSInfoDefault basic;

    int has_detailed_info;
    BIOSInfoDetailed detailed;

    int has_full_info;
    BIOSInfoFull full;

} BIOSInfo;

#endif