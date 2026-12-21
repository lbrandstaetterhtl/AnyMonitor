#include "../type_structs/type_25_system_power_controls_struct.h"

#include "../smbios_string.h"
#include "../smbios_types.h"

#include "../../../shared/makros.h"



SystemPowerControlsInfoDefault SMBIOS_PARSE_TYPE_25_DEFAULT(
    SMBiosData* bios_data,
    SMBIOS_Struct_SystemPowerControlsRaw* system_power_controls_info_raw,
    SMBiosStringArea* string_area
)
{
    SystemPowerControlsInfoDefault system_power_controls_info_default = {0};

    (void)bios_data;
    (void)string_area;

    system_power_controls_info_default.next_power_on_month_bcd = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(system_power_controls_info_raw, SMBIOS_Struct_SystemPowerControlsRaw, next_power_on_month_bcd, int32_t, -2);
    system_power_controls_info_default.next_power_on_day_bcd = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(system_power_controls_info_raw, SMBIOS_Struct_SystemPowerControlsRaw, next_power_on_day_bcd, int32_t, -2);

    return system_power_controls_info_default;
}


SystemPowerControlsInfoDetailed SMBIOS_PARSE_TYPE_25_DETAILED(
    SMBiosData* bios_data,
    SMBIOS_Struct_SystemPowerControlsRaw* system_power_controls_info_raw,
    SMBiosStringArea* string_area
)
{
    SystemPowerControlsInfoDetailed system_power_controls_info_detailed = {0};

    (void)bios_data;
    (void)string_area;

    system_power_controls_info_detailed.next_power_on_hour_bcd = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(system_power_controls_info_raw, SMBIOS_Struct_SystemPowerControlsRaw, next_power_on_hour_bcd, int32_t, -2);
    system_power_controls_info_detailed.next_power_on_minute_bcd = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(system_power_controls_info_raw, SMBIOS_Struct_SystemPowerControlsRaw, next_power_on_minute_bcd, int32_t, -2);
    system_power_controls_info_detailed.next_power_on_second_bcd = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(system_power_controls_info_raw, SMBIOS_Struct_SystemPowerControlsRaw, next_power_on_second_bcd, int32_t, -2);

    return system_power_controls_info_detailed;
}


SystemPowerControlsInfoFull SMBIOS_PARSE_TYPE_25_FULL(
    SMBiosData* bios_data,
    SMBIOS_Struct_SystemPowerControlsRaw* system_power_controls_info_raw,
    SMBiosStringArea* string_area
)
{
    SystemPowerControlsInfoFull system_power_controls_info_full = {0};

    (void)bios_data;
    (void)string_area;

    system_power_controls_info_full.handle = system_power_controls_info_raw->header.handle;

    return system_power_controls_info_full;
}

SMBIOS_DEFINE_GET_INFO(SMBIOS_get_system_power_controls_info, SystemPowerControlsInfo, SMBIOS_Struct_SystemPowerControlsRaw, 25)
