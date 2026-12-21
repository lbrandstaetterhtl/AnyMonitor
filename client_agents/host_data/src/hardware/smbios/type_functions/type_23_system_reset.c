#include "../type_structs/type_23_system_reset_struct.h"

#include "../smbios_string.h"
#include "../smbios_types.h"

#include "../../../shared/makros.h"



SystemResetInfoDefault SMBIOS_PARSE_TYPE_23_DEFAULT(
    SMBiosData* bios_data,
    SMBIOS_Struct_SystemResetRaw* system_reset_info_raw,
    SMBiosStringArea* string_area
)
{
    SystemResetInfoDefault system_reset_info_default = {0};

    (void)bios_data;
    (void)string_area;

    system_reset_info_default.reset_count = SMBIOS_GET_FIELD_WITH_UNKNOWN(system_reset_info_raw, SMBIOS_Struct_SystemResetRaw, reset_count, int32_t, 65535);
    system_reset_info_default.automatic_reset_enabled = (system_reset_info_raw->header.length < offsetof(SMBIOS_Struct_SystemResetRaw, capabilities) + sizeof(system_reset_info_raw->capabilities)) ? -2 : (int32_t)((system_reset_info_raw->capabilities >> 0) & 1);

    return system_reset_info_default;
}


SystemResetInfoDetailed SMBIOS_PARSE_TYPE_23_DETAILED(
    SMBiosData* bios_data,
    SMBIOS_Struct_SystemResetRaw* system_reset_info_raw,
    SMBiosStringArea* string_area
)
{
    SystemResetInfoDetailed system_reset_info_detailed = {0};

    (void)bios_data;
    (void)string_area;

    system_reset_info_detailed.reset_limit = SMBIOS_GET_FIELD_WITH_UNKNOWN(system_reset_info_raw, SMBIOS_Struct_SystemResetRaw, reset_limit, int32_t, 65535);
    system_reset_info_detailed.timer_interval_minutes = SMBIOS_GET_FIELD_WITH_UNKNOWN(system_reset_info_raw, SMBIOS_Struct_SystemResetRaw, timer_interval_minutes, int32_t, 65535);
    system_reset_info_detailed.timeout_minutes = SMBIOS_GET_FIELD_WITH_UNKNOWN(system_reset_info_raw, SMBIOS_Struct_SystemResetRaw, timeout_minutes, int32_t, 65535);
    system_reset_info_detailed.watchdog_present = (system_reset_info_raw->header.length < offsetof(SMBIOS_Struct_SystemResetRaw, capabilities) + sizeof(system_reset_info_raw->capabilities)) ? -2 : (int32_t)((system_reset_info_raw->capabilities >> 5) & 1);
    system_reset_info_detailed.boot_option = (system_reset_info_raw->header.length < offsetof(SMBIOS_Struct_SystemResetRaw, capabilities) + sizeof(system_reset_info_raw->capabilities)) ? -2 : (int32_t)((system_reset_info_raw->capabilities >> 1) & 3);
    system_reset_info_detailed.boot_option_on_limit = (system_reset_info_raw->header.length < offsetof(SMBIOS_Struct_SystemResetRaw, capabilities) + sizeof(system_reset_info_raw->capabilities)) ? -2 : (int32_t)((system_reset_info_raw->capabilities >> 3) & 3);

    return system_reset_info_detailed;
}


SystemResetInfoFull SMBIOS_PARSE_TYPE_23_FULL(
    SMBiosData* bios_data,
    SMBIOS_Struct_SystemResetRaw* system_reset_info_raw,
    SMBiosStringArea* string_area
)
{
    SystemResetInfoFull system_reset_info_full = {0};

    (void)bios_data;
    (void)string_area;

    system_reset_info_full.handle = system_reset_info_raw->header.handle;
    system_reset_info_full.capabilities = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(system_reset_info_raw, SMBIOS_Struct_SystemResetRaw, capabilities, int32_t, -2);

    return system_reset_info_full;
}

SMBIOS_DEFINE_GET_INFO(SMBIOS_get_system_reset_info, SystemResetInfo, SMBIOS_Struct_SystemResetRaw, 23)
