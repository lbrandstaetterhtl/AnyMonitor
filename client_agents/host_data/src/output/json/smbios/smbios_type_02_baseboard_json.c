#include "smbios_json_convert_functions.h"

#include "../../../shared/read.h"

static void JSON_add_BaseboardInfo_default(JSONWriter* json_writer, const BaseboardInfo* info)
{
    const BaseboardInfoDefault* ptr = &info->basic;

    JSON_ADD_KEYWORD_STRING(json_writer, "manufacturer", ptr->manufacturer);
    JSON_ADD_KEYWORD_STRING(json_writer, "product", ptr->product);
    JSON_ADD_KEYWORD_STRING(json_writer, "serial_number", ptr->serial_number);
    JSON_ADD_KEYWORD_INT(json_writer, "board_type", ptr->board_type);
}


static void JSON_add_BaseboardInfo_detailed(JSONWriter* json_writer, const BaseboardInfo* info)
{
    const BaseboardInfoDetailed* ptr = &info->detailed;

    JSON_ADD_KEYWORD_STRING(json_writer, "version", ptr->version);
    JSON_ADD_KEYWORD_STRING(json_writer, "asset_tag", ptr->asset_tag);
    JSON_ADD_KEYWORD_STRING(json_writer, "location_in_chassis", ptr->location_in_chassis);
    JSON_ADD_KEYWORD_INT(json_writer, "feature_flags", ptr->feature_flags);
    JSON_ADD_KEYWORD_INT(json_writer, "chassis_handle", ptr->chassis_handle);
}


static void JSON_add_BaseboardInfo_full(JSONWriter* json_writer, const BaseboardInfo* info)
{
    const BaseboardInfoFull* ptr = &info->full;

    JSON_ADD_KEYWORD_INT(json_writer, "handle", ptr->handle);
    JSON_ADD_KEYWORD_INT(json_writer, "contained_object_count", ptr->contained_object_count);
    if (ptr->contained_object_handles == NULL && ptr->contained_object_count != 0)
    {
        JSON_ADD_KEYWORD_NULL(json_writer, "contained_object_handles");
    }
    else
    {
        JSON_ADD_KEYWORD_LIST(json_writer, "contained_object_handles",
            for (int32_t i = 0; i < ptr->contained_object_count; i++)
                JSON_ADD_INT(json_writer, read_u16(ptr->contained_object_handles + i * 2));
        );
    }
}


static void JSON_add_BaseboardInfo_entry(JSONWriter* json_writer, const BaseboardInfo* info)
{
    JSON_ADD_DICTIONARY(json_writer,
        JSON_ADD_KEYWORD_DICTIONARY(json_writer, "default",
            JSON_add_BaseboardInfo_default(json_writer, info);
        );

        if (info->has_detailed_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "detailed",
                JSON_add_BaseboardInfo_detailed(json_writer, info);
            );
        }

        if (info->has_full_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "full",
                JSON_add_BaseboardInfo_full(json_writer, info);
            );
        }
    );
}


void SMBIOS_JSON_add_BaseboardInfo(JSONWriter* json_writer, const BaseboardInfo* infos, size_t count)
{
    if (json_writer == NULL || (infos == NULL && count > 0))
        return;

    JSON_ADD_KEYWORD_LIST(json_writer, "baseboards",
        for (size_t i = 0; i < count; i++)
        {
            JSON_add_BaseboardInfo_entry(json_writer, &infos[i]);
        }
    );
}
