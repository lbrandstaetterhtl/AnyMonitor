#ifndef TYPE_18_MEMORY_ERROR_32_STRUCT_H
#define TYPE_18_MEMORY_ERROR_32_STRUCT_H

#include "../smbios.h"
#include <stdint.h>
#include <stddef.h>

#define SMBIOS_3_10_MEMORY_ERROR_32_RAW_SIZE 23

#pragma pack(push, 1)

typedef struct
{
    SMBiosHeader header; // 0x00
    uint8_t error_type; // 0x04
    uint8_t error_granularity; // 0x05
    uint8_t error_operation; // 0x06
    uint32_t vendor_syndrome; // 0x07
    uint32_t memory_array_error_address_bytes; // 0x0B
    uint32_t device_error_address_bytes; // 0x0F
    uint32_t error_resolution_bytes; // 0x13
} SMBIOS_Struct_MemoryError32Raw;

#pragma pack(pop)

_Static_assert(sizeof(SMBIOS_Struct_MemoryError32Raw) == SMBIOS_3_10_MEMORY_ERROR_32_RAW_SIZE, "Invalid SMBIOS Type 18 size");


typedef struct
{
    int32_t error_type;
    int32_t error_granularity;
    int32_t error_operation;
} MemoryError32InfoDefault;


typedef struct
{
    int64_t memory_array_error_address_bytes;
    int64_t device_error_address_bytes;
    int64_t error_resolution_bytes;
} MemoryError32InfoDetailed;


typedef struct
{
    int32_t handle;
    int64_t vendor_syndrome;
} MemoryError32InfoFull;


typedef struct
{
    MemoryError32InfoDefault basic;

    int has_detailed_info;
    MemoryError32InfoDetailed detailed;

    int has_full_info;
    MemoryError32InfoFull full;

} MemoryError32Info;

#endif
