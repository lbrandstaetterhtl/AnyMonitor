#include "smbios_json_convert_functions.h"


static void JSON_add_MemoryModuleInfo_default(JSONWriter* json_writer, const MemoryModuleInfo* info)
{
    const MemoryModuleInfoDefault* ptr = &info->basic;

    JSON_ADD_KEYWORD_STRING(json_writer, "socket_designation", ptr->socket_designation);
    JSON_ADD_KEYWORD_INT(json_writer, "current_speed_ns", ptr->current_speed_ns);
    JSON_ADD_KEYWORD_INT(json_writer, "installed_size_raw", ptr->installed_size_raw);
    JSON_ADD_KEYWORD_INT(json_writer, "installed_size_bytes", ptr->installed_size_bytes);
}


static void JSON_add_MemoryModuleInfo_detailed(JSONWriter* json_writer, const MemoryModuleInfo* info)
{
    const MemoryModuleInfoDetailed* ptr = &info->detailed;

    JSON_ADD_KEYWORD_INT(json_writer, "bank_connections_raw", ptr->bank_connections_raw);
    JSON_ADD_KEYWORD_INT(json_writer, "enabled_size_raw", ptr->enabled_size_raw);
    JSON_ADD_KEYWORD_INT(json_writer, "enabled_size_bytes", ptr->enabled_size_bytes);
}


static void JSON_add_MemoryModuleInfo_full(JSONWriter* json_writer, const MemoryModuleInfo* info)
{
    const MemoryModuleInfoFull* ptr = &info->full;

    JSON_ADD_KEYWORD_INT(json_writer, "handle", ptr->handle);
    JSON_ADD_KEYWORD_INT(json_writer, "current_memory_type", ptr->current_memory_type);
    JSON_ADD_KEYWORD_INT(json_writer, "error_status", ptr->error_status);
}


static void JSON_add_MemoryModuleInfo_entry(JSONWriter* json_writer, const MemoryModuleInfo* info)
{
    JSON_ADD_DICTIONARY(json_writer,
        JSON_ADD_KEYWORD_DICTIONARY(json_writer, "default",
            JSON_add_MemoryModuleInfo_default(json_writer, info);
        );

        if (info->has_detailed_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "detailed",
                JSON_add_MemoryModuleInfo_detailed(json_writer, info);
            );
        }

        if (info->has_full_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "full",
                JSON_add_MemoryModuleInfo_full(json_writer, info);
            );
        }
    );
}


void SMBIOS_JSON_add_MemoryModuleInfo(JSONWriter* json_writer, const MemoryModuleInfo* infos, size_t count)
{
    if (json_writer == NULL || (infos == NULL && count > 0))
        return;

    JSON_ADD_KEYWORD_LIST(json_writer, "legacy_memory_modules",
        for (size_t i = 0; i < count; i++)
        {
            JSON_add_MemoryModuleInfo_entry(json_writer, &infos[i]);
        }
    );
}
