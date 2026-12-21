#ifndef TYPE_14_GROUP_ASSOCIATIONS_STRUCT_H
#define TYPE_14_GROUP_ASSOCIATIONS_STRUCT_H

#include "../smbios.h"
#include <stdint.h>
#include <stddef.h>

#define SMBIOS_3_10_GROUP_ASSOCIATIONS_RAW_SIZE 5

#pragma pack(push, 1)

typedef struct
{
    SMBiosHeader header; // 0x00
    uint8_t group_name; // 0x04
} SMBIOS_Struct_GroupAssociationsRaw;

#pragma pack(pop)

_Static_assert(sizeof(SMBIOS_Struct_GroupAssociationsRaw) == SMBIOS_3_10_GROUP_ASSOCIATIONS_RAW_SIZE, "Invalid SMBIOS Type 14 size");


typedef struct
{
    const char* group_name;
} GroupAssociationsInfoDefault;


typedef struct
{
    int32_t formatted_length;
} GroupAssociationsInfoDetailed;


typedef struct
{
    int32_t handle;
    int32_t item_count;
    const uint8_t* items;
} GroupAssociationsInfoFull;


typedef struct
{
    GroupAssociationsInfoDefault basic;

    int has_detailed_info;
    GroupAssociationsInfoDetailed detailed;

    int has_full_info;
    GroupAssociationsInfoFull full;

} GroupAssociationsInfo;

#endif
