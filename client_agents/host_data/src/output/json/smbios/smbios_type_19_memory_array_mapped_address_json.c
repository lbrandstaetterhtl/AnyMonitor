#include "smbios_json_convert_functions.h"


static void JSON_add_MemoryArrayMappedAddressInfo_default(JSONWriter* json_writer, const MemoryArrayMappedAddressInfo* info)
{
    const MemoryArrayMappedAddressInfoDefault* ptr = &info->basic;

    JSON_ADD_KEYWORD_INT(json_writer, "memory_array_handle", ptr->memory_array_handle);
    JSON_ADD_KEYWORD_INT(json_writer, "starting_address_bytes", ptr->starting_address_bytes);
    JSON_ADD_KEYWORD_INT(json_writer, "ending_address_bytes", ptr->ending_address_bytes);
}


static void JSON_add_MemoryArrayMappedAddressInfo_detailed(JSONWriter* json_writer, const MemoryArrayMappedAddressInfo* info)
{
    const MemoryArrayMappedAddressInfoDetailed* ptr = &info->detailed;

    JSON_ADD_KEYWORD_INT(json_writer, "partition_width", ptr->partition_width);
}


static void JSON_add_MemoryArrayMappedAddressInfo_full(JSONWriter* json_writer, const MemoryArrayMappedAddressInfo* info)
{
    const MemoryArrayMappedAddressInfoFull* ptr = &info->full;

    JSON_ADD_KEYWORD_INT(json_writer, "handle", ptr->handle);
}


static void JSON_add_MemoryArrayMappedAddressInfo_entry(JSONWriter* json_writer, const MemoryArrayMappedAddressInfo* info)
{
    JSON_ADD_DICTIONARY(json_writer,
        JSON_ADD_KEYWORD_DICTIONARY(json_writer, "default",
            JSON_add_MemoryArrayMappedAddressInfo_default(json_writer, info);
        );

        if (info->has_detailed_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "detailed",
                JSON_add_MemoryArrayMappedAddressInfo_detailed(json_writer, info);
            );
        }

        if (info->has_full_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "full",
                JSON_add_MemoryArrayMappedAddressInfo_full(json_writer, info);
            );
        }
    );
}


void SMBIOS_JSON_add_MemoryArrayMappedAddressInfo(JSONWriter* json_writer, const MemoryArrayMappedAddressInfo* infos, size_t count)
{
    if (json_writer == NULL || (infos == NULL && count > 0))
        return;

    JSON_ADD_KEYWORD_LIST(json_writer, "memory_array_mapped_addresses",
        for (size_t i = 0; i < count; i++)
        {
            JSON_add_MemoryArrayMappedAddressInfo_entry(json_writer, &infos[i]);
        }
    );
}
