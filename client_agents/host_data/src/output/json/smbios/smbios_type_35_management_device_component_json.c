#include "smbios_json_convert_functions.h"


static void JSON_add_ManagementDeviceComponentInfo_default(JSONWriter* json_writer, const ManagementDeviceComponentInfo* info)
{
    const ManagementDeviceComponentInfoDefault* ptr = &info->basic;

    JSON_ADD_KEYWORD_STRING(json_writer, "description", ptr->description);
    JSON_ADD_KEYWORD_INT(json_writer, "management_device_handle", ptr->management_device_handle);
}


static void JSON_add_ManagementDeviceComponentInfo_detailed(JSONWriter* json_writer, const ManagementDeviceComponentInfo* info)
{
    const ManagementDeviceComponentInfoDetailed* ptr = &info->detailed;

    JSON_ADD_KEYWORD_INT(json_writer, "component_handle", ptr->component_handle);
    JSON_ADD_KEYWORD_INT(json_writer, "threshold_handle", ptr->threshold_handle);
}


static void JSON_add_ManagementDeviceComponentInfo_full(JSONWriter* json_writer, const ManagementDeviceComponentInfo* info)
{
    const ManagementDeviceComponentInfoFull* ptr = &info->full;

    JSON_ADD_KEYWORD_INT(json_writer, "handle", ptr->handle);
}


static void JSON_add_ManagementDeviceComponentInfo_entry(JSONWriter* json_writer, const ManagementDeviceComponentInfo* info)
{
    JSON_ADD_DICTIONARY(json_writer,
        JSON_ADD_KEYWORD_DICTIONARY(json_writer, "default",
            JSON_add_ManagementDeviceComponentInfo_default(json_writer, info);
        );

        if (info->has_detailed_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "detailed",
                JSON_add_ManagementDeviceComponentInfo_detailed(json_writer, info);
            );
        }

        if (info->has_full_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "full",
                JSON_add_ManagementDeviceComponentInfo_full(json_writer, info);
            );
        }
    );
}


void SMBIOS_JSON_add_ManagementDeviceComponentInfo(JSONWriter* json_writer, const ManagementDeviceComponentInfo* infos, size_t count)
{
    if (json_writer == NULL || (infos == NULL && count > 0))
        return;

    JSON_ADD_KEYWORD_LIST(json_writer, "management_device_components",
        for (size_t i = 0; i < count; i++)
        {
            JSON_add_ManagementDeviceComponentInfo_entry(json_writer, &infos[i]);
        }
    );
}
