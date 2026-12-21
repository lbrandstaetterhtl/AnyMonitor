#include "../type_structs/type_13_firmware_language_struct.h"

#include "../smbios_string.h"
#include "../smbios_types.h"

#include "../../../shared/makros.h"



FirmwareLanguageInfoDefault SMBIOS_PARSE_TYPE_13_DEFAULT(
    SMBiosData* bios_data,
    SMBIOS_Struct_FirmwareLanguageRaw* firmware_language_info_raw,
    SMBiosStringArea* string_area
)
{
    FirmwareLanguageInfoDefault firmware_language_info_default = {0};

    (void)bios_data;

    firmware_language_info_default.installable_languages = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(firmware_language_info_raw, SMBIOS_Struct_FirmwareLanguageRaw, installable_languages, int32_t, -2);
    firmware_language_info_default.current_language = SMBIOS_GET_STRING(string_area, firmware_language_info_raw, SMBIOS_Struct_FirmwareLanguageRaw, current_language);

    return firmware_language_info_default;
}


FirmwareLanguageInfoDetailed SMBIOS_PARSE_TYPE_13_DETAILED(
    SMBiosData* bios_data,
    SMBIOS_Struct_FirmwareLanguageRaw* firmware_language_info_raw,
    SMBiosStringArea* string_area
)
{
    FirmwareLanguageInfoDetailed firmware_language_info_detailed = {0};

    (void)bios_data;

    firmware_language_info_detailed.string_count = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(firmware_language_info_raw, SMBIOS_Struct_FirmwareLanguageRaw, installable_languages, int32_t, -2);
    firmware_language_info_detailed.string_data = string_area->data;
    firmware_language_info_detailed.string_length = string_area->length;

    return firmware_language_info_detailed;
}


FirmwareLanguageInfoFull SMBIOS_PARSE_TYPE_13_FULL(
    SMBiosData* bios_data,
    SMBIOS_Struct_FirmwareLanguageRaw* firmware_language_info_raw,
    SMBiosStringArea* string_area
)
{
    FirmwareLanguageInfoFull firmware_language_info_full = {0};

    (void)bios_data;
    (void)string_area;

    firmware_language_info_full.handle = firmware_language_info_raw->header.handle;
    firmware_language_info_full.flags = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(firmware_language_info_raw, SMBIOS_Struct_FirmwareLanguageRaw, flags, int32_t, -2);

    return firmware_language_info_full;
}

SMBIOS_DEFINE_GET_INFO(SMBIOS_get_firmware_language_info, FirmwareLanguageInfo, SMBIOS_Struct_FirmwareLanguageRaw, 13)
