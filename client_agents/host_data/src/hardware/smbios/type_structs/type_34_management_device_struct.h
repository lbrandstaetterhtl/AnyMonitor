#ifndef TYPE_34_MANAGEMENT_DEVICE_STRUCT_H
#define TYPE_34_MANAGEMENT_DEVICE_STRUCT_H

#include "../smbios.h"
#include <stdint.h>
#include <stddef.h>

#define SMBIOS_3_10_MANAGEMENT_DEVICE_RAW_SIZE 11

#pragma pack(push, 1)

typedef struct
{
    SMBiosHeader header; // 0x00
    uint8_t description; // 0x04
    uint8_t device_type; // 0x05
    uint32_t address; // 0x06
    uint8_t address_type; // 0x0A
} SMBIOS_Struct_ManagementDeviceRaw;

#pragma pack(pop)

_Static_assert(sizeof(SMBIOS_Struct_ManagementDeviceRaw) == SMBIOS_3_10_MANAGEMENT_DEVICE_RAW_SIZE, "Invalid SMBIOS Type 34 size");


typedef struct
{
    const char* description;
    int32_t device_type;
} ManagementDeviceInfoDefault;


typedef struct
{
    int64_t address;
    int32_t address_type;
} ManagementDeviceInfoDetailed;


typedef struct
{
    int32_t handle;
} ManagementDeviceInfoFull;


typedef struct
{
    ManagementDeviceInfoDefault basic;

    int has_detailed_info;
    ManagementDeviceInfoDetailed detailed;

    int has_full_info;
    ManagementDeviceInfoFull full;

} ManagementDeviceInfo;

#endif
