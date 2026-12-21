#ifndef TYPE_41_ONBOARD_DEVICE_EXTENDED_STRUCT_H
#define TYPE_41_ONBOARD_DEVICE_EXTENDED_STRUCT_H

#include "../smbios.h"
#include <stdint.h>
#include <stddef.h>

#define SMBIOS_3_10_ONBOARD_DEVICE_EXTENDED_RAW_SIZE 11

#pragma pack(push, 1)

typedef struct
{
    SMBiosHeader header; // 0x00
    uint8_t reference_designation; // 0x04
    uint8_t device_type_raw; // 0x05
    uint8_t device_type_instance; // 0x06
    uint16_t segment_group; // 0x07
    uint8_t bus_number; // 0x09
    uint8_t device_function_raw; // 0x0A
} SMBIOS_Struct_OnboardDeviceExtendedRaw;

#pragma pack(pop)

_Static_assert(sizeof(SMBIOS_Struct_OnboardDeviceExtendedRaw) == SMBIOS_3_10_ONBOARD_DEVICE_EXTENDED_RAW_SIZE, "Invalid SMBIOS Type 41 size");


typedef struct
{
    const char* reference_designation;
    int32_t device_type;
    int32_t enabled;
} OnboardDeviceExtendedInfoDefault;


typedef struct
{
    int32_t device_type_instance;
    int32_t segment_group;
    int32_t bus_number;
} OnboardDeviceExtendedInfoDetailed;


typedef struct
{
    int32_t handle;
    int32_t device_type_raw;
    int32_t device_function_raw;
} OnboardDeviceExtendedInfoFull;


typedef struct
{
    OnboardDeviceExtendedInfoDefault basic;

    int has_detailed_info;
    OnboardDeviceExtendedInfoDetailed detailed;

    int has_full_info;
    OnboardDeviceExtendedInfoFull full;

} OnboardDeviceExtendedInfo;

#endif
