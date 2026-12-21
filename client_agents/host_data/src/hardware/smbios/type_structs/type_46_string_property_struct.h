#ifndef TYPE_46_STRING_PROPERTY_STRUCT_H
#define TYPE_46_STRING_PROPERTY_STRUCT_H

#include "../smbios.h"
#include <stdint.h>
#include <stddef.h>

#define SMBIOS_3_10_STRING_PROPERTY_RAW_SIZE 9

#pragma pack(push, 1)

typedef struct
{
    SMBiosHeader header; // 0x00
    uint16_t property_id; // 0x04
    uint8_t property_value; // 0x06
    uint16_t parent_handle; // 0x07
} SMBIOS_Struct_StringPropertyRaw;

#pragma pack(pop)

_Static_assert(sizeof(SMBIOS_Struct_StringPropertyRaw) == SMBIOS_3_10_STRING_PROPERTY_RAW_SIZE, "Invalid SMBIOS Type 46 size");


typedef struct
{
    int32_t property_id;
    const char* property_value;
} StringPropertyInfoDefault;


typedef struct
{
    int32_t parent_handle;
} StringPropertyInfoDetailed;


typedef struct
{
    int32_t handle;
} StringPropertyInfoFull;


typedef struct
{
    StringPropertyInfoDefault basic;

    int has_detailed_info;
    StringPropertyInfoDetailed detailed;

    int has_full_info;
    StringPropertyInfoFull full;

} StringPropertyInfo;

#endif
