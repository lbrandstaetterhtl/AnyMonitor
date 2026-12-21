#ifndef TYPE_12_SYSTEM_CONFIG_STRUCT_H
#define TYPE_12_SYSTEM_CONFIG_STRUCT_H

#include "../smbios.h"
#include <stdint.h>
#include <stddef.h>

#define SMBIOS_3_10_SYSTEM_CONFIG_RAW_SIZE 5

#pragma pack(push, 1)

typedef struct
{
    SMBiosHeader header; // 0x00
    uint8_t string_count; // 0x04
} SMBIOS_Struct_SystemConfigRaw;

#pragma pack(pop)

_Static_assert(sizeof(SMBIOS_Struct_SystemConfigRaw) == SMBIOS_3_10_SYSTEM_CONFIG_RAW_SIZE, "Invalid SMBIOS Type 12 size");


typedef struct
{
    int32_t string_count;
} SystemConfigInfoDefault;


typedef struct
{
    int32_t string_count;
    const uint8_t* string_data;
    size_t string_length;
} SystemConfigInfoDetailed;


typedef struct
{
    int32_t handle;
} SystemConfigInfoFull;


typedef struct
{
    SystemConfigInfoDefault basic;

    int has_detailed_info;
    SystemConfigInfoDetailed detailed;

    int has_full_info;
    SystemConfigInfoFull full;

} SystemConfigInfo;

#endif
