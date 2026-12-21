#include "smbios_json_convert_functions.h"


static void JSON_add_ManagementDeviceThresholdInfo_default(JSONWriter* json_writer, const ManagementDeviceThresholdInfo* info)
{
    const ManagementDeviceThresholdInfoDefault* ptr = &info->basic;

    JSON_ADD_KEYWORD_INT(json_writer, "lower_non_critical_raw", ptr->lower_non_critical_raw);
    JSON_ADD_KEYWORD_INT(json_writer, "upper_non_critical_raw", ptr->upper_non_critical_raw);
}


static void JSON_add_ManagementDeviceThresholdInfo_detailed(JSONWriter* json_writer, const ManagementDeviceThresholdInfo* info)
{
    const ManagementDeviceThresholdInfoDetailed* ptr = &info->detailed;

    JSON_ADD_KEYWORD_INT(json_writer, "lower_critical_raw", ptr->lower_critical_raw);
    JSON_ADD_KEYWORD_INT(json_writer, "upper_critical_raw", ptr->upper_critical_raw);
}


static void JSON_add_ManagementDeviceThresholdInfo_full(JSONWriter* json_writer, const ManagementDeviceThresholdInfo* info)
{
    const ManagementDeviceThresholdInfoFull* ptr = &info->full;

    JSON_ADD_KEYWORD_INT(json_writer, "handle", ptr->handle);
    JSON_ADD_KEYWORD_INT(json_writer, "lower_non_recoverable_raw", ptr->lower_non_recoverable_raw);
    JSON_ADD_KEYWORD_INT(json_writer, "upper_non_recoverable_raw", ptr->upper_non_recoverable_raw);
}


static void JSON_add_ManagementDeviceThresholdInfo_entry(JSONWriter* json_writer, const ManagementDeviceThresholdInfo* info)
{
    JSON_ADD_DICTIONARY(json_writer,
        JSON_ADD_KEYWORD_DICTIONARY(json_writer, "default",
            JSON_add_ManagementDeviceThresholdInfo_default(json_writer, info);
        );

        if (info->has_detailed_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "detailed",
                JSON_add_ManagementDeviceThresholdInfo_detailed(json_writer, info);
            );
        }

        if (info->has_full_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "full",
                JSON_add_ManagementDeviceThresholdInfo_full(json_writer, info);
            );
        }
    );
}


void SMBIOS_JSON_add_ManagementDeviceThresholdInfo(JSONWriter* json_writer, const ManagementDeviceThresholdInfo* infos, size_t count)
{
    if (json_writer == NULL || (infos == NULL && count > 0))
        return;

    JSON_ADD_KEYWORD_LIST(json_writer, "management_device_thresholds",
        for (size_t i = 0; i < count; i++)
        {
            JSON_add_ManagementDeviceThresholdInfo_entry(json_writer, &infos[i]);
        }
    );
}
