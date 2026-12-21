#include "../type_structs/type_35_management_device_component_struct.h"

#include "../smbios_string.h"
#include "../smbios_types.h"

#include "../../../shared/makros.h"



ManagementDeviceComponentInfoDefault SMBIOS_PARSE_TYPE_35_DEFAULT(
    SMBiosData* bios_data,
    SMBIOS_Struct_ManagementDeviceComponentRaw* management_device_component_info_raw,
    SMBiosStringArea* string_area
)
{
    ManagementDeviceComponentInfoDefault management_device_component_info_default = {0};

    (void)bios_data;

    management_device_component_info_default.description = SMBIOS_GET_STRING(string_area, management_device_component_info_raw, SMBIOS_Struct_ManagementDeviceComponentRaw, description);
    management_device_component_info_default.management_device_handle = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(management_device_component_info_raw, SMBIOS_Struct_ManagementDeviceComponentRaw, management_device_handle, int32_t, -2);

    return management_device_component_info_default;
}


ManagementDeviceComponentInfoDetailed SMBIOS_PARSE_TYPE_35_DETAILED(
    SMBiosData* bios_data,
    SMBIOS_Struct_ManagementDeviceComponentRaw* management_device_component_info_raw,
    SMBiosStringArea* string_area
)
{
    ManagementDeviceComponentInfoDetailed management_device_component_info_detailed = {0};

    (void)bios_data;
    (void)string_area;

    management_device_component_info_detailed.component_handle = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(management_device_component_info_raw, SMBIOS_Struct_ManagementDeviceComponentRaw, component_handle, int32_t, -2);
    management_device_component_info_detailed.threshold_handle = SMBIOS_GET_FIELD_WITH_UNKNOWN(management_device_component_info_raw, SMBIOS_Struct_ManagementDeviceComponentRaw, threshold_handle, int32_t, 65535);

    return management_device_component_info_detailed;
}


ManagementDeviceComponentInfoFull SMBIOS_PARSE_TYPE_35_FULL(
    SMBiosData* bios_data,
    SMBIOS_Struct_ManagementDeviceComponentRaw* management_device_component_info_raw,
    SMBiosStringArea* string_area
)
{
    ManagementDeviceComponentInfoFull management_device_component_info_full = {0};

    (void)bios_data;
    (void)string_area;

    management_device_component_info_full.handle = management_device_component_info_raw->header.handle;

    return management_device_component_info_full;
}

SMBIOS_DEFINE_GET_INFO(SMBIOS_get_management_device_component_info, ManagementDeviceComponentInfo, SMBIOS_Struct_ManagementDeviceComponentRaw, 35)
