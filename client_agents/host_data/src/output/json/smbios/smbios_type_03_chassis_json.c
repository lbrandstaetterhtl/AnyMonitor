#include "smbios_json_convert_functions.h"

static void JSON_add_ChassisInfo_default(JSONWriter* json_writer, const ChassisInfo* info)
{
    const ChassisInfoDefault* ptr = &info->basic;

    JSON_ADD_KEYWORD_STRING(json_writer, "manufacturer", ptr->manufacturer);
    JSON_ADD_KEYWORD_STRING(json_writer, "chassis_type", ptr->chassis_type);
    JSON_ADD_KEYWORD_STRING(json_writer, "serial_number", ptr->serial_number);
    JSON_ADD_KEYWORD_STRING(json_writer, "asset_tag", ptr->asset_tag);
}


static void JSON_add_ChassisInfo_detailed(JSONWriter* json_writer, const ChassisInfo* info)
{
    const ChassisInfoDetailed* ptr = &info->detailed;

    JSON_ADD_KEYWORD_STRING(json_writer, "version", ptr->version);
    JSON_ADD_KEYWORD_INT(json_writer, "lock_present", ptr->lock_present);
    JSON_ADD_KEYWORD_INT(json_writer, "boot_up_state", ptr->boot_up_state);
    JSON_ADD_KEYWORD_INT(json_writer, "power_supply_state", ptr->power_supply_state);
    JSON_ADD_KEYWORD_INT(json_writer, "thermal_state", ptr->thermal_state);
    JSON_ADD_KEYWORD_INT(json_writer, "security_status", ptr->security_status);
    JSON_ADD_KEYWORD_INT(json_writer, "height_u", ptr->height_u);
    JSON_ADD_KEYWORD_INT(json_writer, "power_cords", ptr->power_cords);
    JSON_ADD_KEYWORD_STRING(json_writer, "sku_number", ptr->sku_number);
}


static void JSON_add_ChassisInfo_full(JSONWriter* json_writer, const ChassisInfo* info)
{
    const ChassisInfoFull* ptr = &info->full;

    JSON_ADD_KEYWORD_INT(json_writer, "handle", ptr->handle);
    JSON_ADD_KEYWORD_INT(json_writer, "chassis_type_id", ptr->chassis_type_id);
    JSON_ADD_KEYWORD_INT(json_writer, "oem_defined", ptr->oem_defined);
    JSON_ADD_KEYWORD_INT(json_writer, "contained_element_count", ptr->contained_element_count);
    JSON_ADD_KEYWORD_INT(json_writer, "contained_element_record_length", ptr->contained_element_record_length);
    if (ptr->contained_elements == NULL && ptr->contained_element_count != 0)
    {
        JSON_ADD_KEYWORD_NULL(json_writer, "contained_elements");
    }
    else
    {
        JSON_ADD_KEYWORD_LIST(json_writer, "contained_elements",
            for (int32_t i = 0; i < ptr->contained_element_count; i++)
            {
                const uint8_t* record = ptr->contained_elements + i * ptr->contained_element_record_length;
                JSON_ADD_DICTIONARY(json_writer,
                    if (ptr->contained_element_record_length >= 3)
                    {
                        JSON_ADD_KEYWORD_INT(json_writer, "type_select", record[0] >> 7);
                        JSON_ADD_KEYWORD_INT(json_writer, "type", record[0] & 0x7F);
                        JSON_ADD_KEYWORD_INT(json_writer, "minimum", record[1]);
                        JSON_ADD_KEYWORD_INT(json_writer, "maximum", record[2]);
                    }
                    JSON_ADD_KEYWORD_LIST(json_writer, "raw_bytes",
                        for (int32_t j = 0; j < ptr->contained_element_record_length; j++)
                            JSON_ADD_INT(json_writer, record[j]);
                    );
                );
            }
        );
    }
    JSON_ADD_KEYWORD_INT(json_writer, "rack_type", ptr->rack_type);
    JSON_ADD_KEYWORD_INT(json_writer, "rack_height", ptr->rack_height);
}


static void JSON_add_ChassisInfo_entry(JSONWriter* json_writer, const ChassisInfo* info)
{
    JSON_ADD_DICTIONARY(json_writer,
        JSON_ADD_KEYWORD_DICTIONARY(json_writer, "default",
            JSON_add_ChassisInfo_default(json_writer, info);
        );

        if (info->has_detailed_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "detailed",
                JSON_add_ChassisInfo_detailed(json_writer, info);
            );
        }

        if (info->has_full_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "full",
                JSON_add_ChassisInfo_full(json_writer, info);
            );
        }
    );
}


void SMBIOS_JSON_add_ChassisInfo(JSONWriter* json_writer, const ChassisInfo* infos, size_t count)
{
    if (json_writer == NULL || (infos == NULL && count > 0))
        return;

    JSON_ADD_KEYWORD_LIST(json_writer, "chassis",
        for (size_t i = 0; i < count; i++)
        {
            JSON_add_ChassisInfo_entry(json_writer, &infos[i]);
        }
    );
}
