#include "smbios_json_convert_functions.h"
#include "../../../shared/read.h"


static void JSON_add_GroupAssociationsInfo_default(JSONWriter* json_writer, const GroupAssociationsInfo* info)
{
    const GroupAssociationsInfoDefault* ptr = &info->basic;

    JSON_ADD_KEYWORD_STRING(json_writer, "group_name", ptr->group_name);
}


static void JSON_add_GroupAssociationsInfo_detailed(JSONWriter* json_writer, const GroupAssociationsInfo* info)
{
    const GroupAssociationsInfoDetailed* ptr = &info->detailed;

    JSON_ADD_KEYWORD_INT(json_writer, "formatted_length", ptr->formatted_length);
}


static void JSON_add_GroupAssociationsInfo_full(JSONWriter* json_writer, const GroupAssociationsInfo* info)
{
    const GroupAssociationsInfoFull* ptr = &info->full;

    JSON_ADD_KEYWORD_INT(json_writer, "handle", ptr->handle);
    JSON_ADD_KEYWORD_INT(json_writer, "item_count", ptr->item_count);
    if (ptr->item_count < 0 || (ptr->item_count > 0 && ptr->items == NULL))
    {
        JSON_ADD_KEYWORD_NULL(json_writer, "items");
    }
    else
    {
        JSON_ADD_KEYWORD_LIST(json_writer, "items",
            for (int32_t i = 0; i < ptr->item_count; i++)
            {
                JSON_ADD_DICTIONARY(json_writer,
                    JSON_ADD_KEYWORD_INT(json_writer, "type", ptr->items[i * 3]);
                    JSON_ADD_KEYWORD_INT(json_writer, "handle", read_u16(ptr->items + i * 3 + 1));
                );
            }
        );
    }
}


static void JSON_add_GroupAssociationsInfo_entry(JSONWriter* json_writer, const GroupAssociationsInfo* info)
{
    JSON_ADD_DICTIONARY(json_writer,
        JSON_ADD_KEYWORD_DICTIONARY(json_writer, "default",
            JSON_add_GroupAssociationsInfo_default(json_writer, info);
        );

        if (info->has_detailed_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "detailed",
                JSON_add_GroupAssociationsInfo_detailed(json_writer, info);
            );
        }

        if (info->has_full_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "full",
                JSON_add_GroupAssociationsInfo_full(json_writer, info);
            );
        }
    );
}


void SMBIOS_JSON_add_GroupAssociationsInfo(JSONWriter* json_writer, const GroupAssociationsInfo* infos, size_t count)
{
    if (json_writer == NULL || (infos == NULL && count > 0))
        return;

    JSON_ADD_KEYWORD_LIST(json_writer, "group_associations",
        for (size_t i = 0; i < count; i++)
        {
            JSON_add_GroupAssociationsInfo_entry(json_writer, &infos[i]);
        }
    );
}
