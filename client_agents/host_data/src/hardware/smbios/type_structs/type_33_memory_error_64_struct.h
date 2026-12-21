#ifndef TYPE_33_MEMORY_ERROR_64_STRUCT_H
#define TYPE_33_MEMORY_ERROR_64_STRUCT_H

#include "../smbios.h"
#include <stdint.h>
#include <stddef.h>

#define SMBIOS_3_10_MEMORY_ERROR_64_RAW_SIZE 31

#pragma pack(push, 1)

typedef struct
{
    SMBiosHeader header; // 0x00
    uint8_t error_type; // 0x04
    uint8_t error_granularity; // 0x05
    uint8_t error_operation; // 0x06
    uint32_t vendor_syndrome; // 0x07
    uint64_t memory_array_error_address_bytes; // 0x0B
    uint64_t device_error_address_bytes; // 0x13
    uint32_t error_resolution_bytes; // 0x1B
} SMBIOS_Struct_MemoryError64Raw;

#pragma pack(pop)

_Static_assert(sizeof(SMBIOS_Struct_MemoryError64Raw) == SMBIOS_3_10_MEMORY_ERROR_64_RAW_SIZE, "Invalid SMBIOS Type 33 size");


typedef struct
{
    int32_t error_type;
    int32_t error_granularity;
    int32_t error_operation;
} MemoryError64InfoDefault;


typedef struct
{
    int64_t memory_array_error_address_bytes;
    int64_t device_error_address_bytes;
    int64_t error_resolution_bytes;
} MemoryError64InfoDetailed;


typedef struct
{
    int32_t handle;
    int64_t vendor_syndrome;
} MemoryError64InfoFull;


typedef struct
{
    MemoryError64InfoDefault basic;

    int has_detailed_info;
    MemoryError64InfoDetailed detailed;

    int has_full_info;
    MemoryError64InfoFull full;

} MemoryError64Info;

#endif
