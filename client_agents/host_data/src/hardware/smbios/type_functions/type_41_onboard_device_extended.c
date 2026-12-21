#include "../type_structs/type_41_onboard_device_extended_struct.h"

#include "../smbios_string.h"
#include "../smbios_types.h"

#include "../../../shared/makros.h"



OnboardDeviceExtendedInfoDefault SMBIOS_PARSE_TYPE_41_DEFAULT(
    SMBiosData* bios_data,
    SMBIOS_Struct_OnboardDeviceExtendedRaw* onboard_device_extended_info_raw,
    SMBiosStringArea* string_area
)
{
    OnboardDeviceExtendedInfoDefault onboard_device_extended_info_default = {0};

    (void)bios_data;

    onboard_device_extended_info_default.reference_designation = SMBIOS_GET_STRING(string_area, onboard_device_extended_info_raw, SMBIOS_Struct_OnboardDeviceExtendedRaw, reference_designation);
    onboard_device_extended_info_default.device_type = (onboard_device_extended_info_raw->header.length < offsetof(SMBIOS_Struct_OnboardDeviceExtendedRaw, device_type_raw) + sizeof(onboard_device_extended_info_raw->device_type_raw)) ? -2 : (int32_t)((onboard_device_extended_info_raw->device_type_raw >> 0) & 127);
    onboard_device_extended_info_default.enabled = (onboard_device_extended_info_raw->header.length < offsetof(SMBIOS_Struct_OnboardDeviceExtendedRaw, device_type_raw) + sizeof(onboard_device_extended_info_raw->device_type_raw)) ? -2 : (int32_t)((onboard_device_extended_info_raw->device_type_raw >> 7) & 1);

    return onboard_device_extended_info_default;
}


OnboardDeviceExtendedInfoDetailed SMBIOS_PARSE_TYPE_41_DETAILED(
    SMBiosData* bios_data,
    SMBIOS_Struct_OnboardDeviceExtendedRaw* onboard_device_extended_info_raw,
    SMBiosStringArea* string_area
)
{
    OnboardDeviceExtendedInfoDetailed onboard_device_extended_info_detailed = {0};

    (void)bios_data;
    (void)string_area;

    onboard_device_extended_info_detailed.device_type_instance = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(onboard_device_extended_info_raw, SMBIOS_Struct_OnboardDeviceExtendedRaw, device_type_instance, int32_t, -2);
    onboard_device_extended_info_detailed.segment_group = SMBIOS_GET_FIELD_WITH_UNKNOWN(onboard_device_extended_info_raw, SMBIOS_Struct_OnboardDeviceExtendedRaw, segment_group, int32_t, 65535);
    onboard_device_extended_info_detailed.bus_number = SMBIOS_GET_FIELD_WITH_UNKNOWN(onboard_device_extended_info_raw, SMBIOS_Struct_OnboardDeviceExtendedRaw, bus_number, int32_t, 255);

    return onboard_device_extended_info_detailed;
}


OnboardDeviceExtendedInfoFull SMBIOS_PARSE_TYPE_41_FULL(
    SMBiosData* bios_data,
    SMBIOS_Struct_OnboardDeviceExtendedRaw* onboard_device_extended_info_raw,
    SMBiosStringArea* string_area
)
{
    OnboardDeviceExtendedInfoFull onboard_device_extended_info_full = {0};

    (void)bios_data;
    (void)string_area;

    onboard_device_extended_info_full.handle = onboard_device_extended_info_raw->header.handle;
    onboard_device_extended_info_full.device_type_raw = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(onboard_device_extended_info_raw, SMBIOS_Struct_OnboardDeviceExtendedRaw, device_type_raw, int32_t, -2);
    onboard_device_extended_info_full.device_function_raw = SMBIOS_GET_FIELD_WITH_UNKNOWN(onboard_device_extended_info_raw, SMBIOS_Struct_OnboardDeviceExtendedRaw, device_function_raw, int32_t, 255);

    return onboard_device_extended_info_full;
}

SMBIOS_DEFINE_GET_INFO(SMBIOS_get_onboard_device_extended_info, OnboardDeviceExtendedInfo, SMBIOS_Struct_OnboardDeviceExtendedRaw, 41)
