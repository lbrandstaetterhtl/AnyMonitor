#ifndef TYPE_40_ADDITIONAL_INFORMATION_STRUCT_H
#define TYPE_40_ADDITIONAL_INFORMATION_STRUCT_H

#include "../smbios.h"
#include <stdint.h>
#include <stddef.h>

#define SMBIOS_3_10_ADDITIONAL_INFORMATION_RAW_SIZE 5

#pragma pack(push, 1)

typedef struct
{
    SMBiosHeader header; // 0x00
    uint8_t entry_count; // 0x04
} SMBIOS_Struct_AdditionalInformationRaw;

#pragma pack(pop)

_Static_assert(sizeof(SMBIOS_Struct_AdditionalInformationRaw) == SMBIOS_3_10_ADDITIONAL_INFORMATION_RAW_SIZE, "Invalid SMBIOS Type 40 size");


typedef struct
{
    int32_t entry_count;
} AdditionalInformationInfoDefault;


typedef struct
{
    int32_t entry_count;
    size_t entries_length;
    const uint8_t* string_data;
    size_t string_length;
    const uint8_t* entries;
} AdditionalInformationInfoDetailed;


typedef struct
{
    int32_t handle;
} AdditionalInformationInfoFull;


typedef struct
{
    AdditionalInformationInfoDefault basic;

    int has_detailed_info;
    AdditionalInformationInfoDetailed detailed;

    int has_full_info;
    AdditionalInformationInfoFull full;

} AdditionalInformationInfo;

#endif
