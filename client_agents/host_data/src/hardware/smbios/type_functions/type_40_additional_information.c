#include "../type_structs/type_40_additional_information_struct.h"

#include "../smbios_string.h"
#include "../smbios_types.h"

#include "../../../shared/makros.h"



AdditionalInformationInfoDefault SMBIOS_PARSE_TYPE_40_DEFAULT(
    SMBiosData* bios_data,
    SMBIOS_Struct_AdditionalInformationRaw* additional_information_info_raw,
    SMBiosStringArea* string_area
)
{
    AdditionalInformationInfoDefault additional_information_info_default = {0};

    (void)bios_data;
    (void)string_area;

    additional_information_info_default.entry_count = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(additional_information_info_raw, SMBIOS_Struct_AdditionalInformationRaw, entry_count, int32_t, -2);

    return additional_information_info_default;
}


AdditionalInformationInfoDetailed SMBIOS_PARSE_TYPE_40_DETAILED(
    SMBiosData* bios_data,
    SMBIOS_Struct_AdditionalInformationRaw* additional_information_info_raw,
    SMBiosStringArea* string_area
)
{
    AdditionalInformationInfoDetailed additional_information_info_detailed = {0};


    additional_information_info_detailed.entry_count = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(additional_information_info_raw, SMBIOS_Struct_AdditionalInformationRaw, entry_count, int32_t, -2);
    additional_information_info_detailed.entries_length = additional_information_info_raw->header.length - 5;
    additional_information_info_detailed.string_data = string_area->data;
    additional_information_info_detailed.string_length = string_area->length;
    additional_information_info_detailed.entries = (additional_information_info_detailed.entry_count > 0) ? bios_data->table_data + bios_data->read_pos + 5 : NULL;

    return additional_information_info_detailed;
}


AdditionalInformationInfoFull SMBIOS_PARSE_TYPE_40_FULL(
    SMBiosData* bios_data,
    SMBIOS_Struct_AdditionalInformationRaw* additional_information_info_raw,
    SMBiosStringArea* string_area
)
{
    AdditionalInformationInfoFull additional_information_info_full = {0};

    (void)bios_data;
    (void)string_area;

    additional_information_info_full.handle = additional_information_info_raw->header.handle;

    return additional_information_info_full;
}

SMBIOS_DEFINE_GET_INFO(SMBIOS_get_additional_information_info, AdditionalInformationInfo, SMBIOS_Struct_AdditionalInformationRaw, 40)
