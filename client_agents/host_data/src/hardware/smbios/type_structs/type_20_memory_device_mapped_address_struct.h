#ifndef TYPE_20_MEMORY_DEVICE_MAPPED_ADDRESS_STRUCT_H
#define TYPE_20_MEMORY_DEVICE_MAPPED_ADDRESS_STRUCT_H

#include "../smbios.h"
#include <stdint.h>
#include <stddef.h>

#define SMBIOS_3_10_MEMORY_DEVICE_MAPPED_ADDRESS_RAW_SIZE 35

#pragma pack(push, 1)

typedef struct
{
    SMBiosHeader header; // 0x00
    uint32_t starting_address_kib; // 0x04
    uint32_t ending_address_kib; // 0x08
    uint16_t memory_device_handle; // 0x0C
    uint16_t memory_array_mapped_address_handle; // 0x0E
    uint8_t partition_row_position; // 0x10
    uint8_t interleave_position; // 0x11
    uint8_t interleaved_data_depth; // 0x12
    uint64_t extended_starting_address; // 0x13
    uint64_t extended_ending_address; // 0x1B
} SMBIOS_Struct_MemoryDeviceMappedAddressRaw;

#pragma pack(pop)

_Static_assert(sizeof(SMBIOS_Struct_MemoryDeviceMappedAddressRaw) == SMBIOS_3_10_MEMORY_DEVICE_MAPPED_ADDRESS_RAW_SIZE, "Invalid SMBIOS Type 20 size");


typedef struct
{
    int32_t memory_device_handle;
    int64_t starting_address_bytes;
    int64_t ending_address_bytes;
} MemoryDeviceMappedAddressInfoDefault;


typedef struct
{
    int32_t memory_array_mapped_address_handle;
    int32_t partition_row_position;
    int32_t interleave_position;
    int32_t interleaved_data_depth;
} MemoryDeviceMappedAddressInfoDetailed;


typedef struct
{
    int32_t handle;
} MemoryDeviceMappedAddressInfoFull;


typedef struct
{
    MemoryDeviceMappedAddressInfoDefault basic;

    int has_detailed_info;
    MemoryDeviceMappedAddressInfoDetailed detailed;

    int has_full_info;
    MemoryDeviceMappedAddressInfoFull full;

} MemoryDeviceMappedAddressInfo;

#endif
