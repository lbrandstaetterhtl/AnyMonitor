#include "../type_structs/type_36_management_device_threshold_struct.h"

#include "../smbios_string.h"
#include "../smbios_types.h"

#include "../../../shared/makros.h"



ManagementDeviceThresholdInfoDefault SMBIOS_PARSE_TYPE_36_DEFAULT(
    SMBiosData* bios_data,
    SMBIOS_Struct_ManagementDeviceThresholdRaw* management_device_threshold_info_raw,
    SMBiosStringArea* string_area
)
{
    ManagementDeviceThresholdInfoDefault management_device_threshold_info_default = {0};

    (void)bios_data;
    (void)string_area;

    management_device_threshold_info_default.lower_non_critical_raw = SMBIOS_GET_FIELD_WITH_UNKNOWN(management_device_threshold_info_raw, SMBIOS_Struct_ManagementDeviceThresholdRaw, lower_non_critical_raw, int32_t, 0x8000);
    management_device_threshold_info_default.upper_non_critical_raw = SMBIOS_GET_FIELD_WITH_UNKNOWN(management_device_threshold_info_raw, SMBIOS_Struct_ManagementDeviceThresholdRaw, upper_non_critical_raw, int32_t, 0x8000);

    return management_device_threshold_info_default;
}


ManagementDeviceThresholdInfoDetailed SMBIOS_PARSE_TYPE_36_DETAILED(
    SMBiosData* bios_data,
    SMBIOS_Struct_ManagementDeviceThresholdRaw* management_device_threshold_info_raw,
    SMBiosStringArea* string_area
)
{
    ManagementDeviceThresholdInfoDetailed management_device_threshold_info_detailed = {0};

    (void)bios_data;
    (void)string_area;

    management_device_threshold_info_detailed.lower_critical_raw = SMBIOS_GET_FIELD_WITH_UNKNOWN(management_device_threshold_info_raw, SMBIOS_Struct_ManagementDeviceThresholdRaw, lower_critical_raw, int32_t, 0x8000);
    management_device_threshold_info_detailed.upper_critical_raw = SMBIOS_GET_FIELD_WITH_UNKNOWN(management_device_threshold_info_raw, SMBIOS_Struct_ManagementDeviceThresholdRaw, upper_critical_raw, int32_t, 0x8000);

    return management_device_threshold_info_detailed;
}


ManagementDeviceThresholdInfoFull SMBIOS_PARSE_TYPE_36_FULL(
    SMBiosData* bios_data,
    SMBIOS_Struct_ManagementDeviceThresholdRaw* management_device_threshold_info_raw,
    SMBiosStringArea* string_area
)
{
    ManagementDeviceThresholdInfoFull management_device_threshold_info_full = {0};

    (void)bios_data;
    (void)string_area;

    management_device_threshold_info_full.handle = management_device_threshold_info_raw->header.handle;
    management_device_threshold_info_full.lower_non_recoverable_raw = SMBIOS_GET_FIELD_WITH_UNKNOWN(management_device_threshold_info_raw, SMBIOS_Struct_ManagementDeviceThresholdRaw, lower_non_recoverable_raw, int32_t, 0x8000);
    management_device_threshold_info_full.upper_non_recoverable_raw = SMBIOS_GET_FIELD_WITH_UNKNOWN(management_device_threshold_info_raw, SMBIOS_Struct_ManagementDeviceThresholdRaw, upper_non_recoverable_raw, int32_t, 0x8000);

    return management_device_threshold_info_full;
}

SMBIOS_DEFINE_GET_INFO(SMBIOS_get_management_device_threshold_info, ManagementDeviceThresholdInfo, SMBIOS_Struct_ManagementDeviceThresholdRaw, 36)
