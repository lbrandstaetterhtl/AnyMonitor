#include "smbios_json_convert_functions.h"


static void JSON_add_CoolingDeviceInfo_default(JSONWriter* json_writer, const CoolingDeviceInfo* info)
{
    const CoolingDeviceInfoDefault* ptr = &info->basic;

    JSON_ADD_KEYWORD_INT(json_writer, "nominal_speed_rpm", ptr->nominal_speed_rpm);
    JSON_ADD_KEYWORD_STRING(json_writer, "description", ptr->description);
    JSON_ADD_KEYWORD_INT(json_writer, "device_type", ptr->device_type);
    JSON_ADD_KEYWORD_INT(json_writer, "status", ptr->status);
}


static void JSON_add_CoolingDeviceInfo_detailed(JSONWriter* json_writer, const CoolingDeviceInfo* info)
{
    const CoolingDeviceInfoDetailed* ptr = &info->detailed;

    JSON_ADD_KEYWORD_INT(json_writer, "temperature_probe_handle", ptr->temperature_probe_handle);
    JSON_ADD_KEYWORD_INT(json_writer, "cooling_unit_group", ptr->cooling_unit_group);
}


static void JSON_add_CoolingDeviceInfo_full(JSONWriter* json_writer, const CoolingDeviceInfo* info)
{
    const CoolingDeviceInfoFull* ptr = &info->full;

    JSON_ADD_KEYWORD_INT(json_writer, "handle", ptr->handle);
    JSON_ADD_KEYWORD_INT(json_writer, "device_type_and_status", ptr->device_type_and_status);
    JSON_ADD_KEYWORD_INT(json_writer, "oem_defined", ptr->oem_defined);
}


static void JSON_add_CoolingDeviceInfo_entry(JSONWriter* json_writer, const CoolingDeviceInfo* info)
{
    JSON_ADD_DICTIONARY(json_writer,
        JSON_ADD_KEYWORD_DICTIONARY(json_writer, "default",
            JSON_add_CoolingDeviceInfo_default(json_writer, info);
        );

        if (info->has_detailed_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "detailed",
                JSON_add_CoolingDeviceInfo_detailed(json_writer, info);
            );
        }

        if (info->has_full_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "full",
                JSON_add_CoolingDeviceInfo_full(json_writer, info);
            );
        }
    );
}


void SMBIOS_JSON_add_CoolingDeviceInfo(JSONWriter* json_writer, const CoolingDeviceInfo* infos, size_t count)
{
    if (json_writer == NULL || (infos == NULL && count > 0))
        return;

    JSON_ADD_KEYWORD_LIST(json_writer, "cooling_devices",
        for (size_t i = 0; i < count; i++)
        {
            JSON_add_CoolingDeviceInfo_entry(json_writer, &infos[i]);
        }
    );
}
