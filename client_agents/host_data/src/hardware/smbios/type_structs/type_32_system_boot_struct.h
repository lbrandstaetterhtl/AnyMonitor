#ifndef TYPE_32_SYSTEM_BOOT_STRUCT_H
#define TYPE_32_SYSTEM_BOOT_STRUCT_H

#include "../smbios.h"
#include <stdint.h>
#include <stddef.h>

#define SMBIOS_3_10_SYSTEM_BOOT_RAW_SIZE 11

#pragma pack(push, 1)

typedef struct
{
    SMBiosHeader header; // 0x00
    uint8_t reserved[6]; // 0x04
    uint8_t boot_status; // 0x0A
} SMBIOS_Struct_SystemBootRaw;

#pragma pack(pop)

_Static_assert(sizeof(SMBIOS_Struct_SystemBootRaw) == SMBIOS_3_10_SYSTEM_BOOT_RAW_SIZE, "Invalid SMBIOS Type 32 size");


typedef struct
{
    int32_t boot_status;
} SystemBootInfoDefault;


typedef struct
{
    int32_t additional_data_length;
    const uint8_t* additional_data;
} SystemBootInfoDetailed;


typedef struct
{
    int32_t handle;
} SystemBootInfoFull;


typedef struct
{
    SystemBootInfoDefault basic;

    int has_detailed_info;
    SystemBootInfoDetailed detailed;

    int has_full_info;
    SystemBootInfoFull full;

} SystemBootInfo;

#endif
