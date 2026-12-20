#include "smbios_json_convert_functions.h"

static void JSON_add_CacheInfo_default(JSONWriter* json_writer, const CacheInfo* info)
{
    const CacheInfoDefault* ptr = &info->basic;

    JSON_ADD_KEYWORD_STRING(json_writer, "socket_designation", ptr->socket_designation);
    JSON_ADD_KEYWORD_INT(json_writer, "level", ptr->level);
    JSON_ADD_KEYWORD_INT(json_writer, "installed_size_bytes", ptr->installed_size_bytes);
    JSON_ADD_KEYWORD_INT(json_writer, "system_cache_type", ptr->system_cache_type);
}


static void JSON_add_CacheInfo_detailed(JSONWriter* json_writer, const CacheInfo* info)
{
    const CacheInfoDetailed* ptr = &info->detailed;

    JSON_ADD_KEYWORD_INT(json_writer, "maximum_size_bytes", ptr->maximum_size_bytes);
    JSON_ADD_KEYWORD_INT(json_writer, "cache_speed_ns", ptr->cache_speed_ns);
    JSON_ADD_KEYWORD_INT(json_writer, "error_correction_type", ptr->error_correction_type);
    JSON_ADD_KEYWORD_INT(json_writer, "associativity", ptr->associativity);
}


static void JSON_add_CacheInfo_full(JSONWriter* json_writer, const CacheInfo* info)
{
    const CacheInfoFull* ptr = &info->full;

    JSON_ADD_KEYWORD_INT(json_writer, "handle", ptr->handle);
    JSON_ADD_KEYWORD_INT(json_writer, "cache_configuration", ptr->cache_configuration);
    JSON_ADD_KEYWORD_INT(json_writer, "supported_sram_type", ptr->supported_sram_type);
    JSON_ADD_KEYWORD_INT(json_writer, "current_sram_type", ptr->current_sram_type);
}


static void JSON_add_CacheInfo_entry(JSONWriter* json_writer, const CacheInfo* info)
{
    JSON_ADD_DICTIONARY(json_writer,
        JSON_ADD_KEYWORD_DICTIONARY(json_writer, "default",
            JSON_add_CacheInfo_default(json_writer, info);
        );

        if (info->has_detailed_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "detailed",
                JSON_add_CacheInfo_detailed(json_writer, info);
            );
        }

        if (info->has_full_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "full",
                JSON_add_CacheInfo_full(json_writer, info);
            );
        }
    );
}


void SMBIOS_JSON_add_CacheInfo(JSONWriter* json_writer, const CacheInfo* infos, size_t count)
{
    if (json_writer == NULL || (infos == NULL && count > 0))
        return;

    JSON_ADD_KEYWORD_LIST(json_writer, "caches",
        for (size_t i = 0; i < count; i++)
        {
            JSON_add_CacheInfo_entry(json_writer, &infos[i]);
        }
    );
}
