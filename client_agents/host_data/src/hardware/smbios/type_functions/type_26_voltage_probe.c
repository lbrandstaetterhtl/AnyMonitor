#include "../type_structs/type_26_voltage_probe_struct.h"

#include "../smbios_string.h"
#include "../smbios_types.h"

#include "../../../shared/makros.h"



VoltageProbeInfoDefault SMBIOS_PARSE_TYPE_26_DEFAULT(
    SMBiosData* bios_data,
    SMBIOS_Struct_VoltageProbeRaw* voltage_probe_info_raw,
    SMBiosStringArea* string_area
)
{
    VoltageProbeInfoDefault voltage_probe_info_default = {0};

    (void)bios_data;

    voltage_probe_info_default.description = SMBIOS_GET_STRING(string_area, voltage_probe_info_raw, SMBIOS_Struct_VoltageProbeRaw, description);
    voltage_probe_info_default.nominal_value_mv = SMBIOS_GET_FIELD_WITH_UNKNOWN(voltage_probe_info_raw, SMBIOS_Struct_VoltageProbeRaw, nominal_value_mv, int32_t, 0x8000);
    voltage_probe_info_default.location = (voltage_probe_info_raw->header.length < offsetof(SMBIOS_Struct_VoltageProbeRaw, location_and_status) + sizeof(voltage_probe_info_raw->location_and_status)) ? -2 : (int32_t)((voltage_probe_info_raw->location_and_status >> 0) & 31);
    voltage_probe_info_default.status = (voltage_probe_info_raw->header.length < offsetof(SMBIOS_Struct_VoltageProbeRaw, location_and_status) + sizeof(voltage_probe_info_raw->location_and_status)) ? -2 : (int32_t)((voltage_probe_info_raw->location_and_status >> 5) & 7);

    return voltage_probe_info_default;
}


VoltageProbeInfoDetailed SMBIOS_PARSE_TYPE_26_DETAILED(
    SMBiosData* bios_data,
    SMBIOS_Struct_VoltageProbeRaw* voltage_probe_info_raw,
    SMBiosStringArea* string_area
)
{
    VoltageProbeInfoDetailed voltage_probe_info_detailed = {0};

    (void)bios_data;
    (void)string_area;

    voltage_probe_info_detailed.maximum_value_mv = SMBIOS_GET_FIELD_WITH_UNKNOWN(voltage_probe_info_raw, SMBIOS_Struct_VoltageProbeRaw, maximum_value_mv, int32_t, 0x8000);
    voltage_probe_info_detailed.minimum_value_mv = SMBIOS_GET_FIELD_WITH_UNKNOWN(voltage_probe_info_raw, SMBIOS_Struct_VoltageProbeRaw, minimum_value_mv, int32_t, 0x8000);
    voltage_probe_info_detailed.resolution_tenth_mv = SMBIOS_GET_FIELD_WITH_UNKNOWN(voltage_probe_info_raw, SMBIOS_Struct_VoltageProbeRaw, resolution_tenth_mv, int32_t, 0x8000);
    voltage_probe_info_detailed.tolerance_mv = SMBIOS_GET_FIELD_WITH_UNKNOWN(voltage_probe_info_raw, SMBIOS_Struct_VoltageProbeRaw, tolerance_mv, int32_t, 0x8000);

    return voltage_probe_info_detailed;
}


VoltageProbeInfoFull SMBIOS_PARSE_TYPE_26_FULL(
    SMBiosData* bios_data,
    SMBIOS_Struct_VoltageProbeRaw* voltage_probe_info_raw,
    SMBiosStringArea* string_area
)
{
    VoltageProbeInfoFull voltage_probe_info_full = {0};

    (void)bios_data;
    (void)string_area;

    voltage_probe_info_full.handle = voltage_probe_info_raw->header.handle;
    voltage_probe_info_full.location_and_status = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(voltage_probe_info_raw, SMBIOS_Struct_VoltageProbeRaw, location_and_status, int32_t, -2);
    voltage_probe_info_full.accuracy_hundredth_percent = SMBIOS_GET_FIELD_WITH_UNKNOWN(voltage_probe_info_raw, SMBIOS_Struct_VoltageProbeRaw, accuracy_hundredth_percent, int32_t, 0x8000);
    voltage_probe_info_full.oem_defined = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(voltage_probe_info_raw, SMBIOS_Struct_VoltageProbeRaw, oem_defined, int64_t, -2);

    return voltage_probe_info_full;
}

SMBIOS_DEFINE_GET_INFO(SMBIOS_get_voltage_probe_info, VoltageProbeInfo, SMBIOS_Struct_VoltageProbeRaw, 26)
