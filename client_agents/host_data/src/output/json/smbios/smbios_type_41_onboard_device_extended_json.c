#include "smbios_json_convert_functions.h"


static void JSON_add_OnboardDeviceExtendedInfo_default(JSONWriter* json_writer, const OnboardDeviceExtendedInfo* info)
{
    const OnboardDeviceExtendedInfoDefault* ptr = &info->basic;

    JSON_ADD_KEYWORD_STRING(json_writer, "reference_designation", ptr->reference_designation);
    JSON_ADD_KEYWORD_INT(json_writer, "device_type", ptr->device_type);
    JSON_ADD_KEYWORD_INT(json_writer, "enabled", ptr->enabled);
}


static void JSON_add_OnboardDeviceExtendedInfo_detailed(JSONWriter* json_writer, const OnboardDeviceExtendedInfo* info)
{
    const OnboardDeviceExtendedInfoDetailed* ptr = &info->detailed;

    JSON_ADD_KEYWORD_INT(json_writer, "device_type_instance", ptr->device_type_instance);
    JSON_ADD_KEYWORD_INT(json_writer, "segment_group", ptr->segment_group);
    JSON_ADD_KEYWORD_INT(json_writer, "bus_number", ptr->bus_number);
}


static void JSON_add_OnboardDeviceExtendedInfo_full(JSONWriter* json_writer, const OnboardDeviceExtendedInfo* info)
{
    const OnboardDeviceExtendedInfoFull* ptr = &info->full;

    JSON_ADD_KEYWORD_INT(json_writer, "handle", ptr->handle);
    JSON_ADD_KEYWORD_INT(json_writer, "device_type_raw", ptr->device_type_raw);
    JSON_ADD_KEYWORD_INT(json_writer, "device_function_raw", ptr->device_function_raw);
}


static void JSON_add_OnboardDeviceExtendedInfo_entry(JSONWriter* json_writer, const OnboardDeviceExtendedInfo* info)
{
    JSON_ADD_DICTIONARY(json_writer,
        JSON_ADD_KEYWORD_DICTIONARY(json_writer, "default",
            JSON_add_OnboardDeviceExtendedInfo_default(json_writer, info);
        );

        if (info->has_detailed_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "detailed",
                JSON_add_OnboardDeviceExtendedInfo_detailed(json_writer, info);
            );
        }

        if (info->has_full_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "full",
                JSON_add_OnboardDeviceExtendedInfo_full(json_writer, info);
            );
        }
    );
}


void SMBIOS_JSON_add_OnboardDeviceExtendedInfo(JSONWriter* json_writer, const OnboardDeviceExtendedInfo* infos, size_t count)
{
    if (json_writer == NULL || (infos == NULL && count > 0))
        return;

    JSON_ADD_KEYWORD_LIST(json_writer, "onboard_devices",
        for (size_t i = 0; i < count; i++)
        {
            JSON_add_OnboardDeviceExtendedInfo_entry(json_writer, &infos[i]);
        }
    );
}
