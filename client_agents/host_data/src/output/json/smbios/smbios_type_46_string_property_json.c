#include "smbios_json_convert_functions.h"


static void JSON_add_StringPropertyInfo_default(JSONWriter* json_writer, const StringPropertyInfo* info)
{
    const StringPropertyInfoDefault* ptr = &info->basic;

    JSON_ADD_KEYWORD_INT(json_writer, "property_id", ptr->property_id);
    JSON_ADD_KEYWORD_STRING(json_writer, "property_value", ptr->property_value);
}


static void JSON_add_StringPropertyInfo_detailed(JSONWriter* json_writer, const StringPropertyInfo* info)
{
    const StringPropertyInfoDetailed* ptr = &info->detailed;

    JSON_ADD_KEYWORD_INT(json_writer, "parent_handle", ptr->parent_handle);
}


static void JSON_add_StringPropertyInfo_full(JSONWriter* json_writer, const StringPropertyInfo* info)
{
    const StringPropertyInfoFull* ptr = &info->full;

    JSON_ADD_KEYWORD_INT(json_writer, "handle", ptr->handle);
}


static void JSON_add_StringPropertyInfo_entry(JSONWriter* json_writer, const StringPropertyInfo* info)
{
    JSON_ADD_DICTIONARY(json_writer,
        JSON_ADD_KEYWORD_DICTIONARY(json_writer, "default",
            JSON_add_StringPropertyInfo_default(json_writer, info);
        );

        if (info->has_detailed_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "detailed",
                JSON_add_StringPropertyInfo_detailed(json_writer, info);
            );
        }

        if (info->has_full_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "full",
                JSON_add_StringPropertyInfo_full(json_writer, info);
            );
        }
    );
}


void SMBIOS_JSON_add_StringPropertyInfo(JSONWriter* json_writer, const StringPropertyInfo* infos, size_t count)
{
    if (json_writer == NULL || (infos == NULL && count > 0))
        return;

    JSON_ADD_KEYWORD_LIST(json_writer, "string_properties",
        for (size_t i = 0; i < count; i++)
        {
            JSON_add_StringPropertyInfo_entry(json_writer, &infos[i]);
        }
    );
}
