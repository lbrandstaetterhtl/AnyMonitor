#ifndef TYPE_01_SYSTEM_STRUCT_H
#define TYPE_01_SYSTEM_STRUCT_H

#include "../smbios.h"
#include <stdint.h>
#include <stddef.h>

#define SMBIOS_3_10_SYSTEM_RAW_SIZE 27

#pragma pack(push, 1)

typedef struct
{
    SMBiosHeader header; // 0x00
    uint8_t manufacturer; // 0x04
    uint8_t product_name; // 0x05
    uint8_t version; // 0x06
    uint8_t serial_number; // 0x07
    uint8_t uuid[16]; // 0x08
    uint8_t wake_up_type; // 0x18
    uint8_t sku_number; // 0x19
    uint8_t family; // 0x1A
} SMBIOS_Struct_SystemRaw;

#pragma pack(pop)

_Static_assert(sizeof(SMBIOS_Struct_SystemRaw) == SMBIOS_3_10_SYSTEM_RAW_SIZE, "Invalid SMBIOS Type 1 size");


typedef struct
{
    const char* manufacturer;
    const char* product_name;
    const char* serial_number;
    const char* family;
} SystemInfoDefault;


typedef struct
{
    const char* version;
    const char* sku_number;
    char uuid[37];
} SystemInfoDetailed;


typedef struct
{
    int32_t handle;
    int32_t wake_up_type;
} SystemInfoFull;


typedef struct
{
    SystemInfoDefault basic;

    int has_detailed_info;
    SystemInfoDetailed detailed;

    int has_full_info;
    SystemInfoFull full;

} SystemInfo;

#endif
