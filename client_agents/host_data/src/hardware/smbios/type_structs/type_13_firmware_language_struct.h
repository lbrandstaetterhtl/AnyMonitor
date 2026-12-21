#ifndef TYPE_13_FIRMWARE_LANGUAGE_STRUCT_H
#define TYPE_13_FIRMWARE_LANGUAGE_STRUCT_H

#include "../smbios.h"
#include <stdint.h>
#include <stddef.h>

#define SMBIOS_3_10_FIRMWARE_LANGUAGE_RAW_SIZE 22

#pragma pack(push, 1)

typedef struct
{
    SMBiosHeader header; // 0x00
    uint8_t installable_languages; // 0x04
    uint8_t flags; // 0x05
    uint8_t reserved[15]; // 0x06
    uint8_t current_language; // 0x15
} SMBIOS_Struct_FirmwareLanguageRaw;

#pragma pack(pop)

_Static_assert(sizeof(SMBIOS_Struct_FirmwareLanguageRaw) == SMBIOS_3_10_FIRMWARE_LANGUAGE_RAW_SIZE, "Invalid SMBIOS Type 13 size");


typedef struct
{
    int32_t installable_languages;
    const char* current_language;
} FirmwareLanguageInfoDefault;


typedef struct
{
    int32_t string_count;
    const uint8_t* string_data;
    size_t string_length;
} FirmwareLanguageInfoDetailed;


typedef struct
{
    int32_t handle;
    int32_t flags;
} FirmwareLanguageInfoFull;


typedef struct
{
    FirmwareLanguageInfoDefault basic;

    int has_detailed_info;
    FirmwareLanguageInfoDetailed detailed;

    int has_full_info;
    FirmwareLanguageInfoFull full;

} FirmwareLanguageInfo;

#endif
