#include "smbios_json_convert_functions.h"


static void JSON_add_SystemBootInfo_default(JSONWriter* json_writer, const SystemBootInfo* info)
{
    const SystemBootInfoDefault* ptr = &info->basic;

    JSON_ADD_KEYWORD_INT(json_writer, "boot_status", ptr->boot_status);
}


static void JSON_add_SystemBootInfo_detailed(JSONWriter* json_writer, const SystemBootInfo* info)
{
    const SystemBootInfoDetailed* ptr = &info->detailed;

    JSON_ADD_KEYWORD_INT(json_writer, "additional_data_length", ptr->additional_data_length);
    if (ptr->additional_data_length < 0 || (ptr->additional_data_length > 0 && ptr->additional_data == NULL))
    {
        JSON_ADD_KEYWORD_NULL(json_writer, "additional_data");
    }
    else
    {
        JSON_ADD_KEYWORD_LIST(json_writer, "additional_data",
            for (int32_t i = 0; i < ptr->additional_data_length; i++)
            {
                JSON_ADD_INT(json_writer, ptr->additional_data[i]);
            }
        );
    }
}


static void JSON_add_SystemBootInfo_full(JSONWriter* json_writer, const SystemBootInfo* info)
{
    const SystemBootInfoFull* ptr = &info->full;

    JSON_ADD_KEYWORD_INT(json_writer, "handle", ptr->handle);
}


void SMBIOS_JSON_add_SystemBootInfo(JSONWriter* json_writer, const SystemBootInfo* info)
{
    if (json_writer == NULL)
        return;
    if (info == NULL)
    {
        JSON_ADD_KEYWORD_NULL(json_writer, "system_boot");
        return;
    }

    JSON_ADD_KEYWORD_DICTIONARY(json_writer, "system_boot",
        JSON_ADD_KEYWORD_DICTIONARY(json_writer, "default",
            JSON_add_SystemBootInfo_default(json_writer, info);
        );

        if (info->has_detailed_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "detailed",
                JSON_add_SystemBootInfo_detailed(json_writer, info);
            );
        }

        if (info->has_full_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "full",
                JSON_add_SystemBootInfo_full(json_writer, info);
            );
        }
    );
}
