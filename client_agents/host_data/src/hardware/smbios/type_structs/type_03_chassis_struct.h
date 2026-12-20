#ifndef TYPE_03_CHASSIS_STRUCT_H
#define TYPE_03_CHASSIS_STRUCT_H

#include "../smbios.h"
#include <stdint.h>
#include <stddef.h>

#define SMBIOS_3_10_CHASSIS_RAW_SIZE 21

#pragma pack(push, 1)

typedef struct
{
    SMBiosHeader header; // 0x00
    uint8_t manufacturer; // 0x04
    uint8_t type; // 0x05
    uint8_t version; // 0x06
    uint8_t serial_number; // 0x07
    uint8_t asset_tag; // 0x08
    uint8_t boot_up_state; // 0x09
    uint8_t power_supply_state; // 0x0A
    uint8_t thermal_state; // 0x0B
    uint8_t security_status; // 0x0C
    uint32_t oem_defined; // 0x0D
    uint8_t height; // 0x11
    uint8_t power_cords; // 0x12
    uint8_t contained_element_count; // 0x13
    uint8_t contained_element_record_length; // 0x14
    // Variable records, SKU index, rack type and rack height follow.
} SMBIOS_Struct_ChassisRaw;

#pragma pack(pop)

// The size assertion covers the fixed prefix only; the remaining fields use n*m offsets.
_Static_assert(sizeof(SMBIOS_Struct_ChassisRaw) == SMBIOS_3_10_CHASSIS_RAW_SIZE, "Invalid SMBIOS Type 3 size");


typedef struct
{
    const char* manufacturer;
    const char* chassis_type;
    const char* serial_number;
    const char* asset_tag;
} ChassisInfoDefault;


typedef struct
{
    const char* version;
    int32_t lock_present;
    int32_t boot_up_state;
    int32_t power_supply_state;
    int32_t thermal_state;
    int32_t security_status;
    int32_t height_u;
    int32_t power_cords;
    const char* sku_number;
} ChassisInfoDetailed;


typedef struct
{
    int32_t handle;
    int32_t chassis_type_id;
    int64_t oem_defined;
    int32_t contained_element_count;
    int32_t contained_element_record_length;
    const uint8_t* contained_elements; // Borrowed from raw_data
    int32_t rack_type;
    int32_t rack_height;
} ChassisInfoFull;


typedef struct
{
    ChassisInfoDefault basic;

    int has_detailed_info;
    ChassisInfoDetailed detailed;

    int has_full_info;
    ChassisInfoFull full;

} ChassisInfo;

#endif
