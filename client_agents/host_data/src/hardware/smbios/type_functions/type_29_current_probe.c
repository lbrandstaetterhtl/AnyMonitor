#include "../type_structs/type_29_current_probe_struct.h"

#include "../smbios_string.h"
#include "../smbios_types.h"

#include "../../../shared/makros.h"



CurrentProbeInfoDefault SMBIOS_PARSE_TYPE_29_DEFAULT(
    SMBiosData* bios_data,
    SMBIOS_Struct_CurrentProbeRaw* current_probe_info_raw,
    SMBiosStringArea* string_area
)
{
    CurrentProbeInfoDefault current_probe_info_default = {0};

    (void)bios_data;

    current_probe_info_default.description = SMBIOS_GET_STRING(string_area, current_probe_info_raw, SMBIOS_Struct_CurrentProbeRaw, description);
    current_probe_info_default.nominal_value_ma = SMBIOS_GET_FIELD_WITH_UNKNOWN(current_probe_info_raw, SMBIOS_Struct_CurrentProbeRaw, nominal_value_ma, int32_t, 0x8000);
    current_probe_info_default.location = (current_probe_info_raw->header.length < offsetof(SMBIOS_Struct_CurrentProbeRaw, location_and_status) + sizeof(current_probe_info_raw->location_and_status)) ? -2 : (int32_t)((current_probe_info_raw->location_and_status >> 0) & 31);
    current_probe_info_default.status = (current_probe_info_raw->header.length < offsetof(SMBIOS_Struct_CurrentProbeRaw, location_and_status) + sizeof(current_probe_info_raw->location_and_status)) ? -2 : (int32_t)((current_probe_info_raw->location_and_status >> 5) & 7);

    return current_probe_info_default;
}


CurrentProbeInfoDetailed SMBIOS_PARSE_TYPE_29_DETAILED(
    SMBiosData* bios_data,
    SMBIOS_Struct_CurrentProbeRaw* current_probe_info_raw,
    SMBiosStringArea* string_area
)
{
    CurrentProbeInfoDetailed current_probe_info_detailed = {0};

    (void)bios_data;
    (void)string_area;

    current_probe_info_detailed.maximum_value_ma = SMBIOS_GET_FIELD_WITH_UNKNOWN(current_probe_info_raw, SMBIOS_Struct_CurrentProbeRaw, maximum_value_ma, int32_t, 0x8000);
    current_probe_info_detailed.minimum_value_ma = SMBIOS_GET_FIELD_WITH_UNKNOWN(current_probe_info_raw, SMBIOS_Struct_CurrentProbeRaw, minimum_value_ma, int32_t, 0x8000);
    current_probe_info_detailed.resolution_tenth_ma = SMBIOS_GET_FIELD_WITH_UNKNOWN(current_probe_info_raw, SMBIOS_Struct_CurrentProbeRaw, resolution_tenth_ma, int32_t, 0x8000);
    current_probe_info_detailed.tolerance_ma = SMBIOS_GET_FIELD_WITH_UNKNOWN(current_probe_info_raw, SMBIOS_Struct_CurrentProbeRaw, tolerance_ma, int32_t, 0x8000);

    return current_probe_info_detailed;
}


CurrentProbeInfoFull SMBIOS_PARSE_TYPE_29_FULL(
    SMBiosData* bios_data,
    SMBIOS_Struct_CurrentProbeRaw* current_probe_info_raw,
    SMBiosStringArea* string_area
)
{
    CurrentProbeInfoFull current_probe_info_full = {0};

    (void)bios_data;
    (void)string_area;

    current_probe_info_full.handle = current_probe_info_raw->header.handle;
    current_probe_info_full.location_and_status = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(current_probe_info_raw, SMBIOS_Struct_CurrentProbeRaw, location_and_status, int32_t, -2);
    current_probe_info_full.accuracy_hundredth_percent = SMBIOS_GET_FIELD_WITH_UNKNOWN(current_probe_info_raw, SMBIOS_Struct_CurrentProbeRaw, accuracy_hundredth_percent, int32_t, 0x8000);
    current_probe_info_full.oem_defined = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(current_probe_info_raw, SMBIOS_Struct_CurrentProbeRaw, oem_defined, int64_t, -2);

    return current_probe_info_full;
}

SMBIOS_DEFINE_GET_INFO(SMBIOS_get_current_probe_info, CurrentProbeInfo, SMBIOS_Struct_CurrentProbeRaw, 29)
