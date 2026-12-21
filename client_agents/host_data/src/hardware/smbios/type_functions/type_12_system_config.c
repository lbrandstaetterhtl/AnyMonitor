#include "../type_structs/type_12_system_config_struct.h"

#include "../smbios_string.h"
#include "../smbios_types.h"

#include "../../../shared/makros.h"



SystemConfigInfoDefault SMBIOS_PARSE_TYPE_12_DEFAULT(
    SMBiosData* bios_data,
    SMBIOS_Struct_SystemConfigRaw* system_config_info_raw,
    SMBiosStringArea* string_area
)
{
    SystemConfigInfoDefault system_config_info_default = {0};

    (void)bios_data;
    (void)string_area;

    system_config_info_default.string_count = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(system_config_info_raw, SMBIOS_Struct_SystemConfigRaw, string_count, int32_t, -2);

    return system_config_info_default;
}


SystemConfigInfoDetailed SMBIOS_PARSE_TYPE_12_DETAILED(
    SMBiosData* bios_data,
    SMBIOS_Struct_SystemConfigRaw* system_config_info_raw,
    SMBiosStringArea* string_area
)
{
    SystemConfigInfoDetailed system_config_info_detailed = {0};

    (void)bios_data;

    system_config_info_detailed.string_count = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(system_config_info_raw, SMBIOS_Struct_SystemConfigRaw, string_count, int32_t, -2);
    system_config_info_detailed.string_data = string_area->data;
    system_config_info_detailed.string_length = string_area->length;

    return system_config_info_detailed;
}


SystemConfigInfoFull SMBIOS_PARSE_TYPE_12_FULL(
    SMBiosData* bios_data,
    SMBIOS_Struct_SystemConfigRaw* system_config_info_raw,
    SMBiosStringArea* string_area
)
{
    SystemConfigInfoFull system_config_info_full = {0};

    (void)bios_data;
    (void)string_area;

    system_config_info_full.handle = system_config_info_raw->header.handle;

    return system_config_info_full;
}

SMBIOS_DEFINE_GET_INFO(SMBIOS_get_system_config_info, SystemConfigInfo, SMBIOS_Struct_SystemConfigRaw, 12)
