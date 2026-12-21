#ifndef TYPE_16_MEMORY_ARRAY_STRUCT_H
#define TYPE_16_MEMORY_ARRAY_STRUCT_H

#include "../smbios.h"
#include <stdint.h>
#include <stddef.h>

#define SMBIOS_3_10_MEMORY_ARRAY_RAW_SIZE 23

#pragma pack(push, 1)

typedef struct
{
    SMBiosHeader header; // 0x00
    uint8_t location; // 0x04
    uint8_t use; // 0x05
    uint8_t memory_error_correction; // 0x06
    uint32_t maximum_capacity_kib; // 0x07
    uint16_t memory_error_information_handle; // 0x0B
    uint16_t number_of_memory_devices; // 0x0D
    uint64_t extended_maximum_capacity_bytes; // 0x0F
} SMBIOS_Struct_MemoryArrayRaw;

#pragma pack(pop)

_Static_assert(sizeof(SMBIOS_Struct_MemoryArrayRaw) == SMBIOS_3_10_MEMORY_ARRAY_RAW_SIZE, "Invalid SMBIOS Type 16 size");


typedef struct
{
    int32_t location;
    int32_t use;
    int32_t memory_error_correction;
    int32_t number_of_memory_devices;
    int64_t maximum_capacity_bytes;
} MemoryArrayInfoDefault;


typedef struct
{
    int32_t formatted_length;
} MemoryArrayInfoDetailed;


typedef struct
{
    int32_t handle;
    int32_t memory_error_information_handle;
} MemoryArrayInfoFull;


typedef struct
{
    MemoryArrayInfoDefault basic;

    int has_detailed_info;
    MemoryArrayInfoDetailed detailed;

    int has_full_info;
    MemoryArrayInfoFull full;

} MemoryArrayInfo;

#endif
