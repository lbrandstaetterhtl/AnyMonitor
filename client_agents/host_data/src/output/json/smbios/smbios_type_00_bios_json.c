#include "smbios_json_convert_functions.h"

static void JSON_add_BIOSInfo_default(JSONWriter* json_writer, const BIOSInfo* info)
{
    const BIOSInfoDefault* ptr = &info->basic;

    JSON_ADD_KEYWORD_STRING(json_writer, "vendor", ptr->vendor);
    JSON_ADD_KEYWORD_STRING(json_writer, "bios_version", ptr->bios_version);
    JSON_ADD_KEYWORD_STRING(json_writer, "release_date", ptr->release_date);
    JSON_ADD_KEYWORD_INT(json_writer, "uefi_supported", ptr->uefi_supported);
}


static void JSON_add_BIOSInfo_detailed(JSONWriter* json_writer, const BIOSInfo* info)
{
    const BIOSInfoDetailed* ptr = &info->detailed;

    JSON_ADD_KEYWORD_INT(json_writer, "rom_size_bytes", ptr->rom_size_bytes);
    JSON_ADD_KEYWORD_INT(json_writer, "bios_major_release", ptr->bios_major_release);
    JSON_ADD_KEYWORD_INT(json_writer, "bios_minor_release", ptr->bios_minor_release);
    JSON_ADD_KEYWORD_INT(json_writer, "ec_major_release", ptr->ec_major_release);
    JSON_ADD_KEYWORD_INT(json_writer, "ec_minor_release", ptr->ec_minor_release);
    JSON_ADD_KEYWORD_INT(json_writer, "acpi_supported", ptr->acpi_supported);
    JSON_ADD_KEYWORD_INT(json_writer, "bios_upgradeable", ptr->bios_upgradeable);
    JSON_ADD_KEYWORD_INT(json_writer, "virtual_machine_indicated", ptr->virtual_machine_indicated);
}


static void JSON_add_BIOSInfo_full(JSONWriter* json_writer, const BIOSInfo* info)
{
    const BIOSInfoFull* ptr = &info->full;

    JSON_ADD_KEYWORD_INT(json_writer, "handle", ptr->handle);
    JSON_ADD_KEYWORD_INT(json_writer, "starting_address_segment", ptr->starting_address_segment);
    if (ptr->has_characteristics)
    {
        char hex[19];
        snprintf(hex, sizeof(hex), "0x%016" PRIx64, ptr->characteristics);
        JSON_ADD_KEYWORD_STRING(json_writer, "characteristics", hex);
    }
    else
    {
        JSON_ADD_KEYWORD_NULL(json_writer, "characteristics");
    }
    JSON_ADD_KEYWORD_INT(json_writer, "characteristics_extension_1", ptr->characteristics_extension_1);
    JSON_ADD_KEYWORD_INT(json_writer, "characteristics_extension_2", ptr->characteristics_extension_2);
    JSON_ADD_KEYWORD_INT(json_writer, "has_characteristics", ptr->has_characteristics);
}


void SMBIOS_JSON_add_BIOSInfo(JSONWriter* json_writer, const BIOSInfo* info)
{
    if (json_writer == NULL)
        return;
    if (info == NULL)
    {
        JSON_ADD_KEYWORD_NULL(json_writer, "bios");
        return;
    }

    JSON_ADD_KEYWORD_DICTIONARY(json_writer, "bios",
        JSON_ADD_KEYWORD_DICTIONARY(json_writer, "default",
            JSON_add_BIOSInfo_default(json_writer, info);
        );

        if (info->has_detailed_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "detailed",
                JSON_add_BIOSInfo_detailed(json_writer, info);
            );
        }

        if (info->has_full_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "full",
                JSON_add_BIOSInfo_full(json_writer, info);
            );
        }
    );
}
