#include "smbios_json_convert_functions.h"


static void JSON_add_MemoryError64Info_default(JSONWriter* json_writer, const MemoryError64Info* info)
{
    const MemoryError64InfoDefault* ptr = &info->basic;

    JSON_ADD_KEYWORD_INT(json_writer, "error_type", ptr->error_type);
    JSON_ADD_KEYWORD_INT(json_writer, "error_granularity", ptr->error_granularity);
    JSON_ADD_KEYWORD_INT(json_writer, "error_operation", ptr->error_operation);
}


static void JSON_add_MemoryError64Info_detailed(JSONWriter* json_writer, const MemoryError64Info* info)
{
    const MemoryError64InfoDetailed* ptr = &info->detailed;

    JSON_ADD_KEYWORD_INT(json_writer, "memory_array_error_address_bytes", ptr->memory_array_error_address_bytes);
    JSON_ADD_KEYWORD_INT(json_writer, "device_error_address_bytes", ptr->device_error_address_bytes);
    JSON_ADD_KEYWORD_INT(json_writer, "error_resolution_bytes", ptr->error_resolution_bytes);
}


static void JSON_add_MemoryError64Info_full(JSONWriter* json_writer, const MemoryError64Info* info)
{
    const MemoryError64InfoFull* ptr = &info->full;

    JSON_ADD_KEYWORD_INT(json_writer, "handle", ptr->handle);
    JSON_ADD_KEYWORD_INT(json_writer, "vendor_syndrome", ptr->vendor_syndrome);
}


static void JSON_add_MemoryError64Info_entry(JSONWriter* json_writer, const MemoryError64Info* info)
{
    JSON_ADD_DICTIONARY(json_writer,
        JSON_ADD_KEYWORD_DICTIONARY(json_writer, "default",
            JSON_add_MemoryError64Info_default(json_writer, info);
        );

        if (info->has_detailed_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "detailed",
                JSON_add_MemoryError64Info_detailed(json_writer, info);
            );
        }

        if (info->has_full_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "full",
                JSON_add_MemoryError64Info_full(json_writer, info);
            );
        }
    );
}


void SMBIOS_JSON_add_MemoryError64Info(JSONWriter* json_writer, const MemoryError64Info* infos, size_t count)
{
    if (json_writer == NULL || (infos == NULL && count > 0))
        return;

    JSON_ADD_KEYWORD_LIST(json_writer, "memory_errors_64",
        for (size_t i = 0; i < count; i++)
        {
            JSON_add_MemoryError64Info_entry(json_writer, &infos[i]);
        }
    );
}
