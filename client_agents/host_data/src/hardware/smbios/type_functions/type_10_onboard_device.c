#include "../type_structs/type_10_onboard_device_struct.h"

#include "../smbios_string.h"
#include "../smbios_types.h"

#include "../../../shared/makros.h"



OnboardDeviceInfoDefault SMBIOS_PARSE_TYPE_10_DEFAULT(
    SMBiosData* bios_data,
    SMBIOS_Struct_OnboardDeviceRaw* onboard_device_info_raw,
    SMBiosStringArea* string_area
)
{
    OnboardDeviceInfoDefault onboard_device_info_default = {0};

    (void)bios_data;
    (void)string_area;

    onboard_device_info_default.device_count = (onboard_device_info_raw->header.length - 4) / 2;

    return onboard_device_info_default;
}


OnboardDeviceInfoDetailed SMBIOS_PARSE_TYPE_10_DETAILED(
    SMBiosData* bios_data,
    SMBIOS_Struct_OnboardDeviceRaw* onboard_device_info_raw,
    SMBiosStringArea* string_area
)
{
    OnboardDeviceInfoDetailed onboard_device_info_detailed = {0};


    onboard_device_info_detailed.device_count = (onboard_device_info_raw->header.length - 4) / 2;
    onboard_device_info_detailed.string_data = string_area->data;
    onboard_device_info_detailed.string_length = string_area->length;
    onboard_device_info_detailed.devices = (onboard_device_info_detailed.device_count > 0) ? bios_data->table_data + bios_data->read_pos + 4 : NULL;

    return onboard_device_info_detailed;
}


OnboardDeviceInfoFull SMBIOS_PARSE_TYPE_10_FULL(
    SMBiosData* bios_data,
    SMBIOS_Struct_OnboardDeviceRaw* onboard_device_info_raw,
    SMBiosStringArea* string_area
)
{
    OnboardDeviceInfoFull onboard_device_info_full = {0};

    (void)bios_data;
    (void)string_area;

    onboard_device_info_full.handle = onboard_device_info_raw->header.handle;

    return onboard_device_info_full;
}

SMBIOS_DEFINE_GET_INFO(SMBIOS_get_onboard_device_info, OnboardDeviceInfo, SMBIOS_Struct_OnboardDeviceRaw, 10)
