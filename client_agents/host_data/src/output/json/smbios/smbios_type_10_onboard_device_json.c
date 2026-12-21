#include "smbios_json_convert_functions.h"
#include "../../../hardware/smbios/smbios_string.h"


static void JSON_add_OnboardDeviceInfo_default(JSONWriter* json_writer, const OnboardDeviceInfo* info)
{
    const OnboardDeviceInfoDefault* ptr = &info->basic;

    JSON_ADD_KEYWORD_INT(json_writer, "device_count", ptr->device_count);
}


static void JSON_add_OnboardDeviceInfo_detailed(JSONWriter* json_writer, const OnboardDeviceInfo* info)
{
    const OnboardDeviceInfoDetailed* ptr = &info->detailed;




    SMBiosStringArea area = {ptr->string_data, ptr->string_length};
    JSON_ADD_KEYWORD_LIST(json_writer, "devices",
        for (int32_t i = 0; i < ptr->device_count && ptr->devices != NULL; i++)
        {
            JSON_ADD_DICTIONARY(json_writer,
                JSON_ADD_KEYWORD_INT(json_writer, "device_type", ptr->devices[i * 2] & 0x7F);
                JSON_ADD_KEYWORD_INT(json_writer, "enabled", (ptr->devices[i * 2] >> 7) & 1);
                JSON_ADD_KEYWORD_STRING(json_writer, "description", SMBIOS_get_string_by_index(&area, ptr->devices[i * 2 + 1]));
            );
        }
    );
}


static void JSON_add_OnboardDeviceInfo_full(JSONWriter* json_writer, const OnboardDeviceInfo* info)
{
    const OnboardDeviceInfoFull* ptr = &info->full;

    JSON_ADD_KEYWORD_INT(json_writer, "handle", ptr->handle);
}


static void JSON_add_OnboardDeviceInfo_entry(JSONWriter* json_writer, const OnboardDeviceInfo* info)
{
    JSON_ADD_DICTIONARY(json_writer,
        JSON_ADD_KEYWORD_DICTIONARY(json_writer, "default",
            JSON_add_OnboardDeviceInfo_default(json_writer, info);
        );

        if (info->has_detailed_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "detailed",
                JSON_add_OnboardDeviceInfo_detailed(json_writer, info);
            );
        }

        if (info->has_full_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "full",
                JSON_add_OnboardDeviceInfo_full(json_writer, info);
            );
        }
    );
}


void SMBIOS_JSON_add_OnboardDeviceInfo(JSONWriter* json_writer, const OnboardDeviceInfo* infos, size_t count)
{
    if (json_writer == NULL || (infos == NULL && count > 0))
        return;

    JSON_ADD_KEYWORD_LIST(json_writer, "legacy_onboard_devices",
        for (size_t i = 0; i < count; i++)
        {
            JSON_add_OnboardDeviceInfo_entry(json_writer, &infos[i]);
        }
    );
}
