#ifndef TYPE_11_OEM_STRINGS_STRUCT_H
#define TYPE_11_OEM_STRINGS_STRUCT_H

#include "../smbios.h"
#include <stdint.h>
#include <stddef.h>

#define SMBIOS_3_10_OEM_STRINGS_RAW_SIZE 5

#pragma pack(push, 1)

typedef struct
{
    SMBiosHeader header; // 0x00
    uint8_t string_count; // 0x04
} SMBIOS_Struct_OEMStringsRaw;

#pragma pack(pop)

_Static_assert(sizeof(SMBIOS_Struct_OEMStringsRaw) == SMBIOS_3_10_OEM_STRINGS_RAW_SIZE, "Invalid SMBIOS Type 11 size");


typedef struct
{
    int32_t string_count;
} OEMStringsInfoDefault;


typedef struct
{
    int32_t string_count;
    const uint8_t* string_data;
    size_t string_length;
} OEMStringsInfoDetailed;


typedef struct
{
    int32_t handle;
} OEMStringsInfoFull;


typedef struct
{
    OEMStringsInfoDefault basic;

    int has_detailed_info;
    OEMStringsInfoDetailed detailed;

    int has_full_info;
    OEMStringsInfoFull full;

} OEMStringsInfo;

#endif
