#include "../type_structs/type_28_temperature_probe_struct.h"

#include "../smbios_string.h"
#include "../smbios_types.h"

#include "../../../shared/makros.h"



TemperatureProbeInfoDefault SMBIOS_PARSE_TYPE_28_DEFAULT(
    SMBiosData* bios_data,
    SMBIOS_Struct_TemperatureProbeRaw* temperature_probe_info_raw,
    SMBiosStringArea* string_area
)
{
    TemperatureProbeInfoDefault temperature_probe_info_default = {0};

    (void)bios_data;

    temperature_probe_info_default.description = SMBIOS_GET_STRING(string_area, temperature_probe_info_raw, SMBIOS_Struct_TemperatureProbeRaw, description);
    temperature_probe_info_default.nominal_value_tenth_c_raw = SMBIOS_GET_FIELD_WITH_UNKNOWN(temperature_probe_info_raw, SMBIOS_Struct_TemperatureProbeRaw, nominal_value_tenth_c_raw, int32_t, 0x8000);
    temperature_probe_info_default.location = (temperature_probe_info_raw->header.length < offsetof(SMBIOS_Struct_TemperatureProbeRaw, location_and_status) + sizeof(temperature_probe_info_raw->location_and_status)) ? -2 : (int32_t)((temperature_probe_info_raw->location_and_status >> 0) & 31);
    temperature_probe_info_default.status = (temperature_probe_info_raw->header.length < offsetof(SMBIOS_Struct_TemperatureProbeRaw, location_and_status) + sizeof(temperature_probe_info_raw->location_and_status)) ? -2 : (int32_t)((temperature_probe_info_raw->location_and_status >> 5) & 7);

    return temperature_probe_info_default;
}


TemperatureProbeInfoDetailed SMBIOS_PARSE_TYPE_28_DETAILED(
    SMBiosData* bios_data,
    SMBIOS_Struct_TemperatureProbeRaw* temperature_probe_info_raw,
    SMBiosStringArea* string_area
)
{
    TemperatureProbeInfoDetailed temperature_probe_info_detailed = {0};

    (void)bios_data;
    (void)string_area;

    temperature_probe_info_detailed.maximum_value_tenth_c_raw = SMBIOS_GET_FIELD_WITH_UNKNOWN(temperature_probe_info_raw, SMBIOS_Struct_TemperatureProbeRaw, maximum_value_tenth_c_raw, int32_t, 0x8000);
    temperature_probe_info_detailed.minimum_value_tenth_c_raw = SMBIOS_GET_FIELD_WITH_UNKNOWN(temperature_probe_info_raw, SMBIOS_Struct_TemperatureProbeRaw, minimum_value_tenth_c_raw, int32_t, 0x8000);
    temperature_probe_info_detailed.resolution_millidegree_c = SMBIOS_GET_FIELD_WITH_UNKNOWN(temperature_probe_info_raw, SMBIOS_Struct_TemperatureProbeRaw, resolution_millidegree_c, int32_t, 0x8000);
    temperature_probe_info_detailed.tolerance_tenth_c_raw = SMBIOS_GET_FIELD_WITH_UNKNOWN(temperature_probe_info_raw, SMBIOS_Struct_TemperatureProbeRaw, tolerance_tenth_c_raw, int32_t, 0x8000);

    return temperature_probe_info_detailed;
}


TemperatureProbeInfoFull SMBIOS_PARSE_TYPE_28_FULL(
    SMBiosData* bios_data,
    SMBIOS_Struct_TemperatureProbeRaw* temperature_probe_info_raw,
    SMBiosStringArea* string_area
)
{
    TemperatureProbeInfoFull temperature_probe_info_full = {0};

    (void)bios_data;
    (void)string_area;

    temperature_probe_info_full.handle = temperature_probe_info_raw->header.handle;
    temperature_probe_info_full.location_and_status = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(temperature_probe_info_raw, SMBIOS_Struct_TemperatureProbeRaw, location_and_status, int32_t, -2);
    temperature_probe_info_full.accuracy_hundredth_percent = SMBIOS_GET_FIELD_WITH_UNKNOWN(temperature_probe_info_raw, SMBIOS_Struct_TemperatureProbeRaw, accuracy_hundredth_percent, int32_t, 0x8000);
    temperature_probe_info_full.oem_defined = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(temperature_probe_info_raw, SMBIOS_Struct_TemperatureProbeRaw, oem_defined, int64_t, -2);

    return temperature_probe_info_full;
}

SMBIOS_DEFINE_GET_INFO(SMBIOS_get_temperature_probe_info, TemperatureProbeInfo, SMBIOS_Struct_TemperatureProbeRaw, 28)
