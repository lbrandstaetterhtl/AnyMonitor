#include "smbios_json_convert_functions.h"


static void JSON_add_BatteryInfo_default(JSONWriter* json_writer, const BatteryInfo* info)
{
    const BatteryInfoDefault* ptr = &info->basic;

    JSON_ADD_KEYWORD_STRING(json_writer, "location", ptr->location);
    JSON_ADD_KEYWORD_STRING(json_writer, "manufacturer", ptr->manufacturer);
    JSON_ADD_KEYWORD_STRING(json_writer, "device_name", ptr->device_name);
    JSON_ADD_KEYWORD_INT(json_writer, "device_chemistry", ptr->device_chemistry);
    JSON_ADD_KEYWORD_INT(json_writer, "design_voltage_mv", ptr->design_voltage_mv);
    JSON_ADD_KEYWORD_INT(json_writer, "design_capacity_mwh", ptr->design_capacity_mwh);
}


static void JSON_add_BatteryInfo_detailed(JSONWriter* json_writer, const BatteryInfo* info)
{
    const BatteryInfoDetailed* ptr = &info->detailed;

    JSON_ADD_KEYWORD_STRING(json_writer, "manufacture_date", ptr->manufacture_date);
    JSON_ADD_KEYWORD_STRING(json_writer, "serial_number", ptr->serial_number);
    JSON_ADD_KEYWORD_STRING(json_writer, "sbds_version_number", ptr->sbds_version_number);
    JSON_ADD_KEYWORD_INT(json_writer, "maximum_error_percent", ptr->maximum_error_percent);
    JSON_ADD_KEYWORD_STRING(json_writer, "sbds_device_chemistry", ptr->sbds_device_chemistry);
}


static void JSON_add_BatteryInfo_full(JSONWriter* json_writer, const BatteryInfo* info)
{
    const BatteryInfoFull* ptr = &info->full;

    JSON_ADD_KEYWORD_INT(json_writer, "handle", ptr->handle);
    JSON_ADD_KEYWORD_INT(json_writer, "sbds_serial_number_raw", ptr->sbds_serial_number_raw);
    JSON_ADD_KEYWORD_INT(json_writer, "sbds_manufacture_date_raw", ptr->sbds_manufacture_date_raw);
    JSON_ADD_KEYWORD_INT(json_writer, "design_capacity_multiplier", ptr->design_capacity_multiplier);
    JSON_ADD_KEYWORD_INT(json_writer, "oem_specific", ptr->oem_specific);
}


static void JSON_add_BatteryInfo_entry(JSONWriter* json_writer, const BatteryInfo* info)
{
    JSON_ADD_DICTIONARY(json_writer,
        JSON_ADD_KEYWORD_DICTIONARY(json_writer, "default",
            JSON_add_BatteryInfo_default(json_writer, info);
        );

        if (info->has_detailed_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "detailed",
                JSON_add_BatteryInfo_detailed(json_writer, info);
            );
        }

        if (info->has_full_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "full",
                JSON_add_BatteryInfo_full(json_writer, info);
            );
        }
    );
}


void SMBIOS_JSON_add_BatteryInfo(JSONWriter* json_writer, const BatteryInfo* infos, size_t count)
{
    if (json_writer == NULL || (infos == NULL && count > 0))
        return;

    JSON_ADD_KEYWORD_LIST(json_writer, "batteries",
        for (size_t i = 0; i < count; i++)
        {
            JSON_add_BatteryInfo_entry(json_writer, &infos[i]);
        }
    );
}
