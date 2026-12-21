#include "../type_structs/type_27_cooling_device_struct.h"

#include "../smbios_string.h"
#include "../smbios_types.h"

#include "../../../shared/makros.h"



CoolingDeviceInfoDefault SMBIOS_PARSE_TYPE_27_DEFAULT(
    SMBiosData* bios_data,
    SMBIOS_Struct_CoolingDeviceRaw* cooling_device_info_raw,
    SMBiosStringArea* string_area
)
{
    CoolingDeviceInfoDefault cooling_device_info_default = {0};

    (void)bios_data;

    cooling_device_info_default.nominal_speed_rpm = SMBIOS_GET_FIELD_WITH_UNKNOWN(cooling_device_info_raw, SMBIOS_Struct_CoolingDeviceRaw, nominal_speed_rpm, int32_t, 0x8000);
    cooling_device_info_default.description = SMBIOS_GET_STRING(string_area, cooling_device_info_raw, SMBIOS_Struct_CoolingDeviceRaw, description);
    cooling_device_info_default.device_type = (cooling_device_info_raw->header.length < offsetof(SMBIOS_Struct_CoolingDeviceRaw, device_type_and_status) + sizeof(cooling_device_info_raw->device_type_and_status)) ? -2 : (int32_t)((cooling_device_info_raw->device_type_and_status >> 0) & 31);
    cooling_device_info_default.status = (cooling_device_info_raw->header.length < offsetof(SMBIOS_Struct_CoolingDeviceRaw, device_type_and_status) + sizeof(cooling_device_info_raw->device_type_and_status)) ? -2 : (int32_t)((cooling_device_info_raw->device_type_and_status >> 5) & 7);

    return cooling_device_info_default;
}


CoolingDeviceInfoDetailed SMBIOS_PARSE_TYPE_27_DETAILED(
    SMBiosData* bios_data,
    SMBIOS_Struct_CoolingDeviceRaw* cooling_device_info_raw,
    SMBiosStringArea* string_area
)
{
    CoolingDeviceInfoDetailed cooling_device_info_detailed = {0};

    (void)bios_data;
    (void)string_area;

    cooling_device_info_detailed.temperature_probe_handle = SMBIOS_GET_FIELD_WITH_UNKNOWN(cooling_device_info_raw, SMBIOS_Struct_CoolingDeviceRaw, temperature_probe_handle, int32_t, 65535);
    cooling_device_info_detailed.cooling_unit_group = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(cooling_device_info_raw, SMBIOS_Struct_CoolingDeviceRaw, cooling_unit_group, int32_t, -2);

    return cooling_device_info_detailed;
}


CoolingDeviceInfoFull SMBIOS_PARSE_TYPE_27_FULL(
    SMBiosData* bios_data,
    SMBIOS_Struct_CoolingDeviceRaw* cooling_device_info_raw,
    SMBiosStringArea* string_area
)
{
    CoolingDeviceInfoFull cooling_device_info_full = {0};

    (void)bios_data;
    (void)string_area;

    cooling_device_info_full.handle = cooling_device_info_raw->header.handle;
    cooling_device_info_full.device_type_and_status = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(cooling_device_info_raw, SMBIOS_Struct_CoolingDeviceRaw, device_type_and_status, int32_t, -2);
    cooling_device_info_full.oem_defined = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(cooling_device_info_raw, SMBIOS_Struct_CoolingDeviceRaw, oem_defined, int64_t, -2);

    return cooling_device_info_full;
}

SMBIOS_DEFINE_GET_INFO(SMBIOS_get_cooling_device_info, CoolingDeviceInfo, SMBIOS_Struct_CoolingDeviceRaw, 27)
