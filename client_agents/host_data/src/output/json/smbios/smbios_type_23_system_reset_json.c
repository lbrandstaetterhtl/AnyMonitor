#include "smbios_json_convert_functions.h"


static void JSON_add_SystemResetInfo_default(JSONWriter* json_writer, const SystemResetInfo* info)
{
    const SystemResetInfoDefault* ptr = &info->basic;

    JSON_ADD_KEYWORD_INT(json_writer, "reset_count", ptr->reset_count);
    JSON_ADD_KEYWORD_INT(json_writer, "automatic_reset_enabled", ptr->automatic_reset_enabled);
}


static void JSON_add_SystemResetInfo_detailed(JSONWriter* json_writer, const SystemResetInfo* info)
{
    const SystemResetInfoDetailed* ptr = &info->detailed;

    JSON_ADD_KEYWORD_INT(json_writer, "reset_limit", ptr->reset_limit);
    JSON_ADD_KEYWORD_INT(json_writer, "timer_interval_minutes", ptr->timer_interval_minutes);
    JSON_ADD_KEYWORD_INT(json_writer, "timeout_minutes", ptr->timeout_minutes);
    JSON_ADD_KEYWORD_INT(json_writer, "watchdog_present", ptr->watchdog_present);
    JSON_ADD_KEYWORD_INT(json_writer, "boot_option", ptr->boot_option);
    JSON_ADD_KEYWORD_INT(json_writer, "boot_option_on_limit", ptr->boot_option_on_limit);
}


static void JSON_add_SystemResetInfo_full(JSONWriter* json_writer, const SystemResetInfo* info)
{
    const SystemResetInfoFull* ptr = &info->full;

    JSON_ADD_KEYWORD_INT(json_writer, "handle", ptr->handle);
    JSON_ADD_KEYWORD_INT(json_writer, "capabilities", ptr->capabilities);
}


void SMBIOS_JSON_add_SystemResetInfo(JSONWriter* json_writer, const SystemResetInfo* info)
{
    if (json_writer == NULL)
        return;
    if (info == NULL)
    {
        JSON_ADD_KEYWORD_NULL(json_writer, "system_reset");
        return;
    }

    JSON_ADD_KEYWORD_DICTIONARY(json_writer, "system_reset",
        JSON_ADD_KEYWORD_DICTIONARY(json_writer, "default",
            JSON_add_SystemResetInfo_default(json_writer, info);
        );

        if (info->has_detailed_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "detailed",
                JSON_add_SystemResetInfo_detailed(json_writer, info);
            );
        }

        if (info->has_full_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "full",
                JSON_add_SystemResetInfo_full(json_writer, info);
            );
        }
    );
}
