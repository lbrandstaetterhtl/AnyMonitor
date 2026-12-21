#ifndef TYPE_27_COOLING_DEVICE_STRUCT_H
#define TYPE_27_COOLING_DEVICE_STRUCT_H

#include "../smbios.h"
#include <stdint.h>
#include <stddef.h>

#define SMBIOS_3_10_COOLING_DEVICE_RAW_SIZE 15

#pragma pack(push, 1)

typedef struct
{
    SMBiosHeader header; // 0x00
    uint16_t temperature_probe_handle; // 0x04
    uint8_t device_type_and_status; // 0x06
    uint8_t cooling_unit_group; // 0x07
    uint32_t oem_defined; // 0x08
    uint16_t nominal_speed_rpm; // 0x0C
    uint8_t description; // 0x0E
} SMBIOS_Struct_CoolingDeviceRaw;

#pragma pack(pop)

_Static_assert(sizeof(SMBIOS_Struct_CoolingDeviceRaw) == SMBIOS_3_10_COOLING_DEVICE_RAW_SIZE, "Invalid SMBIOS Type 27 size");


typedef struct
{
    int32_t nominal_speed_rpm;
    const char* description;
    int32_t device_type;
    int32_t status;
} CoolingDeviceInfoDefault;


typedef struct
{
    int32_t temperature_probe_handle;
    int32_t cooling_unit_group;
} CoolingDeviceInfoDetailed;


typedef struct
{
    int32_t handle;
    int32_t device_type_and_status;
    int64_t oem_defined;
} CoolingDeviceInfoFull;


typedef struct
{
    CoolingDeviceInfoDefault basic;

    int has_detailed_info;
    CoolingDeviceInfoDetailed detailed;

    int has_full_info;
    CoolingDeviceInfoFull full;

} CoolingDeviceInfo;

#endif
