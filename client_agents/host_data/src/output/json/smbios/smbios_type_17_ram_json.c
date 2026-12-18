#include "smbios_json_convert_functions.h"


static void JSON_add_RAMInfo_default(JSONWriter* json_writer, const RAMInfo* info)
{
    const RAMInfoDefault* ptr = &info->basic;

    JSON_ADD_KEYWORD_INT(json_writer, "installed_state", ptr->installed_state);
    JSON_ADD_KEYWORD_INT(json_writer, "capacity_bytes", ptr->capacity_bytes);
    JSON_ADD_KEYWORD_INT(json_writer, "speed_mt", ptr->speed_mt);
    JSON_ADD_KEYWORD_INT(json_writer, "configured_speed_mt", ptr->configured_speed_mt);

    JSON_ADD_KEYWORD_STRING(json_writer, "memory_type", ptr->memory_type);
    JSON_ADD_KEYWORD_STRING(json_writer, "device_locator", ptr->device_locator);
    
}






static void JSON_add_RAMInfo_detailed(JSONWriter* json_writer, const RAMInfo* info)
{
    const RAMInfoDetailed* ptr = &info->detailed;

    JSON_ADD_KEYWORD_STRING(json_writer, "manufacturer", ptr->manufacturer);
    JSON_ADD_KEYWORD_STRING(json_writer, "serial_number", ptr->serial_number);
    JSON_ADD_KEYWORD_STRING(json_writer, "asset_tag", ptr->asset_tag);
    JSON_ADD_KEYWORD_STRING(json_writer, "part_number", ptr->part_number);
    JSON_ADD_KEYWORD_STRING(json_writer, "bank_locator", ptr->bank_locator);
    JSON_ADD_KEYWORD_STRING(json_writer, "firmware_version", ptr->firmware_version);

    JSON_ADD_KEYWORD_STRING(json_writer, "form_factor", ptr->form_factor);
    JSON_ADD_KEYWORD_INT(json_writer, "ranks", ptr->ranks);

    JSON_ADD_KEYWORD_INT(json_writer, "total_width_bits", ptr->total_width_bits);
    JSON_ADD_KEYWORD_INT(json_writer, "data_width_bits", ptr->data_width_bits);

    JSON_ADD_KEYWORD_INT(json_writer, "minimum_voltage_mv", ptr->minimum_voltage_mv);
    JSON_ADD_KEYWORD_INT(json_writer, "maximum_voltage_mv", ptr->maximum_voltage_mv);
    JSON_ADD_KEYWORD_INT(json_writer, "configured_voltage_mv", ptr->configured_voltage_mv);
}






static void JSON_add_RAMInfo_full(JSONWriter* json_writer, const RAMInfo* info)
{
    const RAMInfoFull* ptr = &info->full;

    JSON_ADD_KEYWORD_INT(json_writer, "handle", ptr->handle);
    JSON_ADD_KEYWORD_INT(json_writer, "physical_memory_array_handle", ptr->physical_memory_array_handle);
    JSON_ADD_KEYWORD_INT(json_writer, "memory_error_information_handle", ptr->memory_error_information_handle);

    JSON_ADD_KEYWORD_INT(json_writer, "device_set", ptr->device_set);
    JSON_ADD_KEYWORD_INT(json_writer, "type_detail", ptr->type_detail);

    JSON_ADD_KEYWORD_STRING(json_writer, "memory_technology", ptr->memory_technology);
    JSON_ADD_KEYWORD_INT(json_writer, "memory_operating_mode_capability", ptr->memory_operating_mode_capability);

    JSON_ADD_KEYWORD_INT(json_writer, "non_volatile_size_bytes", ptr->non_volatile_size_bytes);
    JSON_ADD_KEYWORD_INT(json_writer, "volatile_size_bytes", ptr->volatile_size_bytes);
    JSON_ADD_KEYWORD_INT(json_writer, "cache_size_bytes", ptr->cache_size_bytes);
    JSON_ADD_KEYWORD_INT(json_writer, "logical_size_bytes", ptr->logical_size_bytes);

    JSON_ADD_KEYWORD_INT(json_writer, "module_manufacturer_id", ptr->module_manufacturer_id);
    JSON_ADD_KEYWORD_INT(json_writer, "module_product_id", ptr->module_product_id);

    JSON_ADD_KEYWORD_INT(json_writer, "memory_subsystem_controller_manufacturer_id", ptr->memory_subsystem_controller_manufacturer_id);
    JSON_ADD_KEYWORD_INT(json_writer, "memory_subsystem_controller_product_id", ptr->memory_subsystem_controller_product_id);

    JSON_ADD_KEYWORD_INT(json_writer, "pmic0_manufacturer_id", ptr->pmic0_manufacturer_id);
    JSON_ADD_KEYWORD_INT(json_writer, "pmic0_revision_number", ptr->pmic0_revision_number);

    JSON_ADD_KEYWORD_INT(json_writer, "rcd_manufacturer_id", ptr->rcd_manufacturer_id);
    JSON_ADD_KEYWORD_INT(json_writer, "rcd_revision_number", ptr->rcd_revision_number);
}




static void JSON_add_RAMInfo_entry(JSONWriter* json_writer, const RAMInfo* info)
{
    JSON_ADD_DICTIONARY(
        json_writer,

        JSON_ADD_KEYWORD_DICTIONARY(
            json_writer,
            "default",

            JSON_add_RAMInfo_default(json_writer, info);
        );

        if (info->has_detailed_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(
                json_writer,
                "detailed",

                JSON_add_RAMInfo_detailed(json_writer, info);
            );
        }

        if (info->has_full_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(
                json_writer,
                "full",

                JSON_add_RAMInfo_full(json_writer, info);
            );
        }
    );
}





void SMBIOS_JSON_add_RAMInfo(
    JSONWriter* json_writer,
    const RAMInfo* ram_info,
    size_t ram_info_count
)
{
    if (json_writer == NULL ||
        (ram_info == NULL && ram_info_count > 0))
    {
        return;
    }

    JSON_ADD_KEYWORD_LIST(
        json_writer,
        "memory_devices",

        for (size_t i = 0; i < ram_info_count; i++)
        {
            JSON_add_RAMInfo_entry(
                json_writer,
                &ram_info[i]
            );
        }
    );
}