#include "smbios_json_convert_functions.h"


static void JSON_add_EventLogInfo_default(JSONWriter* json_writer, const EventLogInfo* info)
{
    const EventLogInfoDefault* ptr = &info->basic;

    JSON_ADD_KEYWORD_INT(json_writer, "log_area_length_bytes", ptr->log_area_length_bytes);
    JSON_ADD_KEYWORD_INT(json_writer, "log_status_raw", ptr->log_status_raw);
}


static void JSON_add_EventLogInfo_detailed(JSONWriter* json_writer, const EventLogInfo* info)
{
    const EventLogInfoDetailed* ptr = &info->detailed;

    JSON_ADD_KEYWORD_INT(json_writer, "log_header_start_offset", ptr->log_header_start_offset);
    JSON_ADD_KEYWORD_INT(json_writer, "log_data_start_offset", ptr->log_data_start_offset);
    JSON_ADD_KEYWORD_INT(json_writer, "access_method", ptr->access_method);
    JSON_ADD_KEYWORD_INT(json_writer, "log_header_format", ptr->log_header_format);
}


static void JSON_add_EventLogInfo_full(JSONWriter* json_writer, const EventLogInfo* info)
{
    const EventLogInfoFull* ptr = &info->full;

    JSON_ADD_KEYWORD_INT(json_writer, "handle", ptr->handle);
    JSON_ADD_KEYWORD_INT(json_writer, "log_change_token", ptr->log_change_token);
    JSON_ADD_KEYWORD_INT(json_writer, "access_method_address_raw", ptr->access_method_address_raw);
    JSON_ADD_KEYWORD_INT(json_writer, "descriptor_count", ptr->descriptor_count);
    JSON_ADD_KEYWORD_INT(json_writer, "descriptor_length", ptr->descriptor_length);
    if (ptr->descriptor_count < 0 || (ptr->descriptor_count > 0 && ptr->descriptors == NULL))
    {
        JSON_ADD_KEYWORD_NULL(json_writer, "descriptors");
    }
    else
    {
        JSON_ADD_KEYWORD_LIST(json_writer, "descriptors",
            for (int32_t i = 0; i < ptr->descriptor_count; i++)
            {
                JSON_ADD_DICTIONARY(json_writer,
                    JSON_ADD_KEYWORD_INT(json_writer, "event_log_type", ptr->descriptors[i * ptr->descriptor_length]);
                    JSON_ADD_KEYWORD_INT(json_writer, "variable_data_format_type", ptr->descriptors[i * ptr->descriptor_length + 1]);
                    JSON_ADD_KEYWORD_LIST(json_writer, "raw_bytes",
                        for (int32_t j = 0; j < ptr->descriptor_length; j++)
                            JSON_ADD_INT(json_writer, ptr->descriptors[i * ptr->descriptor_length + j]);
                    );
                );
            }
        );
    }
}


static void JSON_add_EventLogInfo_entry(JSONWriter* json_writer, const EventLogInfo* info)
{
    JSON_ADD_DICTIONARY(json_writer,
        JSON_ADD_KEYWORD_DICTIONARY(json_writer, "default",
            JSON_add_EventLogInfo_default(json_writer, info);
        );

        if (info->has_detailed_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "detailed",
                JSON_add_EventLogInfo_detailed(json_writer, info);
            );
        }

        if (info->has_full_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "full",
                JSON_add_EventLogInfo_full(json_writer, info);
            );
        }
    );
}


void SMBIOS_JSON_add_EventLogInfo(JSONWriter* json_writer, const EventLogInfo* infos, size_t count)
{
    if (json_writer == NULL || (infos == NULL && count > 0))
        return;

    JSON_ADD_KEYWORD_LIST(json_writer, "system_event_logs",
        for (size_t i = 0; i < count; i++)
        {
            JSON_add_EventLogInfo_entry(json_writer, &infos[i]);
        }
    );
}
