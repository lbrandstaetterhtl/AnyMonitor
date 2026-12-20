#include "smbios_json_convert_functions.h"

static void JSON_add_TPMInfo_default(JSONWriter* json_writer, const TPMInfo* info)
{
    const TPMInfoDefault* ptr = &info->basic;

    JSON_ADD_KEYWORD_STRING(json_writer, "vendor_id", ptr->vendor_id[0] ? ptr->vendor_id : NULL);
    JSON_ADD_KEYWORD_INT(json_writer, "major_spec_version", ptr->major_spec_version);
    JSON_ADD_KEYWORD_INT(json_writer, "minor_spec_version", ptr->minor_spec_version);
    JSON_ADD_KEYWORD_STRING(json_writer, "description", ptr->description);
}


static void JSON_add_TPMInfo_detailed(JSONWriter* json_writer, const TPMInfo* info)
{
    const TPMInfoDetailed* ptr = &info->detailed;

    JSON_ADD_KEYWORD_INT(json_writer, "firmware_version_1", ptr->firmware_version_1);
    JSON_ADD_KEYWORD_INT(json_writer, "firmware_version_2", ptr->firmware_version_2);
    JSON_ADD_KEYWORD_INT(json_writer, "configurable_via_firmware_update", ptr->configurable_via_firmware_update);
    JSON_ADD_KEYWORD_INT(json_writer, "configurable_via_platform_software", ptr->configurable_via_platform_software);
    JSON_ADD_KEYWORD_INT(json_writer, "configurable_via_oem", ptr->configurable_via_oem);
}


static void JSON_add_TPMInfo_full(JSONWriter* json_writer, const TPMInfo* info)
{
    const TPMInfoFull* ptr = &info->full;

    JSON_ADD_KEYWORD_INT(json_writer, "handle", ptr->handle);
    JSON_ADD_KEYWORD_STRING(json_writer, "characteristics", ptr->characteristics[0] ? ptr->characteristics : NULL);
    JSON_ADD_KEYWORD_INT(json_writer, "oem_defined", ptr->oem_defined);
}


static void JSON_add_TPMInfo_entry(JSONWriter* json_writer, const TPMInfo* info)
{
    JSON_ADD_DICTIONARY(json_writer,
        JSON_ADD_KEYWORD_DICTIONARY(json_writer, "default",
            JSON_add_TPMInfo_default(json_writer, info);
        );

        if (info->has_detailed_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "detailed",
                JSON_add_TPMInfo_detailed(json_writer, info);
            );
        }

        if (info->has_full_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "full",
                JSON_add_TPMInfo_full(json_writer, info);
            );
        }
    );
}


void SMBIOS_JSON_add_TPMInfo(JSONWriter* json_writer, const TPMInfo* infos, size_t count)
{
    if (json_writer == NULL || (infos == NULL && count > 0))
        return;

    JSON_ADD_KEYWORD_LIST(json_writer, "tpm_devices",
        for (size_t i = 0; i < count; i++)
        {
            JSON_add_TPMInfo_entry(json_writer, &infos[i]);
        }
    );
}
