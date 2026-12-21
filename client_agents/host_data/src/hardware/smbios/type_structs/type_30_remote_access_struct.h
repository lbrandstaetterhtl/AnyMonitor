#ifndef TYPE_30_REMOTE_ACCESS_STRUCT_H
#define TYPE_30_REMOTE_ACCESS_STRUCT_H

#include "../smbios.h"
#include <stdint.h>
#include <stddef.h>

#define SMBIOS_3_10_REMOTE_ACCESS_RAW_SIZE 6

#pragma pack(push, 1)

typedef struct
{
    SMBiosHeader header; // 0x00
    uint8_t manufacturer; // 0x04
    uint8_t connections; // 0x05
} SMBIOS_Struct_RemoteAccessRaw;

#pragma pack(pop)

_Static_assert(sizeof(SMBIOS_Struct_RemoteAccessRaw) == SMBIOS_3_10_REMOTE_ACCESS_RAW_SIZE, "Invalid SMBIOS Type 30 size");


typedef struct
{
    const char* manufacturer;
    int32_t inbound_enabled;
} RemoteAccessInfoDefault;


typedef struct
{
    int32_t outbound_enabled;
} RemoteAccessInfoDetailed;


typedef struct
{
    int32_t handle;
    int32_t connections;
} RemoteAccessInfoFull;


typedef struct
{
    RemoteAccessInfoDefault basic;

    int has_detailed_info;
    RemoteAccessInfoDetailed detailed;

    int has_full_info;
    RemoteAccessInfoFull full;

} RemoteAccessInfo;

#endif
