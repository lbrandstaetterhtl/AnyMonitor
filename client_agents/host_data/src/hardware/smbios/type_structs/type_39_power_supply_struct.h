#ifndef TYPE_39_POWER_SUPPLY_STRUCT_H
#define TYPE_39_POWER_SUPPLY_STRUCT_H

#include "../smbios.h"
#include <stdint.h>
#include <stddef.h>

#define SMBIOS_3_10_POWER_SUPPLY_RAW_SIZE 22

#pragma pack(push, 1)

typedef struct
{
    SMBiosHeader header; // 0x00
    uint8_t power_unit_group; // 0x04
    uint8_t location; // 0x05
    uint8_t device_name; // 0x06
    uint8_t manufacturer; // 0x07
    uint8_t serial_number; // 0x08
    uint8_t asset_tag; // 0x09
    uint8_t model_part_number; // 0x0A
    uint8_t revision_level; // 0x0B
    uint16_t max_power_capacity_w; // 0x0C
    uint16_t power_supply_characteristics; // 0x0E
    uint16_t input_voltage_probe_handle; // 0x10
    uint16_t cooling_device_handle; // 0x12
    uint16_t input_current_probe_handle; // 0x14
} SMBIOS_Struct_PowerSupplyRaw;

#pragma pack(pop)

_Static_assert(sizeof(SMBIOS_Struct_PowerSupplyRaw) == SMBIOS_3_10_POWER_SUPPLY_RAW_SIZE, "Invalid SMBIOS Type 39 size");


typedef struct
{
    const char* location;
    const char* device_name;
    const char* manufacturer;
    const char* model_part_number;
    int32_t max_power_capacity_w;
    int32_t present;
    int32_t status;
} PowerSupplyInfoDefault;


typedef struct
{
    int32_t power_unit_group;
    const char* serial_number;
    const char* asset_tag;
    const char* revision_level;
    int32_t hot_replaceable;
    int32_t unplugged;
    int32_t input_voltage_range_switch;
    int32_t power_supply_type;
} PowerSupplyInfoDetailed;


typedef struct
{
    int32_t handle;
    int32_t power_supply_characteristics;
    int32_t input_voltage_probe_handle;
    int32_t cooling_device_handle;
    int32_t input_current_probe_handle;
} PowerSupplyInfoFull;


typedef struct
{
    PowerSupplyInfoDefault basic;

    int has_detailed_info;
    PowerSupplyInfoDetailed detailed;

    int has_full_info;
    PowerSupplyInfoFull full;

} PowerSupplyInfo;

#endif
