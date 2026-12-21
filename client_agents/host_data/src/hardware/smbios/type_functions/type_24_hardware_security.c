#include "../type_structs/type_24_hardware_security_struct.h"

#include "../smbios_string.h"
#include "../smbios_types.h"

#include "../../../shared/makros.h"



HardwareSecurityInfoDefault SMBIOS_PARSE_TYPE_24_DEFAULT(
    SMBiosData* bios_data,
    SMBIOS_Struct_HardwareSecurityRaw* hardware_security_info_raw,
    SMBiosStringArea* string_area
)
{
    HardwareSecurityInfoDefault hardware_security_info_default = {0};

    (void)bios_data;
    (void)string_area;

    hardware_security_info_default.power_on_password_status = (hardware_security_info_raw->header.length < offsetof(SMBIOS_Struct_HardwareSecurityRaw, hardware_security_settings) + sizeof(hardware_security_info_raw->hardware_security_settings)) ? -2 : REPLACE_VALUE((int32_t)((hardware_security_info_raw->hardware_security_settings >> 6) & 3), 3, -1);
    hardware_security_info_default.keyboard_password_status = (hardware_security_info_raw->header.length < offsetof(SMBIOS_Struct_HardwareSecurityRaw, hardware_security_settings) + sizeof(hardware_security_info_raw->hardware_security_settings)) ? -2 : REPLACE_VALUE((int32_t)((hardware_security_info_raw->hardware_security_settings >> 4) & 3), 3, -1);

    return hardware_security_info_default;
}


HardwareSecurityInfoDetailed SMBIOS_PARSE_TYPE_24_DETAILED(
    SMBiosData* bios_data,
    SMBIOS_Struct_HardwareSecurityRaw* hardware_security_info_raw,
    SMBiosStringArea* string_area
)
{
    HardwareSecurityInfoDetailed hardware_security_info_detailed = {0};

    (void)bios_data;
    (void)string_area;

    hardware_security_info_detailed.administrator_password_status = (hardware_security_info_raw->header.length < offsetof(SMBIOS_Struct_HardwareSecurityRaw, hardware_security_settings) + sizeof(hardware_security_info_raw->hardware_security_settings)) ? -2 : REPLACE_VALUE((int32_t)((hardware_security_info_raw->hardware_security_settings >> 2) & 3), 3, -1);
    hardware_security_info_detailed.front_panel_reset_status = (hardware_security_info_raw->header.length < offsetof(SMBIOS_Struct_HardwareSecurityRaw, hardware_security_settings) + sizeof(hardware_security_info_raw->hardware_security_settings)) ? -2 : REPLACE_VALUE((int32_t)((hardware_security_info_raw->hardware_security_settings >> 0) & 3), 3, -1);

    return hardware_security_info_detailed;
}


HardwareSecurityInfoFull SMBIOS_PARSE_TYPE_24_FULL(
    SMBiosData* bios_data,
    SMBIOS_Struct_HardwareSecurityRaw* hardware_security_info_raw,
    SMBiosStringArea* string_area
)
{
    HardwareSecurityInfoFull hardware_security_info_full = {0};

    (void)bios_data;
    (void)string_area;

    hardware_security_info_full.handle = hardware_security_info_raw->header.handle;
    hardware_security_info_full.hardware_security_settings = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(hardware_security_info_raw, SMBIOS_Struct_HardwareSecurityRaw, hardware_security_settings, int32_t, -2);

    return hardware_security_info_full;
}

SMBIOS_DEFINE_GET_INFO(SMBIOS_get_hardware_security_info, HardwareSecurityInfo, SMBIOS_Struct_HardwareSecurityRaw, 24)
