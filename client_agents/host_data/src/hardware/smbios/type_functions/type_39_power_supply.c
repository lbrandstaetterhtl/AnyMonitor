#include "../type_structs/type_39_power_supply_struct.h"

#include "../smbios_string.h"
#include "../smbios_types.h"

#include "../../../shared/makros.h"



PowerSupplyInfoDefault SMBIOS_PARSE_TYPE_39_DEFAULT(
    SMBiosData* bios_data,
    SMBIOS_Struct_PowerSupplyRaw* power_supply_info_raw,
    SMBiosStringArea* string_area
)
{
    PowerSupplyInfoDefault power_supply_info_default = {0};

    (void)bios_data;

    power_supply_info_default.location = SMBIOS_GET_STRING(string_area, power_supply_info_raw, SMBIOS_Struct_PowerSupplyRaw, location);
    power_supply_info_default.device_name = SMBIOS_GET_STRING(string_area, power_supply_info_raw, SMBIOS_Struct_PowerSupplyRaw, device_name);
    power_supply_info_default.manufacturer = SMBIOS_GET_STRING(string_area, power_supply_info_raw, SMBIOS_Struct_PowerSupplyRaw, manufacturer);
    power_supply_info_default.model_part_number = SMBIOS_GET_STRING(string_area, power_supply_info_raw, SMBIOS_Struct_PowerSupplyRaw, model_part_number);
    power_supply_info_default.max_power_capacity_w = SMBIOS_GET_FIELD_WITH_UNKNOWN(power_supply_info_raw, SMBIOS_Struct_PowerSupplyRaw, max_power_capacity_w, int32_t, 0x8000);
    power_supply_info_default.present = (power_supply_info_raw->header.length < offsetof(SMBIOS_Struct_PowerSupplyRaw, power_supply_characteristics) + sizeof(power_supply_info_raw->power_supply_characteristics)) ? -2 : (int32_t)((power_supply_info_raw->power_supply_characteristics >> 1) & 1);
    power_supply_info_default.status = (power_supply_info_raw->header.length < offsetof(SMBIOS_Struct_PowerSupplyRaw, power_supply_characteristics) + sizeof(power_supply_info_raw->power_supply_characteristics)) ? -2 : (int32_t)((power_supply_info_raw->power_supply_characteristics >> 7) & 7);

    return power_supply_info_default;
}


PowerSupplyInfoDetailed SMBIOS_PARSE_TYPE_39_DETAILED(
    SMBiosData* bios_data,
    SMBIOS_Struct_PowerSupplyRaw* power_supply_info_raw,
    SMBiosStringArea* string_area
)
{
    PowerSupplyInfoDetailed power_supply_info_detailed = {0};

    (void)bios_data;

    power_supply_info_detailed.power_unit_group = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(power_supply_info_raw, SMBIOS_Struct_PowerSupplyRaw, power_unit_group, int32_t, -2);
    power_supply_info_detailed.serial_number = SMBIOS_GET_STRING(string_area, power_supply_info_raw, SMBIOS_Struct_PowerSupplyRaw, serial_number);
    power_supply_info_detailed.asset_tag = SMBIOS_GET_STRING(string_area, power_supply_info_raw, SMBIOS_Struct_PowerSupplyRaw, asset_tag);
    power_supply_info_detailed.revision_level = SMBIOS_GET_STRING(string_area, power_supply_info_raw, SMBIOS_Struct_PowerSupplyRaw, revision_level);
    power_supply_info_detailed.hot_replaceable = (power_supply_info_raw->header.length < offsetof(SMBIOS_Struct_PowerSupplyRaw, power_supply_characteristics) + sizeof(power_supply_info_raw->power_supply_characteristics)) ? -2 : (int32_t)((power_supply_info_raw->power_supply_characteristics >> 0) & 1);
    power_supply_info_detailed.unplugged = (power_supply_info_raw->header.length < offsetof(SMBIOS_Struct_PowerSupplyRaw, power_supply_characteristics) + sizeof(power_supply_info_raw->power_supply_characteristics)) ? -2 : (int32_t)((power_supply_info_raw->power_supply_characteristics >> 2) & 1);
    power_supply_info_detailed.input_voltage_range_switch = (power_supply_info_raw->header.length < offsetof(SMBIOS_Struct_PowerSupplyRaw, power_supply_characteristics) + sizeof(power_supply_info_raw->power_supply_characteristics)) ? -2 : (int32_t)((power_supply_info_raw->power_supply_characteristics >> 3) & 15);
    power_supply_info_detailed.power_supply_type = (power_supply_info_raw->header.length < offsetof(SMBIOS_Struct_PowerSupplyRaw, power_supply_characteristics) + sizeof(power_supply_info_raw->power_supply_characteristics)) ? -2 : (int32_t)((power_supply_info_raw->power_supply_characteristics >> 10) & 15);

    return power_supply_info_detailed;
}


PowerSupplyInfoFull SMBIOS_PARSE_TYPE_39_FULL(
    SMBiosData* bios_data,
    SMBIOS_Struct_PowerSupplyRaw* power_supply_info_raw,
    SMBiosStringArea* string_area
)
{
    PowerSupplyInfoFull power_supply_info_full = {0};

    (void)bios_data;
    (void)string_area;

    power_supply_info_full.handle = power_supply_info_raw->header.handle;
    power_supply_info_full.power_supply_characteristics = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(power_supply_info_raw, SMBIOS_Struct_PowerSupplyRaw, power_supply_characteristics, int32_t, -2);
    power_supply_info_full.input_voltage_probe_handle = SMBIOS_GET_FIELD_WITH_UNKNOWN(power_supply_info_raw, SMBIOS_Struct_PowerSupplyRaw, input_voltage_probe_handle, int32_t, 65535);
    power_supply_info_full.cooling_device_handle = SMBIOS_GET_FIELD_WITH_UNKNOWN(power_supply_info_raw, SMBIOS_Struct_PowerSupplyRaw, cooling_device_handle, int32_t, 65535);
    power_supply_info_full.input_current_probe_handle = SMBIOS_GET_FIELD_WITH_UNKNOWN(power_supply_info_raw, SMBIOS_Struct_PowerSupplyRaw, input_current_probe_handle, int32_t, 65535);

    return power_supply_info_full;
}

SMBIOS_DEFINE_GET_INFO(SMBIOS_get_power_supply_info, PowerSupplyInfo, SMBIOS_Struct_PowerSupplyRaw, 39)
