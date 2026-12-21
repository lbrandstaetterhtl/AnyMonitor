#ifndef TYPE_24_HARDWARE_SECURITY_STRUCT_H
#define TYPE_24_HARDWARE_SECURITY_STRUCT_H

#include "../smbios.h"
#include <stdint.h>
#include <stddef.h>

#define SMBIOS_3_10_HARDWARE_SECURITY_RAW_SIZE 5

#pragma pack(push, 1)

typedef struct
{
    SMBiosHeader header; // 0x00
    uint8_t hardware_security_settings; // 0x04
} SMBIOS_Struct_HardwareSecurityRaw;

#pragma pack(pop)

_Static_assert(sizeof(SMBIOS_Struct_HardwareSecurityRaw) == SMBIOS_3_10_HARDWARE_SECURITY_RAW_SIZE, "Invalid SMBIOS Type 24 size");


typedef struct
{
    int32_t power_on_password_status;
    int32_t keyboard_password_status;
} HardwareSecurityInfoDefault;


typedef struct
{
    int32_t administrator_password_status;
    int32_t front_panel_reset_status;
} HardwareSecurityInfoDetailed;


typedef struct
{
    int32_t handle;
    int32_t hardware_security_settings;
} HardwareSecurityInfoFull;


typedef struct
{
    HardwareSecurityInfoDefault basic;

    int has_detailed_info;
    HardwareSecurityInfoDetailed detailed;

    int has_full_info;
    HardwareSecurityInfoFull full;

} HardwareSecurityInfo;

#endif
