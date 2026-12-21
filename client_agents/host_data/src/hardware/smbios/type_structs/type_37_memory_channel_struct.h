#ifndef TYPE_37_MEMORY_CHANNEL_STRUCT_H
#define TYPE_37_MEMORY_CHANNEL_STRUCT_H

#include "../smbios.h"
#include <stdint.h>
#include <stddef.h>

#define SMBIOS_3_10_MEMORY_CHANNEL_RAW_SIZE 7

#pragma pack(push, 1)

typedef struct
{
    SMBiosHeader header; // 0x00
    uint8_t channel_type; // 0x04
    uint8_t maximum_channel_load; // 0x05
    uint8_t memory_device_count; // 0x06
} SMBIOS_Struct_MemoryChannelRaw;

#pragma pack(pop)

_Static_assert(sizeof(SMBIOS_Struct_MemoryChannelRaw) == SMBIOS_3_10_MEMORY_CHANNEL_RAW_SIZE, "Invalid SMBIOS Type 37 size");


typedef struct
{
    int32_t channel_type;
    int32_t maximum_channel_load;
} MemoryChannelInfoDefault;


typedef struct
{
    int32_t memory_device_count;
} MemoryChannelInfoDetailed;


typedef struct
{
    int32_t handle;
    int32_t memory_device_count;
    const uint8_t* devices;
} MemoryChannelInfoFull;


typedef struct
{
    MemoryChannelInfoDefault basic;

    int has_detailed_info;
    MemoryChannelInfoDetailed detailed;

    int has_full_info;
    MemoryChannelInfoFull full;

} MemoryChannelInfo;

#endif
