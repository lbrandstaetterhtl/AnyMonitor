#include "smbios_json_convert_functions.h"


static void JSON_add_SystemPowerControlsInfo_default(JSONWriter* json_writer, const SystemPowerControlsInfo* info)
{
    const SystemPowerControlsInfoDefault* ptr = &info->basic;

    JSON_ADD_KEYWORD_INT(json_writer, "next_power_on_month_bcd", ptr->next_power_on_month_bcd);
    JSON_ADD_KEYWORD_INT(json_writer, "next_power_on_day_bcd", ptr->next_power_on_day_bcd);
}


static void JSON_add_SystemPowerControlsInfo_detailed(JSONWriter* json_writer, const SystemPowerControlsInfo* info)
{
    const SystemPowerControlsInfoDetailed* ptr = &info->detailed;

    JSON_ADD_KEYWORD_INT(json_writer, "next_power_on_hour_bcd", ptr->next_power_on_hour_bcd);
    JSON_ADD_KEYWORD_INT(json_writer, "next_power_on_minute_bcd", ptr->next_power_on_minute_bcd);
    JSON_ADD_KEYWORD_INT(json_writer, "next_power_on_second_bcd", ptr->next_power_on_second_bcd);
}


static void JSON_add_SystemPowerControlsInfo_full(JSONWriter* json_writer, const SystemPowerControlsInfo* info)
{
    const SystemPowerControlsInfoFull* ptr = &info->full;

    JSON_ADD_KEYWORD_INT(json_writer, "handle", ptr->handle);
}


void SMBIOS_JSON_add_SystemPowerControlsInfo(JSONWriter* json_writer, const SystemPowerControlsInfo* info)
{
    if (json_writer == NULL)
        return;
    if (info == NULL)
    {
        JSON_ADD_KEYWORD_NULL(json_writer, "system_power_controls");
        return;
    }

    JSON_ADD_KEYWORD_DICTIONARY(json_writer, "system_power_controls",
        JSON_ADD_KEYWORD_DICTIONARY(json_writer, "default",
            JSON_add_SystemPowerControlsInfo_default(json_writer, info);
        );

        if (info->has_detailed_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "detailed",
                JSON_add_SystemPowerControlsInfo_detailed(json_writer, info);
            );
        }

        if (info->has_full_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "full",
                JSON_add_SystemPowerControlsInfo_full(json_writer, info);
            );
        }
    );
}
