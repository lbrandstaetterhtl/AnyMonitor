#ifndef TYPE_07_CACHE_STRUCT_H
#define TYPE_07_CACHE_STRUCT_H

#include "../smbios.h"
#include <stdint.h>
#include <stddef.h>

#define SMBIOS_3_10_CACHE_RAW_SIZE 27

#pragma pack(push, 1)

typedef struct
{
    SMBiosHeader header; // 0x00
    uint8_t socket_designation; // 0x04
    uint16_t cache_configuration; // 0x05
    uint16_t maximum_cache_size; // 0x07
    uint16_t installed_size; // 0x09
    uint16_t supported_sram_type; // 0x0B
    uint16_t current_sram_type; // 0x0D
    uint8_t cache_speed; // 0x0F
    uint8_t error_correction_type; // 0x10
    uint8_t system_cache_type; // 0x11
    uint8_t associativity; // 0x12
    uint32_t maximum_cache_size_2; // 0x13
    uint32_t installed_size_2; // 0x17
} SMBIOS_Struct_CacheRaw;

#pragma pack(pop)

_Static_assert(sizeof(SMBIOS_Struct_CacheRaw) == SMBIOS_3_10_CACHE_RAW_SIZE, "Invalid SMBIOS Type 7 size");


typedef struct
{
    const char* socket_designation;
    int32_t level;
    int64_t installed_size_bytes;
    int32_t system_cache_type;
} CacheInfoDefault;


typedef struct
{
    int64_t maximum_size_bytes;
    int32_t cache_speed_ns;
    int32_t error_correction_type;
    int32_t associativity;
} CacheInfoDetailed;


typedef struct
{
    int32_t handle;
    int32_t cache_configuration;
    int32_t supported_sram_type;
    int32_t current_sram_type;
} CacheInfoFull;


typedef struct
{
    CacheInfoDefault basic;

    int has_detailed_info;
    CacheInfoDetailed detailed;

    int has_full_info;
    CacheInfoFull full;

} CacheInfo;

#endif
