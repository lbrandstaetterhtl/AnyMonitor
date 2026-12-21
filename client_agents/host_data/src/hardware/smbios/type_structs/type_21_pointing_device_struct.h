#ifndef TYPE_21_POINTING_DEVICE_STRUCT_H
#define TYPE_21_POINTING_DEVICE_STRUCT_H

#include "../smbios.h"
#include <stdint.h>
#include <stddef.h>

#define SMBIOS_3_10_POINTING_DEVICE_RAW_SIZE 7

#pragma pack(push, 1)

typedef struct
{
    SMBiosHeader header; // 0x00
    uint8_t device_type; // 0x04
    uint8_t interface_type; // 0x05
    uint8_t number_of_buttons; // 0x06
} SMBIOS_Struct_PointingDeviceRaw;

#pragma pack(pop)

_Static_assert(sizeof(SMBIOS_Struct_PointingDeviceRaw) == SMBIOS_3_10_POINTING_DEVICE_RAW_SIZE, "Invalid SMBIOS Type 21 size");


typedef struct
{
    int32_t device_type;
    int32_t number_of_buttons;
} PointingDeviceInfoDefault;


typedef struct
{
    int32_t interface_type;
} PointingDeviceInfoDetailed;


typedef struct
{
    int32_t handle;
} PointingDeviceInfoFull;


typedef struct
{
    PointingDeviceInfoDefault basic;

    int has_detailed_info;
    PointingDeviceInfoDetailed detailed;

    int has_full_info;
    PointingDeviceInfoFull full;

} PointingDeviceInfo;

#endif
