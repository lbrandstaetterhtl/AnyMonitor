#include "smbios_json_convert_functions.h"


static void JSON_add_MemoryDeviceMappedAddressInfo_default(JSONWriter* json_writer, const MemoryDeviceMappedAddressInfo* info)
{
    const MemoryDeviceMappedAddressInfoDefault* ptr = &info->basic;

    JSON_ADD_KEYWORD_INT(json_writer, "memory_device_handle", ptr->memory_device_handle);
    JSON_ADD_KEYWORD_INT(json_writer, "starting_address_bytes", ptr->starting_address_bytes);
    JSON_ADD_KEYWORD_INT(json_writer, "ending_address_bytes", ptr->ending_address_bytes);
}


static void JSON_add_MemoryDeviceMappedAddressInfo_detailed(JSONWriter* json_writer, const MemoryDeviceMappedAddressInfo* info)
{
    const MemoryDeviceMappedAddressInfoDetailed* ptr = &info->detailed;

    JSON_ADD_KEYWORD_INT(json_writer, "memory_array_mapped_address_handle", ptr->memory_array_mapped_address_handle);
    JSON_ADD_KEYWORD_INT(json_writer, "partition_row_position", ptr->partition_row_position);
    JSON_ADD_KEYWORD_INT(json_writer, "interleave_position", ptr->interleave_position);
    JSON_ADD_KEYWORD_INT(json_writer, "interleaved_data_depth", ptr->interleaved_data_depth);
}


static void JSON_add_MemoryDeviceMappedAddressInfo_full(JSONWriter* json_writer, const MemoryDeviceMappedAddressInfo* info)
{
    const MemoryDeviceMappedAddressInfoFull* ptr = &info->full;

    JSON_ADD_KEYWORD_INT(json_writer, "handle", ptr->handle);
}


static void JSON_add_MemoryDeviceMappedAddressInfo_entry(JSONWriter* json_writer, const MemoryDeviceMappedAddressInfo* info)
{
    JSON_ADD_DICTIONARY(json_writer,
        JSON_ADD_KEYWORD_DICTIONARY(json_writer, "default",
            JSON_add_MemoryDeviceMappedAddressInfo_default(json_writer, info);
        );

        if (info->has_detailed_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "detailed",
                JSON_add_MemoryDeviceMappedAddressInfo_detailed(json_writer, info);
            );
        }

        if (info->has_full_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "full",
                JSON_add_MemoryDeviceMappedAddressInfo_full(json_writer, info);
            );
        }
    );
}


void SMBIOS_JSON_add_MemoryDeviceMappedAddressInfo(JSONWriter* json_writer, const MemoryDeviceMappedAddressInfo* infos, size_t count)
{
    if (json_writer == NULL || (infos == NULL && count > 0))
        return;

    JSON_ADD_KEYWORD_LIST(json_writer, "memory_device_mapped_addresses",
        for (size_t i = 0; i < count; i++)
        {
            JSON_add_MemoryDeviceMappedAddressInfo_entry(json_writer, &infos[i]);
        }
    );
}
