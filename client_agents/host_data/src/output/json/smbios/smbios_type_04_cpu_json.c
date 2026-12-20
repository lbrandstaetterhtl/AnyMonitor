#include "smbios_json_convert_functions.h"

static void JSON_add_CPUInfo_default(JSONWriter* json_writer, const CPUInfo* info)
{
    const CPUInfoDefault* ptr = &info->basic;

    JSON_ADD_KEYWORD_INT(json_writer, "installed_state", ptr->installed_state);
    JSON_ADD_KEYWORD_STRING(json_writer, "manufacturer", ptr->manufacturer);
    JSON_ADD_KEYWORD_STRING(json_writer, "processor_version", ptr->processor_version);
    JSON_ADD_KEYWORD_STRING(json_writer, "socket_designation", ptr->socket_designation);
    JSON_ADD_KEYWORD_INT(json_writer, "core_count", ptr->core_count);
    JSON_ADD_KEYWORD_INT(json_writer, "thread_count", ptr->thread_count);
    JSON_ADD_KEYWORD_INT(json_writer, "max_speed_mhz", ptr->max_speed_mhz);
    JSON_ADD_KEYWORD_INT(json_writer, "current_speed_mhz", ptr->current_speed_mhz);
}


static void JSON_add_CPUInfo_detailed(JSONWriter* json_writer, const CPUInfo* info)
{
    const CPUInfoDetailed* ptr = &info->detailed;

    JSON_ADD_KEYWORD_INT(json_writer, "core_enabled", ptr->core_enabled);
    JSON_ADD_KEYWORD_INT(json_writer, "thread_enabled", ptr->thread_enabled);
    JSON_ADD_KEYWORD_INT(json_writer, "external_clock_mhz", ptr->external_clock_mhz);
    JSON_ADD_KEYWORD_INT(json_writer, "voltage_mv", ptr->voltage_mv);
    JSON_ADD_KEYWORD_STRING(json_writer, "serial_number", ptr->serial_number);
    JSON_ADD_KEYWORD_STRING(json_writer, "asset_tag", ptr->asset_tag);
    JSON_ADD_KEYWORD_STRING(json_writer, "part_number", ptr->part_number);
    JSON_ADD_KEYWORD_STRING(json_writer, "socket_type", ptr->socket_type);
    JSON_ADD_KEYWORD_INT(json_writer, "processor_type", ptr->processor_type);
    JSON_ADD_KEYWORD_INT(json_writer, "processor_family", ptr->processor_family);
    JSON_ADD_KEYWORD_INT(json_writer, "cpu_status", ptr->cpu_status);
}


static void JSON_add_CPUInfo_full(JSONWriter* json_writer, const CPUInfo* info)
{
    const CPUInfoFull* ptr = &info->full;

    JSON_ADD_KEYWORD_INT(json_writer, "handle", ptr->handle);
    JSON_ADD_KEYWORD_STRING(json_writer, "processor_id", ptr->processor_id[0] ? ptr->processor_id : NULL);
    JSON_ADD_KEYWORD_INT(json_writer, "voltage_raw", ptr->voltage_raw);
    JSON_ADD_KEYWORD_INT(json_writer, "status_raw", ptr->status_raw);
    JSON_ADD_KEYWORD_INT(json_writer, "processor_upgrade", ptr->processor_upgrade);
    JSON_ADD_KEYWORD_INT(json_writer, "l1_cache_handle", ptr->l1_cache_handle);
    JSON_ADD_KEYWORD_INT(json_writer, "l2_cache_handle", ptr->l2_cache_handle);
    JSON_ADD_KEYWORD_INT(json_writer, "l3_cache_handle", ptr->l3_cache_handle);
    JSON_ADD_KEYWORD_INT(json_writer, "processor_characteristics", ptr->processor_characteristics);
}


static void JSON_add_CPUInfo_entry(JSONWriter* json_writer, const CPUInfo* info)
{
    JSON_ADD_DICTIONARY(json_writer,
        JSON_ADD_KEYWORD_DICTIONARY(json_writer, "default",
            JSON_add_CPUInfo_default(json_writer, info);
        );

        if (info->has_detailed_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "detailed",
                JSON_add_CPUInfo_detailed(json_writer, info);
            );
        }

        if (info->has_full_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "full",
                JSON_add_CPUInfo_full(json_writer, info);
            );
        }
    );
}


void SMBIOS_JSON_add_CPUInfo(JSONWriter* json_writer, const CPUInfo* infos, size_t count)
{
    if (json_writer == NULL || (infos == NULL && count > 0))
        return;

    JSON_ADD_KEYWORD_LIST(json_writer, "processors",
        for (size_t i = 0; i < count; i++)
        {
            JSON_add_CPUInfo_entry(json_writer, &infos[i]);
        }
    );
}
