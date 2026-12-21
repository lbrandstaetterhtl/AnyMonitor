#include "../type_structs/type_46_string_property_struct.h"

#include "../smbios_string.h"
#include "../smbios_types.h"

#include "../../../shared/makros.h"



StringPropertyInfoDefault SMBIOS_PARSE_TYPE_46_DEFAULT(
    SMBiosData* bios_data,
    SMBIOS_Struct_StringPropertyRaw* string_property_info_raw,
    SMBiosStringArea* string_area
)
{
    StringPropertyInfoDefault string_property_info_default = {0};

    (void)bios_data;

    string_property_info_default.property_id = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(string_property_info_raw, SMBIOS_Struct_StringPropertyRaw, property_id, int32_t, -2);
    string_property_info_default.property_value = SMBIOS_GET_STRING(string_area, string_property_info_raw, SMBIOS_Struct_StringPropertyRaw, property_value);

    return string_property_info_default;
}


StringPropertyInfoDetailed SMBIOS_PARSE_TYPE_46_DETAILED(
    SMBiosData* bios_data,
    SMBIOS_Struct_StringPropertyRaw* string_property_info_raw,
    SMBiosStringArea* string_area
)
{
    StringPropertyInfoDetailed string_property_info_detailed = {0};

    (void)bios_data;
    (void)string_area;

    string_property_info_detailed.parent_handle = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(string_property_info_raw, SMBIOS_Struct_StringPropertyRaw, parent_handle, int32_t, -2);

    return string_property_info_detailed;
}


StringPropertyInfoFull SMBIOS_PARSE_TYPE_46_FULL(
    SMBiosData* bios_data,
    SMBIOS_Struct_StringPropertyRaw* string_property_info_raw,
    SMBiosStringArea* string_area
)
{
    StringPropertyInfoFull string_property_info_full = {0};

    (void)bios_data;
    (void)string_area;

    string_property_info_full.handle = string_property_info_raw->header.handle;

    return string_property_info_full;
}

SMBIOS_DEFINE_GET_INFO(SMBIOS_get_string_property_info, StringPropertyInfo, SMBIOS_Struct_StringPropertyRaw, 46)
