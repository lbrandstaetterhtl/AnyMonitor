#include "smbios_json_convert_functions.h"


static void JSON_add_ManagementDeviceInfo_default(JSONWriter* json_writer, const ManagementDeviceInfo* info)
{
    const ManagementDeviceInfoDefault* ptr = &info->basic;

    JSON_ADD_KEYWORD_STRING(json_writer, "description", ptr->description);
    JSON_ADD_KEYWORD_INT(json_writer, "device_type", ptr->device_type);
}


static void JSON_add_ManagementDeviceInfo_detailed(JSONWriter* json_writer, const ManagementDeviceInfo* info)
{
    const ManagementDeviceInfoDetailed* ptr = &info->detailed;

    JSON_ADD_KEYWORD_INT(json_writer, "address", ptr->address);
    JSON_ADD_KEYWORD_INT(json_writer, "address_type", ptr->address_type);
}


static void JSON_add_ManagementDeviceInfo_full(JSONWriter* json_writer, const ManagementDeviceInfo* info)
{
    const ManagementDeviceInfoFull* ptr = &info->full;

    JSON_ADD_KEYWORD_INT(json_writer, "handle", ptr->handle);
}


static void JSON_add_ManagementDeviceInfo_entry(JSONWriter* json_writer, const ManagementDeviceInfo* info)
{
    JSON_ADD_DICTIONARY(json_writer,
        JSON_ADD_KEYWORD_DICTIONARY(json_writer, "default",
            JSON_add_ManagementDeviceInfo_default(json_writer, info);
        );

        if (info->has_detailed_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "detailed",
                JSON_add_ManagementDeviceInfo_detailed(json_writer, info);
            );
        }

        if (info->has_full_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "full",
                JSON_add_ManagementDeviceInfo_full(json_writer, info);
            );
        }
    );
}


void SMBIOS_JSON_add_ManagementDeviceInfo(JSONWriter* json_writer, const ManagementDeviceInfo* infos, size_t count)
{
    if (json_writer == NULL || (infos == NULL && count > 0))
        return;

    JSON_ADD_KEYWORD_LIST(json_writer, "management_devices",
        for (size_t i = 0; i < count; i++)
        {
            JSON_add_ManagementDeviceInfo_entry(json_writer, &infos[i]);
        }
    );
}
