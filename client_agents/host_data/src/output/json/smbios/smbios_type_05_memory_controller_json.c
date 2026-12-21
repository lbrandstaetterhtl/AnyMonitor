#include "smbios_json_convert_functions.h"
#include "../../../shared/read.h"


static void JSON_add_MemoryControllerInfo_default(JSONWriter* json_writer, const MemoryControllerInfo* info)
{
    const MemoryControllerInfoDefault* ptr = &info->basic;

    JSON_ADD_KEYWORD_INT(json_writer, "error_detecting_method", ptr->error_detecting_method);
    JSON_ADD_KEYWORD_INT(json_writer, "memory_slot_count", ptr->memory_slot_count);
    JSON_ADD_KEYWORD_INT(json_writer, "maximum_module_size_bytes", ptr->maximum_module_size_bytes);
}


static void JSON_add_MemoryControllerInfo_detailed(JSONWriter* json_writer, const MemoryControllerInfo* info)
{
    const MemoryControllerInfoDetailed* ptr = &info->detailed;

    JSON_ADD_KEYWORD_INT(json_writer, "error_correcting_capability", ptr->error_correcting_capability);
    JSON_ADD_KEYWORD_INT(json_writer, "supported_interleave", ptr->supported_interleave);
    JSON_ADD_KEYWORD_INT(json_writer, "current_interleave", ptr->current_interleave);
    JSON_ADD_KEYWORD_INT(json_writer, "memory_module_voltage", ptr->memory_module_voltage);
}


static void JSON_add_MemoryControllerInfo_full(JSONWriter* json_writer, const MemoryControllerInfo* info)
{
    const MemoryControllerInfoFull* ptr = &info->full;

    JSON_ADD_KEYWORD_INT(json_writer, "handle", ptr->handle);
    JSON_ADD_KEYWORD_INT(json_writer, "maximum_memory_module_size_exponent", ptr->maximum_memory_module_size_exponent);
    JSON_ADD_KEYWORD_INT(json_writer, "supported_speeds", ptr->supported_speeds);
    JSON_ADD_KEYWORD_INT(json_writer, "supported_memory_types", ptr->supported_memory_types);

    if (ptr->memory_slot_count < 0 || (ptr->memory_slot_count > 0 && ptr->memory_module_handles == NULL))
    {
        JSON_ADD_KEYWORD_NULL(json_writer, "memory_module_handles");
    }
    else
    {
        JSON_ADD_KEYWORD_LIST(json_writer, "memory_module_handles",
            for (int32_t i = 0; i < ptr->memory_slot_count; i++)
            {
                JSON_ADD_INT(json_writer, read_u16(ptr->memory_module_handles + i * 2));
            }
        );
    }
    JSON_ADD_KEYWORD_INT(json_writer, "enabled_error_correcting_capability", ptr->enabled_error_correcting_capability);
}


static void JSON_add_MemoryControllerInfo_entry(JSONWriter* json_writer, const MemoryControllerInfo* info)
{
    JSON_ADD_DICTIONARY(json_writer,
        JSON_ADD_KEYWORD_DICTIONARY(json_writer, "default",
            JSON_add_MemoryControllerInfo_default(json_writer, info);
        );

        if (info->has_detailed_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "detailed",
                JSON_add_MemoryControllerInfo_detailed(json_writer, info);
            );
        }

        if (info->has_full_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "full",
                JSON_add_MemoryControllerInfo_full(json_writer, info);
            );
        }
    );
}


void SMBIOS_JSON_add_MemoryControllerInfo(JSONWriter* json_writer, const MemoryControllerInfo* infos, size_t count)
{
    if (json_writer == NULL || (infos == NULL && count > 0))
        return;

    JSON_ADD_KEYWORD_LIST(json_writer, "legacy_memory_controllers",
        for (size_t i = 0; i < count; i++)
        {
            JSON_add_MemoryControllerInfo_entry(json_writer, &infos[i]);
        }
    );
}
