#ifndef TYPE_19_MEMORY_ARRAY_MAPPED_ADDRESS_STRUCT_H
#define TYPE_19_MEMORY_ARRAY_MAPPED_ADDRESS_STRUCT_H

#include "../smbios.h"
#include <stdint.h>
#include <stddef.h>

#define SMBIOS_3_10_MEMORY_ARRAY_MAPPED_ADDRESS_RAW_SIZE 31

#pragma pack(push, 1)

typedef struct
{
    SMBiosHeader header; // 0x00
    uint32_t starting_address_kib; // 0x04
    uint32_t ending_address_kib; // 0x08
    uint16_t memory_array_handle; // 0x0C
    uint8_t partition_width; // 0x0E
    uint64_t extended_starting_address; // 0x0F
    uint64_t extended_ending_address; // 0x17
} SMBIOS_Struct_MemoryArrayMappedAddressRaw;

#pragma pack(pop)

_Static_assert(sizeof(SMBIOS_Struct_MemoryArrayMappedAddressRaw) == SMBIOS_3_10_MEMORY_ARRAY_MAPPED_ADDRESS_RAW_SIZE, "Invalid SMBIOS Type 19 size");


typedef struct
{
    int32_t memory_array_handle;
    int64_t starting_address_bytes;
    int64_t ending_address_bytes;
} MemoryArrayMappedAddressInfoDefault;


typedef struct
{
    int32_t partition_width;
} MemoryArrayMappedAddressInfoDetailed;


typedef struct
{
    int32_t handle;
} MemoryArrayMappedAddressInfoFull;


typedef struct
{
    MemoryArrayMappedAddressInfoDefault basic;

    int has_detailed_info;
    MemoryArrayMappedAddressInfoDetailed detailed;

    int has_full_info;
    MemoryArrayMappedAddressInfoFull full;

} MemoryArrayMappedAddressInfo;

#endif
