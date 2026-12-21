#include "smbios_json_convert_functions.h"
#include "../../../shared/read.h"


static void JSON_add_SystemSlotInfo_default(JSONWriter* json_writer, const SystemSlotInfo* info)
{
    const SystemSlotInfoDefault* ptr = &info->basic;

    JSON_ADD_KEYWORD_STRING(json_writer, "slot_designation", ptr->slot_designation);
    JSON_ADD_KEYWORD_INT(json_writer, "slot_type", ptr->slot_type);
    JSON_ADD_KEYWORD_INT(json_writer, "slot_data_bus_width", ptr->slot_data_bus_width);
    JSON_ADD_KEYWORD_INT(json_writer, "current_usage", ptr->current_usage);
}


static void JSON_add_SystemSlotInfo_detailed(JSONWriter* json_writer, const SystemSlotInfo* info)
{
    const SystemSlotInfoDetailed* ptr = &info->detailed;

    JSON_ADD_KEYWORD_INT(json_writer, "slot_length", ptr->slot_length);
    JSON_ADD_KEYWORD_INT(json_writer, "slot_id", ptr->slot_id);
    JSON_ADD_KEYWORD_INT(json_writer, "segment_group", ptr->segment_group);
    JSON_ADD_KEYWORD_INT(json_writer, "bus_number", ptr->bus_number);
    JSON_ADD_KEYWORD_INT(json_writer, "data_bus_width", ptr->data_bus_width);
}


static void JSON_add_SystemSlotInfo_full(JSONWriter* json_writer, const SystemSlotInfo* info)
{
    const SystemSlotInfoFull* ptr = &info->full;

    JSON_ADD_KEYWORD_INT(json_writer, "handle", ptr->handle);
    JSON_ADD_KEYWORD_INT(json_writer, "slot_characteristics_1", ptr->slot_characteristics_1);
    JSON_ADD_KEYWORD_INT(json_writer, "slot_characteristics_2", ptr->slot_characteristics_2);
    JSON_ADD_KEYWORD_INT(json_writer, "device_function_raw", ptr->device_function_raw);
    JSON_ADD_KEYWORD_INT(json_writer, "peer_group_count", ptr->peer_group_count);
    if (ptr->peer_group_count < 0 || (ptr->peer_group_count > 0 && ptr->peer_groups == NULL))
    {
        JSON_ADD_KEYWORD_NULL(json_writer, "peer_groups");
    }
    else
    {
        JSON_ADD_KEYWORD_LIST(json_writer, "peer_groups",
            for (int32_t i = 0; i < ptr->peer_group_count; i++)
            {
                const uint8_t* peer = ptr->peer_groups + i * 5;
                JSON_ADD_DICTIONARY(json_writer,
                    JSON_ADD_KEYWORD_INT(json_writer, "segment_group", read_u16(peer));
                    JSON_ADD_KEYWORD_INT(json_writer, "bus_number", peer[2]);
                    JSON_ADD_KEYWORD_INT(json_writer, "device_function_raw", peer[3]);
                    JSON_ADD_KEYWORD_INT(json_writer, "data_bus_width", peer[4]);
                );
            }
        );
    }
    JSON_ADD_KEYWORD_INT(json_writer, "slot_information", ptr->slot_information);
    JSON_ADD_KEYWORD_INT(json_writer, "slot_physical_width", ptr->slot_physical_width);
    JSON_ADD_KEYWORD_INT(json_writer, "slot_pitch_hundredth_mm", ptr->slot_pitch_hundredth_mm);
    JSON_ADD_KEYWORD_INT(json_writer, "slot_height", ptr->slot_height);
}


static void JSON_add_SystemSlotInfo_entry(JSONWriter* json_writer, const SystemSlotInfo* info)
{
    JSON_ADD_DICTIONARY(json_writer,
        JSON_ADD_KEYWORD_DICTIONARY(json_writer, "default",
            JSON_add_SystemSlotInfo_default(json_writer, info);
        );

        if (info->has_detailed_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "detailed",
                JSON_add_SystemSlotInfo_detailed(json_writer, info);
            );
        }

        if (info->has_full_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "full",
                JSON_add_SystemSlotInfo_full(json_writer, info);
            );
        }
    );
}


void SMBIOS_JSON_add_SystemSlotInfo(JSONWriter* json_writer, const SystemSlotInfo* infos, size_t count)
{
    if (json_writer == NULL || (infos == NULL && count > 0))
        return;

    JSON_ADD_KEYWORD_LIST(json_writer, "system_slots",
        for (size_t i = 0; i < count; i++)
        {
            JSON_add_SystemSlotInfo_entry(json_writer, &infos[i]);
        }
    );
}
