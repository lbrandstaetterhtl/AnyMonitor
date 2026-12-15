#ifndef TYPE_17_RAM_STRUCT_H
#define TYPE_17_RAM_STRUCT_H

#include "../smbios.h"

#include <stdint.h>
#include <stddef.h>


#define SMBIOS_3_10_MEMORY_DEVICE_RAW_SIZE 100

#pragma pack(push, 1)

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


// Mapping for memory_type
typedef enum
{
    SMBIOS_MEMORY_OTHER   = 0x01,
    SMBIOS_MEMORY_UNKNOWN = 0x02,

    SMBIOS_MEMORY_DDR     = 0x12,
    SMBIOS_MEMORY_DDR2    = 0x13,
    SMBIOS_MEMORY_DDR3    = 0x18,
    SMBIOS_MEMORY_DDR4    = 0x1A,

    SMBIOS_MEMORY_LPDDR   = 0x1B,
    SMBIOS_MEMORY_LPDDR2  = 0x1C,
    SMBIOS_MEMORY_LPDDR3  = 0x1D,
    SMBIOS_MEMORY_LPDDR4  = 0x1E,

    SMBIOS_MEMORY_HBM     = 0x20,
    SMBIOS_MEMORY_HBM2    = 0x21,

    SMBIOS_MEMORY_DDR5    = 0x22,
    SMBIOS_MEMORY_LPDDR5  = 0x23,
    SMBIOS_MEMORY_HBM3    = 0x24,
    SMBIOS_MEMORY_MRDIMM  = 0x25,
    SMBIOS_MEMORY_LPDDR6  = 0x26

} SMBIOSMemoryType;


_Static_assert(
    sizeof(SMBIOS_Struct_MemoryDeviceRaw) == SMBIOS_3_10_MEMORY_DEVICE_RAW_SIZE,
    "Invalid SMBIOS Type 17 size"
);

#endif