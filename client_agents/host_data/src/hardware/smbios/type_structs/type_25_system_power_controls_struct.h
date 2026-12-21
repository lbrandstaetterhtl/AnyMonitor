#ifndef TYPE_25_SYSTEM_POWER_CONTROLS_STRUCT_H
#define TYPE_25_SYSTEM_POWER_CONTROLS_STRUCT_H

#include "../smbios.h"
#include <stdint.h>
#include <stddef.h>

#define SMBIOS_3_10_SYSTEM_POWER_CONTROLS_RAW_SIZE 9

#pragma pack(push, 1)

typedef struct
{
    SMBiosHeader header; // 0x00
    uint8_t next_power_on_month_bcd; // 0x04
    uint8_t next_power_on_day_bcd; // 0x05
    uint8_t next_power_on_hour_bcd; // 0x06
    uint8_t next_power_on_minute_bcd; // 0x07
    uint8_t next_power_on_second_bcd; // 0x08
} SMBIOS_Struct_SystemPowerControlsRaw;

#pragma pack(pop)

_Static_assert(sizeof(SMBIOS_Struct_SystemPowerControlsRaw) == SMBIOS_3_10_SYSTEM_POWER_CONTROLS_RAW_SIZE, "Invalid SMBIOS Type 25 size");


typedef struct
{
    int32_t next_power_on_month_bcd;
    int32_t next_power_on_day_bcd;
} SystemPowerControlsInfoDefault;


typedef struct
{
    int32_t next_power_on_hour_bcd;
    int32_t next_power_on_minute_bcd;
    int32_t next_power_on_second_bcd;
} SystemPowerControlsInfoDetailed;


typedef struct
{
    int32_t handle;
} SystemPowerControlsInfoFull;


typedef struct
{
    SystemPowerControlsInfoDefault basic;

    int has_detailed_info;
    SystemPowerControlsInfoDetailed detailed;

    int has_full_info;
    SystemPowerControlsInfoFull full;

} SystemPowerControlsInfo;

#endif
