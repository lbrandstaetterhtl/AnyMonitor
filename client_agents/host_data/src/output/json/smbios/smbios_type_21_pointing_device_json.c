#include "smbios_json_convert_functions.h"


static void JSON_add_PointingDeviceInfo_default(JSONWriter* json_writer, const PointingDeviceInfo* info)
{
    const PointingDeviceInfoDefault* ptr = &info->basic;

    JSON_ADD_KEYWORD_INT(json_writer, "device_type", ptr->device_type);
    JSON_ADD_KEYWORD_INT(json_writer, "number_of_buttons", ptr->number_of_buttons);
}


static void JSON_add_PointingDeviceInfo_detailed(JSONWriter* json_writer, const PointingDeviceInfo* info)
{
    const PointingDeviceInfoDetailed* ptr = &info->detailed;

    JSON_ADD_KEYWORD_INT(json_writer, "interface_type", ptr->interface_type);
}


static void JSON_add_PointingDeviceInfo_full(JSONWriter* json_writer, const PointingDeviceInfo* info)
{
    const PointingDeviceInfoFull* ptr = &info->full;

    JSON_ADD_KEYWORD_INT(json_writer, "handle", ptr->handle);
}


static void JSON_add_PointingDeviceInfo_entry(JSONWriter* json_writer, const PointingDeviceInfo* info)
{
    JSON_ADD_DICTIONARY(json_writer,
        JSON_ADD_KEYWORD_DICTIONARY(json_writer, "default",
            JSON_add_PointingDeviceInfo_default(json_writer, info);
        );

        if (info->has_detailed_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "detailed",
                JSON_add_PointingDeviceInfo_detailed(json_writer, info);
            );
        }

        if (info->has_full_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "full",
                JSON_add_PointingDeviceInfo_full(json_writer, info);
            );
        }
    );
}


void SMBIOS_JSON_add_PointingDeviceInfo(JSONWriter* json_writer, const PointingDeviceInfo* infos, size_t count)
{
    if (json_writer == NULL || (infos == NULL && count > 0))
        return;

    JSON_ADD_KEYWORD_LIST(json_writer, "pointing_devices",
        for (size_t i = 0; i < count; i++)
        {
            JSON_add_PointingDeviceInfo_entry(json_writer, &infos[i]);
        }
    );
}
