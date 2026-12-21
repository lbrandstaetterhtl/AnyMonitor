#ifndef TYPE_06_MEMORY_MODULE_STRUCT_H
#define TYPE_06_MEMORY_MODULE_STRUCT_H

#include "../smbios.h"
#include <stdint.h>
#include <stddef.h>

#define SMBIOS_3_10_MEMORY_MODULE_RAW_SIZE 12

#pragma pack(push, 1)

typedef struct
{
    SMBiosHeader header; // 0x00
    uint8_t socket_designation; // 0x04
    uint8_t bank_connections_raw; // 0x05
    uint8_t current_speed_ns; // 0x06
    uint16_t current_memory_type; // 0x07
    uint8_t installed_size_raw; // 0x09
    uint8_t enabled_size_raw; // 0x0A
    uint8_t error_status; // 0x0B
} SMBIOS_Struct_MemoryModuleRaw;

#pragma pack(pop)

_Static_assert(sizeof(SMBIOS_Struct_MemoryModuleRaw) == SMBIOS_3_10_MEMORY_MODULE_RAW_SIZE, "Invalid SMBIOS Type 6 size");


typedef struct
{
    const char* socket_designation;
    int32_t current_speed_ns;
    int32_t installed_size_raw;
    int64_t installed_size_bytes;
} MemoryModuleInfoDefault;


typedef struct
{
    int32_t bank_connections_raw;
    int32_t enabled_size_raw;
    int64_t enabled_size_bytes;
} MemoryModuleInfoDetailed;


typedef struct
{
    int32_t handle;
    int32_t current_memory_type;
    int32_t error_status;
} MemoryModuleInfoFull;


typedef struct
{
    MemoryModuleInfoDefault basic;

    int has_detailed_info;
    MemoryModuleInfoDetailed detailed;

    int has_full_info;
    MemoryModuleInfoFull full;

} MemoryModuleInfo;

#endif
