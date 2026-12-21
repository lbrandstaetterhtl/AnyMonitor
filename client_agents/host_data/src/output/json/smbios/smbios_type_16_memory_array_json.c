#include "smbios_json_convert_functions.h"


static void JSON_add_MemoryArrayInfo_default(JSONWriter* json_writer, const MemoryArrayInfo* info)
{
    const MemoryArrayInfoDefault* ptr = &info->basic;

    JSON_ADD_KEYWORD_INT(json_writer, "location", ptr->location);
    JSON_ADD_KEYWORD_INT(json_writer, "use", ptr->use);
    JSON_ADD_KEYWORD_INT(json_writer, "memory_error_correction", ptr->memory_error_correction);
    JSON_ADD_KEYWORD_INT(json_writer, "number_of_memory_devices", ptr->number_of_memory_devices);
    JSON_ADD_KEYWORD_INT(json_writer, "maximum_capacity_bytes", ptr->maximum_capacity_bytes);
}


static void JSON_add_MemoryArrayInfo_detailed(JSONWriter* json_writer, const MemoryArrayInfo* info)
{
    const MemoryArrayInfoDetailed* ptr = &info->detailed;

    JSON_ADD_KEYWORD_INT(json_writer, "formatted_length", ptr->formatted_length);
}


static void JSON_add_MemoryArrayInfo_full(JSONWriter* json_writer, const MemoryArrayInfo* info)
{
    const MemoryArrayInfoFull* ptr = &info->full;

    JSON_ADD_KEYWORD_INT(json_writer, "handle", ptr->handle);
    JSON_ADD_KEYWORD_INT(json_writer, "memory_error_information_handle", ptr->memory_error_information_handle);
}


static void JSON_add_MemoryArrayInfo_entry(JSONWriter* json_writer, const MemoryArrayInfo* info)
{
    JSON_ADD_DICTIONARY(json_writer,
        JSON_ADD_KEYWORD_DICTIONARY(json_writer, "default",
            JSON_add_MemoryArrayInfo_default(json_writer, info);
        );

        if (info->has_detailed_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "detailed",
                JSON_add_MemoryArrayInfo_detailed(json_writer, info);
            );
        }

        if (info->has_full_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "full",
                JSON_add_MemoryArrayInfo_full(json_writer, info);
            );
        }
    );
}


void SMBIOS_JSON_add_MemoryArrayInfo(JSONWriter* json_writer, const MemoryArrayInfo* infos, size_t count)
{
    if (json_writer == NULL || (infos == NULL && count > 0))
        return;

    JSON_ADD_KEYWORD_LIST(json_writer, "physical_memory_arrays",
        for (size_t i = 0; i < count; i++)
        {
            JSON_add_MemoryArrayInfo_entry(json_writer, &infos[i]);
        }
    );
}
