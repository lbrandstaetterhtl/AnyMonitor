#include "../type_structs/type_21_pointing_device_struct.h"

#include "../smbios_string.h"
#include "../smbios_types.h"

#include "../../../shared/makros.h"



PointingDeviceInfoDefault SMBIOS_PARSE_TYPE_21_DEFAULT(
    SMBiosData* bios_data,
    SMBIOS_Struct_PointingDeviceRaw* pointing_device_info_raw,
    SMBiosStringArea* string_area
)
{
    PointingDeviceInfoDefault pointing_device_info_default = {0};

    (void)bios_data;
    (void)string_area;

    pointing_device_info_default.device_type = SMBIOS_GET_FIELD_WITH_UNKNOWN(pointing_device_info_raw, SMBIOS_Struct_PointingDeviceRaw, device_type, int32_t, 2);
    pointing_device_info_default.number_of_buttons = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(pointing_device_info_raw, SMBIOS_Struct_PointingDeviceRaw, number_of_buttons, int32_t, -2);

    return pointing_device_info_default;
}


PointingDeviceInfoDetailed SMBIOS_PARSE_TYPE_21_DETAILED(
    SMBiosData* bios_data,
    SMBIOS_Struct_PointingDeviceRaw* pointing_device_info_raw,
    SMBiosStringArea* string_area
)
{
    PointingDeviceInfoDetailed pointing_device_info_detailed = {0};

    (void)bios_data;
    (void)string_area;

    pointing_device_info_detailed.interface_type = SMBIOS_GET_FIELD_WITH_UNKNOWN(pointing_device_info_raw, SMBIOS_Struct_PointingDeviceRaw, interface_type, int32_t, 2);

    return pointing_device_info_detailed;
}


PointingDeviceInfoFull SMBIOS_PARSE_TYPE_21_FULL(
    SMBiosData* bios_data,
    SMBIOS_Struct_PointingDeviceRaw* pointing_device_info_raw,
    SMBiosStringArea* string_area
)
{
    PointingDeviceInfoFull pointing_device_info_full = {0};

    (void)bios_data;
    (void)string_area;

    pointing_device_info_full.handle = pointing_device_info_raw->header.handle;

    return pointing_device_info_full;
}

SMBIOS_DEFINE_GET_INFO(SMBIOS_get_pointing_device_info, PointingDeviceInfo, SMBIOS_Struct_PointingDeviceRaw, 21)
