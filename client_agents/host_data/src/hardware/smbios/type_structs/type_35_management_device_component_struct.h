#ifndef TYPE_35_MANAGEMENT_DEVICE_COMPONENT_STRUCT_H
#define TYPE_35_MANAGEMENT_DEVICE_COMPONENT_STRUCT_H

#include "../smbios.h"
#include <stdint.h>
#include <stddef.h>

#define SMBIOS_3_10_MANAGEMENT_DEVICE_COMPONENT_RAW_SIZE 11

#pragma pack(push, 1)

typedef struct
{
    SMBiosHeader header; // 0x00
    uint8_t description; // 0x04
    uint16_t management_device_handle; // 0x05
    uint16_t component_handle; // 0x07
    uint16_t threshold_handle; // 0x09
} SMBIOS_Struct_ManagementDeviceComponentRaw;

#pragma pack(pop)

_Static_assert(sizeof(SMBIOS_Struct_ManagementDeviceComponentRaw) == SMBIOS_3_10_MANAGEMENT_DEVICE_COMPONENT_RAW_SIZE, "Invalid SMBIOS Type 35 size");


typedef struct
{
    const char* description;
    int32_t management_device_handle;
} ManagementDeviceComponentInfoDefault;


typedef struct
{
    int32_t component_handle;
    int32_t threshold_handle;
} ManagementDeviceComponentInfoDetailed;


typedef struct
{
    int32_t handle;
} ManagementDeviceComponentInfoFull;


typedef struct
{
    ManagementDeviceComponentInfoDefault basic;

    int has_detailed_info;
    ManagementDeviceComponentInfoDetailed detailed;

    int has_full_info;
    ManagementDeviceComponentInfoFull full;

} ManagementDeviceComponentInfo;

#endif
