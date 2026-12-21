#include "../type_structs/type_22_battery_struct.h"

#include "../smbios_string.h"
#include "../smbios_types.h"

#include "../../../shared/makros.h"

static int64_t _Get_design_capacity(SMBIOS_Struct_BatteryRaw* battery_info_raw)
{
    int32_t capacity = SMBIOS_GET_FIELD_WITH_UNKNOWN(battery_info_raw, SMBIOS_Struct_BatteryRaw, design_capacity_raw, int32_t, 0);
    if (capacity < 0)
        return capacity;
    int32_t multiplier = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(battery_info_raw, SMBIOS_Struct_BatteryRaw, design_capacity_multiplier, int32_t, 1);
    return (int64_t)capacity * multiplier;
}


BatteryInfoDefault SMBIOS_PARSE_TYPE_22_DEFAULT(
    SMBiosData* bios_data,
    SMBIOS_Struct_BatteryRaw* battery_info_raw,
    SMBiosStringArea* string_area
)
{
    BatteryInfoDefault battery_info_default = {0};

    (void)bios_data;

    battery_info_default.location = SMBIOS_GET_STRING(string_area, battery_info_raw, SMBIOS_Struct_BatteryRaw, location);
    battery_info_default.manufacturer = SMBIOS_GET_STRING(string_area, battery_info_raw, SMBIOS_Struct_BatteryRaw, manufacturer);
    battery_info_default.device_name = SMBIOS_GET_STRING(string_area, battery_info_raw, SMBIOS_Struct_BatteryRaw, device_name);
    battery_info_default.device_chemistry = SMBIOS_GET_FIELD_WITH_UNKNOWN(battery_info_raw, SMBIOS_Struct_BatteryRaw, device_chemistry, int32_t, 2);
    battery_info_default.design_voltage_mv = SMBIOS_GET_FIELD_WITH_UNKNOWN(battery_info_raw, SMBIOS_Struct_BatteryRaw, design_voltage_mv, int32_t, 0);
    battery_info_default.design_capacity_mwh = _Get_design_capacity(battery_info_raw);

    return battery_info_default;
}


BatteryInfoDetailed SMBIOS_PARSE_TYPE_22_DETAILED(
    SMBiosData* bios_data,
    SMBIOS_Struct_BatteryRaw* battery_info_raw,
    SMBiosStringArea* string_area
)
{
    BatteryInfoDetailed battery_info_detailed = {0};

    (void)bios_data;

    battery_info_detailed.manufacture_date = SMBIOS_GET_STRING(string_area, battery_info_raw, SMBIOS_Struct_BatteryRaw, manufacture_date);
    battery_info_detailed.serial_number = SMBIOS_GET_STRING(string_area, battery_info_raw, SMBIOS_Struct_BatteryRaw, serial_number);
    battery_info_detailed.sbds_version_number = SMBIOS_GET_STRING(string_area, battery_info_raw, SMBIOS_Struct_BatteryRaw, sbds_version_number);
    battery_info_detailed.maximum_error_percent = SMBIOS_GET_FIELD_WITH_UNKNOWN(battery_info_raw, SMBIOS_Struct_BatteryRaw, maximum_error_percent, int32_t, 255);
    battery_info_detailed.sbds_device_chemistry = SMBIOS_GET_STRING(string_area, battery_info_raw, SMBIOS_Struct_BatteryRaw, sbds_device_chemistry);

    return battery_info_detailed;
}


BatteryInfoFull SMBIOS_PARSE_TYPE_22_FULL(
    SMBiosData* bios_data,
    SMBIOS_Struct_BatteryRaw* battery_info_raw,
    SMBiosStringArea* string_area
)
{
    BatteryInfoFull battery_info_full = {0};

    (void)bios_data;
    (void)string_area;

    battery_info_full.handle = battery_info_raw->header.handle;
    battery_info_full.sbds_serial_number_raw = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(battery_info_raw, SMBIOS_Struct_BatteryRaw, sbds_serial_number_raw, int32_t, -2);
    battery_info_full.sbds_manufacture_date_raw = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(battery_info_raw, SMBIOS_Struct_BatteryRaw, sbds_manufacture_date_raw, int32_t, -2);
    battery_info_full.design_capacity_multiplier = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(battery_info_raw, SMBIOS_Struct_BatteryRaw, design_capacity_multiplier, int32_t, -2);
    battery_info_full.oem_specific = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(battery_info_raw, SMBIOS_Struct_BatteryRaw, oem_specific, int64_t, -2);

    return battery_info_full;
}

SMBIOS_DEFINE_GET_INFO(SMBIOS_get_battery_info, BatteryInfo, SMBIOS_Struct_BatteryRaw, 22)
