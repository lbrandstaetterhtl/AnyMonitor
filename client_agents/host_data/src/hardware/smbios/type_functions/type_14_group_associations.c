#include "../type_structs/type_14_group_associations_struct.h"

#include "../smbios_string.h"
#include "../smbios_types.h"

#include "../../../shared/makros.h"



GroupAssociationsInfoDefault SMBIOS_PARSE_TYPE_14_DEFAULT(
    SMBiosData* bios_data,
    SMBIOS_Struct_GroupAssociationsRaw* group_associations_info_raw,
    SMBiosStringArea* string_area
)
{
    GroupAssociationsInfoDefault group_associations_info_default = {0};

    (void)bios_data;

    group_associations_info_default.group_name = SMBIOS_GET_STRING(string_area, group_associations_info_raw, SMBIOS_Struct_GroupAssociationsRaw, group_name);

    return group_associations_info_default;
}


GroupAssociationsInfoDetailed SMBIOS_PARSE_TYPE_14_DETAILED(
    SMBiosData* bios_data,
    SMBIOS_Struct_GroupAssociationsRaw* group_associations_info_raw,
    SMBiosStringArea* string_area
)
{
    GroupAssociationsInfoDetailed group_associations_info_detailed = {0};

    (void)bios_data;
    (void)string_area;

    group_associations_info_detailed.formatted_length = group_associations_info_raw->header.length;

    return group_associations_info_detailed;
}


GroupAssociationsInfoFull SMBIOS_PARSE_TYPE_14_FULL(
    SMBiosData* bios_data,
    SMBIOS_Struct_GroupAssociationsRaw* group_associations_info_raw,
    SMBiosStringArea* string_area
)
{
    GroupAssociationsInfoFull group_associations_info_full = {0};

    (void)string_area;

    group_associations_info_full.handle = group_associations_info_raw->header.handle;
    group_associations_info_full.item_count = (group_associations_info_raw->header.length - 5) / 3;
    group_associations_info_full.items = (group_associations_info_full.item_count > 0) ? bios_data->table_data + bios_data->read_pos + 5 : NULL;

    return group_associations_info_full;
}

SMBIOS_DEFINE_GET_INFO(SMBIOS_get_group_associations_info, GroupAssociationsInfo, SMBIOS_Struct_GroupAssociationsRaw, 14)
