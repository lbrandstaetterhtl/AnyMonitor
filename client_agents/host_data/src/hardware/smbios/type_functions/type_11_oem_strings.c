#include "../type_structs/type_11_oem_strings_struct.h"

#include "../smbios_string.h"
#include "../smbios_types.h"

#include "../../../shared/makros.h"



OEMStringsInfoDefault SMBIOS_PARSE_TYPE_11_DEFAULT(
    SMBiosData* bios_data,
    SMBIOS_Struct_OEMStringsRaw* oem_strings_info_raw,
    SMBiosStringArea* string_area
)
{
    OEMStringsInfoDefault oem_strings_info_default = {0};

    (void)bios_data;
    (void)string_area;

    oem_strings_info_default.string_count = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(oem_strings_info_raw, SMBIOS_Struct_OEMStringsRaw, string_count, int32_t, -2);

    return oem_strings_info_default;
}


OEMStringsInfoDetailed SMBIOS_PARSE_TYPE_11_DETAILED(
    SMBiosData* bios_data,
    SMBIOS_Struct_OEMStringsRaw* oem_strings_info_raw,
    SMBiosStringArea* string_area
)
{
    OEMStringsInfoDetailed oem_strings_info_detailed = {0};

    (void)bios_data;

    oem_strings_info_detailed.string_count = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(oem_strings_info_raw, SMBIOS_Struct_OEMStringsRaw, string_count, int32_t, -2);
    oem_strings_info_detailed.string_data = string_area->data;
    oem_strings_info_detailed.string_length = string_area->length;

    return oem_strings_info_detailed;
}


OEMStringsInfoFull SMBIOS_PARSE_TYPE_11_FULL(
    SMBiosData* bios_data,
    SMBIOS_Struct_OEMStringsRaw* oem_strings_info_raw,
    SMBiosStringArea* string_area
)
{
    OEMStringsInfoFull oem_strings_info_full = {0};

    (void)bios_data;
    (void)string_area;

    oem_strings_info_full.handle = oem_strings_info_raw->header.handle;

    return oem_strings_info_full;
}

SMBIOS_DEFINE_GET_INFO(SMBIOS_get_oem_strings_info, OEMStringsInfo, SMBIOS_Struct_OEMStringsRaw, 11)
