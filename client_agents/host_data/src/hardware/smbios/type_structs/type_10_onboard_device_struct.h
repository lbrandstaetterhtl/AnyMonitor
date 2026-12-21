#ifndef TYPE_10_ONBOARD_DEVICE_STRUCT_H
#define TYPE_10_ONBOARD_DEVICE_STRUCT_H

#include "../smbios.h"
#include <stdint.h>
#include <stddef.h>

#define SMBIOS_3_10_ONBOARD_DEVICE_RAW_SIZE 4

#pragma pack(push, 1)

typedef struct
{
    SMBiosHeader header; // 0x00

} SMBIOS_Struct_OnboardDeviceRaw;

#pragma pack(pop)

_Static_assert(sizeof(SMBIOS_Struct_OnboardDeviceRaw) == SMBIOS_3_10_ONBOARD_DEVICE_RAW_SIZE, "Invalid SMBIOS Type 10 size");


typedef struct
{
    int32_t device_count;
} OnboardDeviceInfoDefault;


typedef struct
{
    int32_t device_count;
    const uint8_t* string_data;
    size_t string_length;
    const uint8_t* devices;
} OnboardDeviceInfoDetailed;


typedef struct
{
    int32_t handle;
} OnboardDeviceInfoFull;


typedef struct
{
    OnboardDeviceInfoDefault basic;

    int has_detailed_info;
    OnboardDeviceInfoDetailed detailed;

    int has_full_info;
    OnboardDeviceInfoFull full;

} OnboardDeviceInfo;

#endif
