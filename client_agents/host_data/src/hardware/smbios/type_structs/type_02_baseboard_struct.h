#ifndef TYPE_02_BASEBOARD_STRUCT_H
#define TYPE_02_BASEBOARD_STRUCT_H

#include "../smbios.h"
#include <stdint.h>
#include <stddef.h>

#define SMBIOS_3_10_BASEBOARD_RAW_SIZE 15

#pragma pack(push, 1)

typedef struct
{
    SMBiosHeader header; // 0x00
    uint8_t manufacturer; // 0x04
    uint8_t product; // 0x05
    uint8_t version; // 0x06
    uint8_t serial_number; // 0x07
    uint8_t asset_tag; // 0x08
    uint8_t feature_flags; // 0x09
    uint8_t location_in_chassis; // 0x0A
    uint16_t chassis_handle; // 0x0B
    uint8_t board_type; // 0x0D
    uint8_t contained_object_count; // 0x0E
    // Variable array of WORD handles follows at offset 0x0F.
} SMBIOS_Struct_BaseboardRaw;

#pragma pack(pop)

// The size assertion covers the fixed prefix only; the handle list is variable.
_Static_assert(sizeof(SMBIOS_Struct_BaseboardRaw) == SMBIOS_3_10_BASEBOARD_RAW_SIZE, "Invalid SMBIOS Type 2 size");


typedef struct
{
    const char* manufacturer;
    const char* product;
    const char* serial_number;
    int32_t board_type;
} BaseboardInfoDefault;


typedef struct
{
    const char* version;
    const char* asset_tag;
    const char* location_in_chassis;
    int32_t feature_flags;
    int32_t chassis_handle;
} BaseboardInfoDetailed;


typedef struct
{
    int32_t handle;
    int32_t contained_object_count;
    const uint8_t* contained_object_handles; // Borrowed from raw_data, little-endian WORDs
} BaseboardInfoFull;


typedef struct
{
    BaseboardInfoDefault basic;

    int has_detailed_info;
    BaseboardInfoDetailed detailed;

    int has_full_info;
    BaseboardInfoFull full;

} BaseboardInfo;

#endif
