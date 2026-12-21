#include "smbios_json_convert_functions.h"


static void JSON_add_HardwareSecurityInfo_default(JSONWriter* json_writer, const HardwareSecurityInfo* info)
{
    const HardwareSecurityInfoDefault* ptr = &info->basic;

    JSON_ADD_KEYWORD_INT(json_writer, "power_on_password_status", ptr->power_on_password_status);
    JSON_ADD_KEYWORD_INT(json_writer, "keyboard_password_status", ptr->keyboard_password_status);
}


static void JSON_add_HardwareSecurityInfo_detailed(JSONWriter* json_writer, const HardwareSecurityInfo* info)
{
    const HardwareSecurityInfoDetailed* ptr = &info->detailed;

    JSON_ADD_KEYWORD_INT(json_writer, "administrator_password_status", ptr->administrator_password_status);
    JSON_ADD_KEYWORD_INT(json_writer, "front_panel_reset_status", ptr->front_panel_reset_status);
}


static void JSON_add_HardwareSecurityInfo_full(JSONWriter* json_writer, const HardwareSecurityInfo* info)
{
    const HardwareSecurityInfoFull* ptr = &info->full;

    JSON_ADD_KEYWORD_INT(json_writer, "handle", ptr->handle);
    JSON_ADD_KEYWORD_INT(json_writer, "hardware_security_settings", ptr->hardware_security_settings);
}


void SMBIOS_JSON_add_HardwareSecurityInfo(JSONWriter* json_writer, const HardwareSecurityInfo* info)
{
    if (json_writer == NULL)
        return;
    if (info == NULL)
    {
        JSON_ADD_KEYWORD_NULL(json_writer, "hardware_security");
        return;
    }

    JSON_ADD_KEYWORD_DICTIONARY(json_writer, "hardware_security",
        JSON_ADD_KEYWORD_DICTIONARY(json_writer, "default",
            JSON_add_HardwareSecurityInfo_default(json_writer, info);
        );

        if (info->has_detailed_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "detailed",
                JSON_add_HardwareSecurityInfo_detailed(json_writer, info);
            );
        }

        if (info->has_full_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "full",
                JSON_add_HardwareSecurityInfo_full(json_writer, info);
            );
        }
    );
}
