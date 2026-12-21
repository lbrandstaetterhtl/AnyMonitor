#include "smbios_json_convert_functions.h"


static void JSON_add_PowerSupplyInfo_default(JSONWriter* json_writer, const PowerSupplyInfo* info)
{
    const PowerSupplyInfoDefault* ptr = &info->basic;

    JSON_ADD_KEYWORD_STRING(json_writer, "location", ptr->location);
    JSON_ADD_KEYWORD_STRING(json_writer, "device_name", ptr->device_name);
    JSON_ADD_KEYWORD_STRING(json_writer, "manufacturer", ptr->manufacturer);
    JSON_ADD_KEYWORD_STRING(json_writer, "model_part_number", ptr->model_part_number);
    JSON_ADD_KEYWORD_INT(json_writer, "max_power_capacity_w", ptr->max_power_capacity_w);
    JSON_ADD_KEYWORD_INT(json_writer, "present", ptr->present);
    JSON_ADD_KEYWORD_INT(json_writer, "status", ptr->status);
}


static void JSON_add_PowerSupplyInfo_detailed(JSONWriter* json_writer, const PowerSupplyInfo* info)
{
    const PowerSupplyInfoDetailed* ptr = &info->detailed;

    JSON_ADD_KEYWORD_INT(json_writer, "power_unit_group", ptr->power_unit_group);
    JSON_ADD_KEYWORD_STRING(json_writer, "serial_number", ptr->serial_number);
    JSON_ADD_KEYWORD_STRING(json_writer, "asset_tag", ptr->asset_tag);
    JSON_ADD_KEYWORD_STRING(json_writer, "revision_level", ptr->revision_level);
    JSON_ADD_KEYWORD_INT(json_writer, "hot_replaceable", ptr->hot_replaceable);
    JSON_ADD_KEYWORD_INT(json_writer, "unplugged", ptr->unplugged);
    JSON_ADD_KEYWORD_INT(json_writer, "input_voltage_range_switch", ptr->input_voltage_range_switch);
    JSON_ADD_KEYWORD_INT(json_writer, "power_supply_type", ptr->power_supply_type);
}


static void JSON_add_PowerSupplyInfo_full(JSONWriter* json_writer, const PowerSupplyInfo* info)
{
    const PowerSupplyInfoFull* ptr = &info->full;

    JSON_ADD_KEYWORD_INT(json_writer, "handle", ptr->handle);
    JSON_ADD_KEYWORD_INT(json_writer, "power_supply_characteristics", ptr->power_supply_characteristics);
    JSON_ADD_KEYWORD_INT(json_writer, "input_voltage_probe_handle", ptr->input_voltage_probe_handle);
    JSON_ADD_KEYWORD_INT(json_writer, "cooling_device_handle", ptr->cooling_device_handle);
    JSON_ADD_KEYWORD_INT(json_writer, "input_current_probe_handle", ptr->input_current_probe_handle);
}


static void JSON_add_PowerSupplyInfo_entry(JSONWriter* json_writer, const PowerSupplyInfo* info)
{
    JSON_ADD_DICTIONARY(json_writer,
        JSON_ADD_KEYWORD_DICTIONARY(json_writer, "default",
            JSON_add_PowerSupplyInfo_default(json_writer, info);
        );

        if (info->has_detailed_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "detailed",
                JSON_add_PowerSupplyInfo_detailed(json_writer, info);
            );
        }

        if (info->has_full_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "full",
                JSON_add_PowerSupplyInfo_full(json_writer, info);
            );
        }
    );
}


void SMBIOS_JSON_add_PowerSupplyInfo(JSONWriter* json_writer, const PowerSupplyInfo* infos, size_t count)
{
    if (json_writer == NULL || (infos == NULL && count > 0))
        return;

    JSON_ADD_KEYWORD_LIST(json_writer, "power_supplies",
        for (size_t i = 0; i < count; i++)
        {
            JSON_add_PowerSupplyInfo_entry(json_writer, &infos[i]);
        }
    );
}
