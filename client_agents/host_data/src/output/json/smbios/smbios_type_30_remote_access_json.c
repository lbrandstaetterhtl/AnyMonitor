#include "smbios_json_convert_functions.h"


static void JSON_add_RemoteAccessInfo_default(JSONWriter* json_writer, const RemoteAccessInfo* info)
{
    const RemoteAccessInfoDefault* ptr = &info->basic;

    JSON_ADD_KEYWORD_STRING(json_writer, "manufacturer", ptr->manufacturer);
    JSON_ADD_KEYWORD_INT(json_writer, "inbound_enabled", ptr->inbound_enabled);
}


static void JSON_add_RemoteAccessInfo_detailed(JSONWriter* json_writer, const RemoteAccessInfo* info)
{
    const RemoteAccessInfoDetailed* ptr = &info->detailed;

    JSON_ADD_KEYWORD_INT(json_writer, "outbound_enabled", ptr->outbound_enabled);
}


static void JSON_add_RemoteAccessInfo_full(JSONWriter* json_writer, const RemoteAccessInfo* info)
{
    const RemoteAccessInfoFull* ptr = &info->full;

    JSON_ADD_KEYWORD_INT(json_writer, "handle", ptr->handle);
    JSON_ADD_KEYWORD_INT(json_writer, "connections", ptr->connections);
}


static void JSON_add_RemoteAccessInfo_entry(JSONWriter* json_writer, const RemoteAccessInfo* info)
{
    JSON_ADD_DICTIONARY(json_writer,
        JSON_ADD_KEYWORD_DICTIONARY(json_writer, "default",
            JSON_add_RemoteAccessInfo_default(json_writer, info);
        );

        if (info->has_detailed_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "detailed",
                JSON_add_RemoteAccessInfo_detailed(json_writer, info);
            );
        }

        if (info->has_full_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "full",
                JSON_add_RemoteAccessInfo_full(json_writer, info);
            );
        }
    );
}


void SMBIOS_JSON_add_RemoteAccessInfo(JSONWriter* json_writer, const RemoteAccessInfo* infos, size_t count)
{
    if (json_writer == NULL || (infos == NULL && count > 0))
        return;

    JSON_ADD_KEYWORD_LIST(json_writer, "remote_access",
        for (size_t i = 0; i < count; i++)
        {
            JSON_add_RemoteAccessInfo_entry(json_writer, &infos[i]);
        }
    );
}
