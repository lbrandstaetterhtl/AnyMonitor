#ifndef TYPE_22_BATTERY_STRUCT_H
#define TYPE_22_BATTERY_STRUCT_H

#include "../smbios.h"
#include <stdint.h>
#include <stddef.h>

#define SMBIOS_3_10_BATTERY_RAW_SIZE 26

#pragma pack(push, 1)

typedef struct
{
    SMBiosHeader header; // 0x00
    uint8_t location; // 0x04
    uint8_t manufacturer; // 0x05
    uint8_t manufacture_date; // 0x06
    uint8_t serial_number; // 0x07
    uint8_t device_name; // 0x08
    uint8_t device_chemistry; // 0x09
    uint16_t design_capacity_raw; // 0x0A
    uint16_t design_voltage_mv; // 0x0C
    uint8_t sbds_version_number; // 0x0E
    uint8_t maximum_error_percent; // 0x0F
    uint16_t sbds_serial_number_raw; // 0x10
    uint16_t sbds_manufacture_date_raw; // 0x12
    uint8_t sbds_device_chemistry; // 0x14
    uint8_t design_capacity_multiplier; // 0x15
    uint32_t oem_specific; // 0x16
} SMBIOS_Struct_BatteryRaw;

#pragma pack(pop)

_Static_assert(sizeof(SMBIOS_Struct_BatteryRaw) == SMBIOS_3_10_BATTERY_RAW_SIZE, "Invalid SMBIOS Type 22 size");


typedef struct
{
    const char* location;
    const char* manufacturer;
    const char* device_name;
    int32_t device_chemistry;
    int32_t design_voltage_mv;
    int64_t design_capacity_mwh;
} BatteryInfoDefault;


typedef struct
{
    const char* manufacture_date;
    const char* serial_number;
    const char* sbds_version_number;
    int32_t maximum_error_percent;
    const char* sbds_device_chemistry;
} BatteryInfoDetailed;


typedef struct
{
    int32_t handle;
    int32_t sbds_serial_number_raw;
    int32_t sbds_manufacture_date_raw;
    int32_t design_capacity_multiplier;
    int64_t oem_specific;
} BatteryInfoFull;


typedef struct
{
    BatteryInfoDefault basic;

    int has_detailed_info;
    BatteryInfoDetailed detailed;

    int has_full_info;
    BatteryInfoFull full;

} BatteryInfo;

#endif
