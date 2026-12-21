#include "../type_structs/type_32_system_boot_struct.h"

#include "../smbios_string.h"
#include "../smbios_types.h"

#include "../../../shared/makros.h"



SystemBootInfoDefault SMBIOS_PARSE_TYPE_32_DEFAULT(
    SMBiosData* bios_data,
    SMBIOS_Struct_SystemBootRaw* system_boot_info_raw,
    SMBiosStringArea* string_area
)
{
    SystemBootInfoDefault system_boot_info_default = {0};

    (void)bios_data;
    (void)string_area;

    system_boot_info_default.boot_status = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(system_boot_info_raw, SMBIOS_Struct_SystemBootRaw, boot_status, int32_t, -2);

    return system_boot_info_default;
}


SystemBootInfoDetailed SMBIOS_PARSE_TYPE_32_DETAILED(
    SMBiosData* bios_data,
    SMBIOS_Struct_SystemBootRaw* system_boot_info_raw,
    SMBiosStringArea* string_area
)
{
    SystemBootInfoDetailed system_boot_info_detailed = {0};

    (void)string_area;

    system_boot_info_detailed.additional_data_length = system_boot_info_raw->header.length - 11;
    system_boot_info_detailed.additional_data = (system_boot_info_detailed.additional_data_length > 0) ? bios_data->table_data + bios_data->read_pos + 11 : NULL;

    return system_boot_info_detailed;
}


SystemBootInfoFull SMBIOS_PARSE_TYPE_32_FULL(
    SMBiosData* bios_data,
    SMBIOS_Struct_SystemBootRaw* system_boot_info_raw,
    SMBiosStringArea* string_area
)
{
    SystemBootInfoFull system_boot_info_full = {0};

    (void)bios_data;
    (void)string_area;

    system_boot_info_full.handle = system_boot_info_raw->header.handle;

    return system_boot_info_full;
}

SMBIOS_DEFINE_GET_INFO(SMBIOS_get_system_boot_info, SystemBootInfo, SMBIOS_Struct_SystemBootRaw, 32)
