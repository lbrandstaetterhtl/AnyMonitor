#include "smbios_json_convert_functions.h"
#include "../../../shared/read.h"


static void JSON_add_MemoryChannelInfo_default(JSONWriter* json_writer, const MemoryChannelInfo* info)
{
    const MemoryChannelInfoDefault* ptr = &info->basic;

    JSON_ADD_KEYWORD_INT(json_writer, "channel_type", ptr->channel_type);
    JSON_ADD_KEYWORD_INT(json_writer, "maximum_channel_load", ptr->maximum_channel_load);
}


static void JSON_add_MemoryChannelInfo_detailed(JSONWriter* json_writer, const MemoryChannelInfo* info)
{
    const MemoryChannelInfoDetailed* ptr = &info->detailed;

    JSON_ADD_KEYWORD_INT(json_writer, "memory_device_count", ptr->memory_device_count);
}


static void JSON_add_MemoryChannelInfo_full(JSONWriter* json_writer, const MemoryChannelInfo* info)
{
    const MemoryChannelInfoFull* ptr = &info->full;

    JSON_ADD_KEYWORD_INT(json_writer, "handle", ptr->handle);

    if (ptr->memory_device_count < 0 || (ptr->memory_device_count > 0 && ptr->devices == NULL))
    {
        JSON_ADD_KEYWORD_NULL(json_writer, "devices");
    }
    else
    {
        JSON_ADD_KEYWORD_LIST(json_writer, "devices",
            for (int32_t i = 0; i < ptr->memory_device_count; i++)
            {
                JSON_ADD_DICTIONARY(json_writer,
                    JSON_ADD_KEYWORD_INT(json_writer, "load", ptr->devices[i * 3]);
                    JSON_ADD_KEYWORD_INT(json_writer, "handle", read_u16(ptr->devices + i * 3 + 1));
                );
            }
        );
    }
}


static void JSON_add_MemoryChannelInfo_entry(JSONWriter* json_writer, const MemoryChannelInfo* info)
{
    JSON_ADD_DICTIONARY(json_writer,
        JSON_ADD_KEYWORD_DICTIONARY(json_writer, "default",
            JSON_add_MemoryChannelInfo_default(json_writer, info);
        );

        if (info->has_detailed_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "detailed",
                JSON_add_MemoryChannelInfo_detailed(json_writer, info);
            );
        }

        if (info->has_full_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "full",
                JSON_add_MemoryChannelInfo_full(json_writer, info);
            );
        }
    );
}


void SMBIOS_JSON_add_MemoryChannelInfo(JSONWriter* json_writer, const MemoryChannelInfo* infos, size_t count)
{
    if (json_writer == NULL || (infos == NULL && count > 0))
        return;

    JSON_ADD_KEYWORD_LIST(json_writer, "memory_channels",
        for (size_t i = 0; i < count; i++)
        {
            JSON_add_MemoryChannelInfo_entry(json_writer, &infos[i]);
        }
    );
}
