#ifndef TYPE_17_RAM_STRUCT_H
#define TYPE_17_RAM_STRUCT_H

#include "../smbios.h"


#include <stdint.h>
#include <stddef.h>


#define SMBIOS_3_10_MEMORY_DEVICE_RAW_SIZE 100

#pragma pack(push, 1)


//Raw mapped SMBIOS RAM informations
typedef struct
{
    SMBiosHeader header;                               // 0x00

    // SMBIOS 2.1
    uint16_t physical_memory_array_handle;             // 0x04
    uint16_t memory_error_information_handle;          // 0x06
    uint16_t total_width;                              // 0x08
    uint16_t data_width;                               // 0x0A
    uint16_t size;                                     // 0x0C
    uint8_t form_factor;                               // 0x0E
    uint8_t device_set;                                // 0x0F
    uint8_t device_locator;                            // 0x10
    uint8_t bank_locator;                              // 0x11
    uint8_t memory_type;                               // 0x12
    uint16_t type_detail;                              // 0x13

    // SMBIOS 2.3
    uint16_t speed;                                    // 0x15
    uint8_t manufacturer;                              // 0x17
    uint8_t serial_number;                             // 0x18
    uint8_t asset_tag;                                 // 0x19
    uint8_t part_number;                               // 0x1A

    // SMBIOS 2.6
    uint8_t attributes;                                // 0x1B

    // SMBIOS 2.7
    uint32_t extended_size;                            // 0x1C
    uint16_t configured_memory_speed;                  // 0x20

    // SMBIOS 2.8
    uint16_t minimum_voltage;                          // 0x22
    uint16_t maximum_voltage;                          // 0x24
    uint16_t configured_voltage;                       // 0x26

    // SMBIOS 3.2
    uint8_t memory_technology;                         // 0x28
    uint16_t memory_operating_mode_capability;          // 0x29
    uint8_t firmware_version;                          // 0x2B
    uint16_t module_manufacturer_id;                   // 0x2C
    uint16_t module_product_id;                        // 0x2E
    uint16_t memory_subsystem_controller_manufacturer_id; // 0x30
    uint16_t memory_subsystem_controller_product_id;   // 0x32
    uint64_t non_volatile_size;                        // 0x34
    uint64_t volatile_size;                            // 0x3C
    uint64_t cache_size;                               // 0x44
    uint64_t logical_size;                             // 0x4C

    // SMBIOS 3.3
    uint32_t extended_speed;                           // 0x54
    uint32_t extended_configured_memory_speed;         // 0x58

    // SMBIOS 3.7
    uint16_t pmic0_manufacturer_id;                     // 0x5C
    uint16_t pmic0_revision_number;                     // 0x5E
    uint16_t rcd_manufacturer_id;                       // 0x60
    uint16_t rcd_revision_number;                       // 0x62

} SMBIOS_Struct_MemoryDeviceRaw;

#pragma pack(pop)


//
typedef struct
{
    int8_t installed_state;

    int64_t capacity_bytes;

    int64_t speed_mt;
    int64_t configured_speed_mt;

    const char* memory_type;

    const char* device_locator;

} RAMInfoDefault;


typedef struct
{
    const char* manufacturer;
    const char* serial_number;
    const char* asset_tag;
    const char* part_number;
    const char* bank_locator;
    const char* firmware_version;

    const char* form_factor;
    int16_t ranks;

    int32_t total_width_bits;
    int32_t data_width_bits;

    int32_t minimum_voltage_mv;
    int32_t maximum_voltage_mv;
    int32_t configured_voltage_mv;

} RAMInfoDetailed;

typedef struct
{
    int32_t handle;
    int32_t physical_memory_array_handle;
    int32_t memory_error_information_handle;

    int16_t device_set;

    int32_t type_detail;

    const char* memory_technology;
    int32_t memory_operating_mode_capability;

    int64_t non_volatile_size_bytes;
    int64_t volatile_size_bytes;
    int64_t cache_size_bytes;
    int64_t logical_size_bytes;

    int32_t module_manufacturer_id;
    int32_t module_product_id;

    int32_t memory_subsystem_controller_manufacturer_id;
    int32_t memory_subsystem_controller_product_id;

    int32_t pmic0_manufacturer_id;
    int32_t pmic0_revision_number;

    int32_t rcd_manufacturer_id;
    int32_t rcd_revision_number;

} RAMInfoFull;


typedef struct
{

    RAMInfoDefault basic;

    int has_detailed_info;
    RAMInfoDetailed detailed;

    int has_full_info;
    RAMInfoFull full;

} RAMInfo;




_Static_assert(
    sizeof(SMBIOS_Struct_MemoryDeviceRaw) == SMBIOS_3_10_MEMORY_DEVICE_RAW_SIZE,
    "Invalid SMBIOS Type 17 size"
);

#endif