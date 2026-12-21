#ifndef TYPE_05_MEMORY_CONTROLLER_STRUCT_H
#define TYPE_05_MEMORY_CONTROLLER_STRUCT_H

#include "../smbios.h"
#include <stdint.h>
#include <stddef.h>

#define SMBIOS_3_10_MEMORY_CONTROLLER_RAW_SIZE 15

#pragma pack(push, 1)

typedef struct
{
    SMBiosHeader header; // 0x00
    uint8_t error_detecting_method; // 0x04
    uint8_t error_correcting_capability; // 0x05
    uint8_t supported_interleave; // 0x06
    uint8_t current_interleave; // 0x07
    uint8_t maximum_memory_module_size_exponent; // 0x08
    uint16_t supported_speeds; // 0x09
    uint16_t supported_memory_types; // 0x0B
    uint8_t memory_module_voltage; // 0x0D
    uint8_t memory_slot_count; // 0x0E
} SMBIOS_Struct_MemoryControllerRaw;

#pragma pack(pop)

_Static_assert(sizeof(SMBIOS_Struct_MemoryControllerRaw) == SMBIOS_3_10_MEMORY_CONTROLLER_RAW_SIZE, "Invalid SMBIOS Type 5 size");


typedef struct
{
    int32_t error_detecting_method;
    int32_t memory_slot_count;
    int64_t maximum_module_size_bytes;
} MemoryControllerInfoDefault;


typedef struct
{
    int32_t error_correcting_capability;
    int32_t supported_interleave;
    int32_t current_interleave;
    int32_t memory_module_voltage;
} MemoryControllerInfoDetailed;


typedef struct
{
    int32_t handle;
    int32_t maximum_memory_module_size_exponent;
    int32_t supported_speeds;
    int32_t supported_memory_types;
    int32_t memory_slot_count;
    const uint8_t* memory_module_handles;
    int32_t enabled_error_correcting_capability;
} MemoryControllerInfoFull;


typedef struct
{
    MemoryControllerInfoDefault basic;

    int has_detailed_info;
    MemoryControllerInfoDetailed detailed;

    int has_full_info;
    MemoryControllerInfoFull full;

} MemoryControllerInfo;

#endif
