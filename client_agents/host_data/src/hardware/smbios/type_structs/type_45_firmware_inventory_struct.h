#ifndef TYPE_45_FIRMWARE_INVENTORY_STRUCT_H
#define TYPE_45_FIRMWARE_INVENTORY_STRUCT_H

#include "../smbios.h"
#include <stdint.h>
#include <stddef.h>

#define SMBIOS_3_10_FIRMWARE_INVENTORY_RAW_SIZE 24

#pragma pack(push, 1)

typedef struct
{
    SMBiosHeader header; // 0x00
    uint8_t component_name; // 0x04
    uint8_t firmware_version; // 0x05
    uint8_t version_format; // 0x06
    uint8_t firmware_id; // 0x07
    uint8_t firmware_id_format; // 0x08
    uint8_t release_date; // 0x09
    uint8_t manufacturer; // 0x0A
    uint8_t lowest_supported_version; // 0x0B
    uint64_t image_size_bytes; // 0x0C
    uint16_t characteristics; // 0x14
    uint8_t state; // 0x16
    uint8_t associated_component_count; // 0x17
} SMBIOS_Struct_FirmwareInventoryRaw;

#pragma pack(pop)

_Static_assert(sizeof(SMBIOS_Struct_FirmwareInventoryRaw) == SMBIOS_3_10_FIRMWARE_INVENTORY_RAW_SIZE, "Invalid SMBIOS Type 45 size");


typedef struct
{
    const char* component_name;
    const char* firmware_version;
    const char* manufacturer;
    int32_t state;
} FirmwareInventoryInfoDefault;


typedef struct
{
    int32_t version_format;
    const char* firmware_id;
    int32_t firmware_id_format;
    const char* release_date;
    const char* lowest_supported_version;
    int64_t image_size_bytes;
} FirmwareInventoryInfoDetailed;


typedef struct
{
    int32_t handle;
    int32_t characteristics;
    int32_t associated_component_count;
    const uint8_t* associated_component_handles;
} FirmwareInventoryInfoFull;


typedef struct
{
    FirmwareInventoryInfoDefault basic;

    int has_detailed_info;
    FirmwareInventoryInfoDetailed detailed;

    int has_full_info;
    FirmwareInventoryInfoFull full;

} FirmwareInventoryInfo;

#endif
