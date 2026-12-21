#ifndef TYPE_23_SYSTEM_RESET_STRUCT_H
#define TYPE_23_SYSTEM_RESET_STRUCT_H

#include "../smbios.h"
#include <stdint.h>
#include <stddef.h>

#define SMBIOS_3_10_SYSTEM_RESET_RAW_SIZE 13

#pragma pack(push, 1)

typedef struct
{
    SMBiosHeader header; // 0x00
    uint8_t capabilities; // 0x04
    uint16_t reset_count; // 0x05
    uint16_t reset_limit; // 0x07
    uint16_t timer_interval_minutes; // 0x09
    uint16_t timeout_minutes; // 0x0B
} SMBIOS_Struct_SystemResetRaw;

#pragma pack(pop)

_Static_assert(sizeof(SMBIOS_Struct_SystemResetRaw) == SMBIOS_3_10_SYSTEM_RESET_RAW_SIZE, "Invalid SMBIOS Type 23 size");


typedef struct
{
    int32_t reset_count;
    int32_t automatic_reset_enabled;
} SystemResetInfoDefault;


typedef struct
{
    int32_t reset_limit;
    int32_t timer_interval_minutes;
    int32_t timeout_minutes;
    int32_t watchdog_present;
    int32_t boot_option;
    int32_t boot_option_on_limit;
} SystemResetInfoDetailed;


typedef struct
{
    int32_t handle;
    int32_t capabilities;
} SystemResetInfoFull;


typedef struct
{
    SystemResetInfoDefault basic;

    int has_detailed_info;
    SystemResetInfoDetailed detailed;

    int has_full_info;
    SystemResetInfoFull full;

} SystemResetInfo;

#endif
