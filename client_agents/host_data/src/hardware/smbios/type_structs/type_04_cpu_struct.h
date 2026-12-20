#ifndef TYPE_04_CPU_STRUCT_H
#define TYPE_04_CPU_STRUCT_H

#include "../smbios.h"
#include <stdint.h>
#include <stddef.h>

#define SMBIOS_3_10_CPU_RAW_SIZE 51

#pragma pack(push, 1)

typedef struct
{
    SMBiosHeader header; // 0x00
    uint8_t socket_designation; // 0x04
    uint8_t processor_type; // 0x05
    uint8_t processor_family; // 0x06
    uint8_t manufacturer; // 0x07
    uint8_t processor_id[8]; // 0x08
    uint8_t processor_version; // 0x10
    uint8_t voltage; // 0x11
    uint16_t external_clock; // 0x12
    uint16_t max_speed; // 0x14
    uint16_t current_speed; // 0x16
    uint8_t status; // 0x18
    uint8_t processor_upgrade; // 0x19
    uint16_t l1_cache_handle; // 0x1A
    uint16_t l2_cache_handle; // 0x1C
    uint16_t l3_cache_handle; // 0x1E
    uint8_t serial_number; // 0x20
    uint8_t asset_tag; // 0x21
    uint8_t part_number; // 0x22
    uint8_t core_count; // 0x23
    uint8_t core_enabled; // 0x24
    uint8_t thread_count; // 0x25
    uint16_t processor_characteristics; // 0x26
    uint16_t processor_family_2; // 0x28
    uint16_t core_count_2; // 0x2A
    uint16_t core_enabled_2; // 0x2C
    uint16_t thread_count_2; // 0x2E
    uint16_t thread_enabled; // 0x30
    uint8_t socket_type; // 0x32
} SMBIOS_Struct_ProcessorRaw;

#pragma pack(pop)

_Static_assert(sizeof(SMBIOS_Struct_ProcessorRaw) == SMBIOS_3_10_CPU_RAW_SIZE, "Invalid SMBIOS Type 4 size");


typedef struct
{
    int8_t installed_state;
    const char* manufacturer;
    const char* processor_version;
    const char* socket_designation;
    int32_t core_count;
    int32_t thread_count;
    int32_t max_speed_mhz;
    int32_t current_speed_mhz;
} CPUInfoDefault;


typedef struct
{
    int32_t core_enabled;
    int32_t thread_enabled;
    int32_t external_clock_mhz;
    int32_t voltage_mv;
    const char* serial_number;
    const char* asset_tag;
    const char* part_number;
    const char* socket_type;
    int32_t processor_type;
    int32_t processor_family;
    int32_t cpu_status;
} CPUInfoDetailed;


typedef struct
{
    int32_t handle;
    char processor_id[17];
    int32_t voltage_raw;
    int32_t status_raw;
    int32_t processor_upgrade;
    int32_t l1_cache_handle;
    int32_t l2_cache_handle;
    int32_t l3_cache_handle;
    int32_t processor_characteristics;
} CPUInfoFull;


typedef struct
{
    CPUInfoDefault basic;

    int has_detailed_info;
    CPUInfoDetailed detailed;

    int has_full_info;
    CPUInfoFull full;

} CPUInfo;

#endif
