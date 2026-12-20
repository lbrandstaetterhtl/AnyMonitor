#include "smbios_json_convert_functions.h"

static void JSON_add_SystemInfo_default(JSONWriter* json_writer, const SystemInfo* info)
{
    const SystemInfoDefault* ptr = &info->basic;

    JSON_ADD_KEYWORD_STRING(json_writer, "manufacturer", ptr->manufacturer);
    JSON_ADD_KEYWORD_STRING(json_writer, "product_name", ptr->product_name);
    JSON_ADD_KEYWORD_STRING(json_writer, "serial_number", ptr->serial_number);
    JSON_ADD_KEYWORD_STRING(json_writer, "family", ptr->family);
}


static void JSON_add_SystemInfo_detailed(JSONWriter* json_writer, const SystemInfo* info)
{
    const SystemInfoDetailed* ptr = &info->detailed;

    JSON_ADD_KEYWORD_STRING(json_writer, "version", ptr->version);
    JSON_ADD_KEYWORD_STRING(json_writer, "sku_number", ptr->sku_number);
    JSON_ADD_KEYWORD_STRING(json_writer, "uuid", ptr->uuid[0] ? ptr->uuid : NULL);
}


static void JSON_add_SystemInfo_full(JSONWriter* json_writer, const SystemInfo* info)
{
    const SystemInfoFull* ptr = &info->full;

    JSON_ADD_KEYWORD_INT(json_writer, "handle", ptr->handle);
    JSON_ADD_KEYWORD_INT(json_writer, "wake_up_type", ptr->wake_up_type);
}


void SMBIOS_JSON_add_SystemInfo(JSONWriter* json_writer, const SystemInfo* info)
{
    if (json_writer == NULL)
        return;
    if (info == NULL)
    {
        JSON_ADD_KEYWORD_NULL(json_writer, "system");
        return;
    }

    JSON_ADD_KEYWORD_DICTIONARY(json_writer, "system",
        JSON_ADD_KEYWORD_DICTIONARY(json_writer, "default",
            JSON_add_SystemInfo_default(json_writer, info);
        );

        if (info->has_detailed_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "detailed",
                JSON_add_SystemInfo_detailed(json_writer, info);
            );
        }

        if (info->has_full_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "full",
                JSON_add_SystemInfo_full(json_writer, info);
            );
        }
    );
}
