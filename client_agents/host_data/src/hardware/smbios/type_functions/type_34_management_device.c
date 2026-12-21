#include "../type_structs/type_34_management_device_struct.h"

#include "../smbios_string.h"
#include "../smbios_types.h"

#include "../../../shared/makros.h"



ManagementDeviceInfoDefault SMBIOS_PARSE_TYPE_34_DEFAULT(
    SMBiosData* bios_data,
    SMBIOS_Struct_ManagementDeviceRaw* management_device_info_raw,
    SMBiosStringArea* string_area
)
{
    ManagementDeviceInfoDefault management_device_info_default = {0};

    (void)bios_data;

    management_device_info_default.description = SMBIOS_GET_STRING(string_area, management_device_info_raw, SMBIOS_Struct_ManagementDeviceRaw, description);
    management_device_info_default.device_type = SMBIOS_GET_FIELD_WITH_UNKNOWN(management_device_info_raw, SMBIOS_Struct_ManagementDeviceRaw, device_type, int32_t, 2);

    return management_device_info_default;
}


ManagementDeviceInfoDetailed SMBIOS_PARSE_TYPE_34_DETAILED(
    SMBiosData* bios_data,
    SMBIOS_Struct_ManagementDeviceRaw* management_device_info_raw,
    SMBiosStringArea* string_area
)
{
    ManagementDeviceInfoDetailed management_device_info_detailed = {0};

    (void)bios_data;
    (void)string_area;

    management_device_info_detailed.address = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(management_device_info_raw, SMBIOS_Struct_ManagementDeviceRaw, address, int64_t, -2);
    management_device_info_detailed.address_type = SMBIOS_GET_FIELD_WITH_UNKNOWN(management_device_info_raw, SMBIOS_Struct_ManagementDeviceRaw, address_type, int32_t, 2);

    return management_device_info_detailed;
}


ManagementDeviceInfoFull SMBIOS_PARSE_TYPE_34_FULL(
    SMBiosData* bios_data,
    SMBIOS_Struct_ManagementDeviceRaw* management_device_info_raw,
    SMBiosStringArea* string_area
)
{
    ManagementDeviceInfoFull management_device_info_full = {0};

    (void)bios_data;
    (void)string_area;

    management_device_info_full.handle = management_device_info_raw->header.handle;

    return management_device_info_full;
}

SMBIOS_DEFINE_GET_INFO(SMBIOS_get_management_device_info, ManagementDeviceInfo, SMBIOS_Struct_ManagementDeviceRaw, 34)
