#ifndef TYPE_36_MANAGEMENT_DEVICE_THRESHOLD_STRUCT_H
#define TYPE_36_MANAGEMENT_DEVICE_THRESHOLD_STRUCT_H

#include "../smbios.h"
#include <stdint.h>
#include <stddef.h>

#define SMBIOS_3_10_MANAGEMENT_DEVICE_THRESHOLD_RAW_SIZE 16

#pragma pack(push, 1)

typedef struct
{
    SMBiosHeader header; // 0x00
    uint16_t lower_non_critical_raw; // 0x04
    uint16_t upper_non_critical_raw; // 0x06
    uint16_t lower_critical_raw; // 0x08
    uint16_t upper_critical_raw; // 0x0A
    uint16_t lower_non_recoverable_raw; // 0x0C
    uint16_t upper_non_recoverable_raw; // 0x0E
} SMBIOS_Struct_ManagementDeviceThresholdRaw;

#pragma pack(pop)

_Static_assert(sizeof(SMBIOS_Struct_ManagementDeviceThresholdRaw) == SMBIOS_3_10_MANAGEMENT_DEVICE_THRESHOLD_RAW_SIZE, "Invalid SMBIOS Type 36 size");


typedef struct
{
    int32_t lower_non_critical_raw;
    int32_t upper_non_critical_raw;
} ManagementDeviceThresholdInfoDefault;


typedef struct
{
    int32_t lower_critical_raw;
    int32_t upper_critical_raw;
} ManagementDeviceThresholdInfoDetailed;


typedef struct
{
    int32_t handle;
    int32_t lower_non_recoverable_raw;
    int32_t upper_non_recoverable_raw;
} ManagementDeviceThresholdInfoFull;


typedef struct
{
    ManagementDeviceThresholdInfoDefault basic;

    int has_detailed_info;
    ManagementDeviceThresholdInfoDetailed detailed;

    int has_full_info;
    ManagementDeviceThresholdInfoFull full;

} ManagementDeviceThresholdInfo;

#endif
