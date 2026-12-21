#include "smbios_json_convert_functions.h"
#include "smbios_json_api.h"


static const char* SMBIOS_JSON_get_detail_string(
    SMBiosDataDetailLevel detail_level)
{
    switch (detail_level)
    {
        case SMBIOS_DATA_DETAIL_DEFAULT:
            return "default";

        case SMBIOS_DATA_DETAIL_DETAILED:
            return "detailed";

        case SMBIOS_DATA_DETAIL_FULL:
            return "full";

        default:
            return "unknown";
    }
}

static void SMBIOS_JSON_add_metadata(
    JSONWriter* json_writer,
    const SMBiosParsedData* parsed_data)
{
    const SMBiosData* raw_data = parsed_data->raw_data;

    JSON_ADD_KEYWORD_DICTIONARY(
        json_writer,
        "metadata",

        JSON_ADD_KEYWORD_STRING(json_writer,
            "title", "Hardware Inventory");

        JSON_ADD_KEYWORD_STRING(json_writer,
            "source", "SMBIOS");

        JSON_ADD_KEYWORD_INT(json_writer,
            "schema_version", SMBIOS_JSON_SCHEMA_VERSION);

        JSON_ADD_KEYWORD_STRING(json_writer,
            "detail_level",
            SMBIOS_JSON_get_detail_string(parsed_data->detail_level));


        JSON_ADD_KEYWORD_DICTIONARY(
            json_writer,
            "smbios",

            if (raw_data != NULL)
            {
                JSON_ADD_KEYWORD_INT(json_writer,
                    "major_version", raw_data->major_version);

                JSON_ADD_KEYWORD_INT(json_writer,
                    "minor_version", raw_data->minor_version);
            }
            else
            {
                JSON_ADD_KEYWORD_NULL(json_writer, "major_version");
                JSON_ADD_KEYWORD_NULL(json_writer, "minor_version");
            }

            JSON_ADD_KEYWORD_STRING(json_writer,
                "parser_specification", SMBIOS_SUPPORTED_VERSION_STRING);

            JSON_ADD_KEYWORD_LIST(
                json_writer,
                "supported_types",

                JSON_ADD_INT(json_writer, 0);
                JSON_ADD_INT(json_writer, 1);
                JSON_ADD_INT(json_writer, 2);
                JSON_ADD_INT(json_writer, 3);
                JSON_ADD_INT(json_writer, 4);
                JSON_ADD_INT(json_writer, 5);
                JSON_ADD_INT(json_writer, 6);
                JSON_ADD_INT(json_writer, 7);
                JSON_ADD_INT(json_writer, 8);
                JSON_ADD_INT(json_writer, 9);
                JSON_ADD_INT(json_writer, 10);
                JSON_ADD_INT(json_writer, 11);
                JSON_ADD_INT(json_writer, 12);
                JSON_ADD_INT(json_writer, 13);
                JSON_ADD_INT(json_writer, 14);
                JSON_ADD_INT(json_writer, 15);
                JSON_ADD_INT(json_writer, 16);
                JSON_ADD_INT(json_writer, 17);
                JSON_ADD_INT(json_writer, 18);
                JSON_ADD_INT(json_writer, 19);
                JSON_ADD_INT(json_writer, 20);
                JSON_ADD_INT(json_writer, 21);
                JSON_ADD_INT(json_writer, 22);
                JSON_ADD_INT(json_writer, 23);
                JSON_ADD_INT(json_writer, 24);
                JSON_ADD_INT(json_writer, 25);
                JSON_ADD_INT(json_writer, 26);
                JSON_ADD_INT(json_writer, 27);
                JSON_ADD_INT(json_writer, 28);
                JSON_ADD_INT(json_writer, 29);
                JSON_ADD_INT(json_writer, 30);
                JSON_ADD_INT(json_writer, 32);
                JSON_ADD_INT(json_writer, 33);
                JSON_ADD_INT(json_writer, 34);
                JSON_ADD_INT(json_writer, 35);
                JSON_ADD_INT(json_writer, 36);
                JSON_ADD_INT(json_writer, 37);
                JSON_ADD_INT(json_writer, 38);
                JSON_ADD_INT(json_writer, 39);
                JSON_ADD_INT(json_writer, 40);
                JSON_ADD_INT(json_writer, 41);
                JSON_ADD_INT(json_writer, 43);
                JSON_ADD_INT(json_writer, 45);
                JSON_ADD_INT(json_writer, 46);
            );
        );


        JSON_ADD_KEYWORD_DICTIONARY(
            json_writer,
            "value_definitions",

            JSON_ADD_KEYWORD_STRING(json_writer,
                "-1", "Unknown or invalid value. BIOS might not know what it is");

            JSON_ADD_KEYWORD_STRING(json_writer,
                "-2", "Field not present in SMBIOS structure. Major/Minor Version might not have this field");

            JSON_ADD_KEYWORD_STRING(json_writer,
                "-3", "Value exceeds supported integer range.");

            JSON_ADD_KEYWORD_STRING(json_writer,
                "null", "String unavailable");
        );
    );
}



SMBiosApiResult SMBIOS_JSON_convert_and_add_parsed_data_to_json(JSONWriter* json_writer, const SMBiosParsedData* parsed_data)
{
    if (json_writer == NULL || parsed_data == NULL)
        return SMBIOS_API_INVALID_ARGUMENT;

    if ((parsed_data->ram_count > 0 && parsed_data->ram_infos == NULL) ||
        (parsed_data->baseboard_count > 0 && parsed_data->baseboard_infos == NULL) ||
        (parsed_data->chassis_count > 0 && parsed_data->chassis_infos == NULL) ||
        (parsed_data->cpu_count > 0 && parsed_data->cpu_infos == NULL) ||
        (parsed_data->cache_count > 0 && parsed_data->cache_infos == NULL) ||
        (parsed_data->tpm_count > 0 && parsed_data->tpm_infos == NULL) ||
        (parsed_data->memory_controller_count > 0 && parsed_data->memory_controller_infos == NULL) ||
        (parsed_data->memory_module_count > 0 && parsed_data->memory_module_infos == NULL) ||
        (parsed_data->port_connector_count > 0 && parsed_data->port_connector_infos == NULL) ||
        (parsed_data->system_slot_count > 0 && parsed_data->system_slot_infos == NULL) ||
        (parsed_data->onboard_device_count > 0 && parsed_data->onboard_device_infos == NULL) ||
        (parsed_data->oem_strings_count > 0 && parsed_data->oem_strings_infos == NULL) ||
        (parsed_data->system_config_count > 0 && parsed_data->system_config_infos == NULL) ||
        (parsed_data->firmware_language_count > 0 && parsed_data->firmware_language_infos == NULL) ||
        (parsed_data->group_associations_count > 0 && parsed_data->group_associations_infos == NULL) ||
        (parsed_data->event_log_count > 0 && parsed_data->event_log_infos == NULL) ||
        (parsed_data->memory_array_count > 0 && parsed_data->memory_array_infos == NULL) ||
        (parsed_data->memory_error_32_count > 0 && parsed_data->memory_error_32_infos == NULL) ||
        (parsed_data->memory_array_mapped_address_count > 0 && parsed_data->memory_array_mapped_address_infos == NULL) ||
        (parsed_data->memory_device_mapped_address_count > 0 && parsed_data->memory_device_mapped_address_infos == NULL) ||
        (parsed_data->pointing_device_count > 0 && parsed_data->pointing_device_infos == NULL) ||
        (parsed_data->battery_count > 0 && parsed_data->battery_infos == NULL) ||
        (parsed_data->voltage_probe_count > 0 && parsed_data->voltage_probe_infos == NULL) ||
        (parsed_data->temperature_probe_count > 0 && parsed_data->temperature_probe_infos == NULL) ||
        (parsed_data->current_probe_count > 0 && parsed_data->current_probe_infos == NULL) ||
        (parsed_data->cooling_device_count > 0 && parsed_data->cooling_device_infos == NULL) ||
        (parsed_data->remote_access_count > 0 && parsed_data->remote_access_infos == NULL) ||
        (parsed_data->memory_error_64_count > 0 && parsed_data->memory_error_64_infos == NULL) ||
        (parsed_data->management_device_count > 0 && parsed_data->management_device_infos == NULL) ||
        (parsed_data->management_device_component_count > 0 && parsed_data->management_device_component_infos == NULL) ||
        (parsed_data->management_device_threshold_count > 0 && parsed_data->management_device_threshold_infos == NULL) ||
        (parsed_data->memory_channel_count > 0 && parsed_data->memory_channel_infos == NULL) ||
        (parsed_data->ipmi_device_count > 0 && parsed_data->ipmi_device_infos == NULL) ||
        (parsed_data->power_supply_count > 0 && parsed_data->power_supply_infos == NULL) ||
        (parsed_data->additional_information_count > 0 && parsed_data->additional_information_infos == NULL) ||
        (parsed_data->onboard_device_extended_count > 0 && parsed_data->onboard_device_extended_infos == NULL) ||
        (parsed_data->firmware_inventory_count > 0 && parsed_data->firmware_inventory_infos == NULL) ||
        (parsed_data->string_property_count > 0 && parsed_data->string_property_infos == NULL))
        return SMBIOS_API_INVALID_ARGUMENT;

    SMBIOS_JSON_add_BIOSInfo(json_writer, parsed_data->bios_info);
    SMBIOS_JSON_add_SystemInfo(json_writer, parsed_data->system_info);
    SMBIOS_JSON_add_BaseboardInfo(json_writer, parsed_data->baseboard_infos, parsed_data->baseboard_count);
    SMBIOS_JSON_add_ChassisInfo(json_writer, parsed_data->chassis_infos, parsed_data->chassis_count);
    SMBIOS_JSON_add_CPUInfo(json_writer, parsed_data->cpu_infos, parsed_data->cpu_count);
    SMBIOS_JSON_add_CacheInfo(json_writer, parsed_data->cache_infos, parsed_data->cache_count);
    SMBIOS_JSON_add_TPMInfo(json_writer, parsed_data->tpm_infos, parsed_data->tpm_count);

    SMBIOS_JSON_add_MemoryControllerInfo(json_writer, parsed_data->memory_controller_infos, parsed_data->memory_controller_count);
    SMBIOS_JSON_add_MemoryModuleInfo(json_writer, parsed_data->memory_module_infos, parsed_data->memory_module_count);
    SMBIOS_JSON_add_PortConnectorInfo(json_writer, parsed_data->port_connector_infos, parsed_data->port_connector_count);
    SMBIOS_JSON_add_SystemSlotInfo(json_writer, parsed_data->system_slot_infos, parsed_data->system_slot_count);
    SMBIOS_JSON_add_OnboardDeviceInfo(json_writer, parsed_data->onboard_device_infos, parsed_data->onboard_device_count);
    SMBIOS_JSON_add_OEMStringsInfo(json_writer, parsed_data->oem_strings_infos, parsed_data->oem_strings_count);
    SMBIOS_JSON_add_SystemConfigInfo(json_writer, parsed_data->system_config_infos, parsed_data->system_config_count);
    SMBIOS_JSON_add_FirmwareLanguageInfo(json_writer, parsed_data->firmware_language_infos, parsed_data->firmware_language_count);
    SMBIOS_JSON_add_GroupAssociationsInfo(json_writer, parsed_data->group_associations_infos, parsed_data->group_associations_count);
    SMBIOS_JSON_add_EventLogInfo(json_writer, parsed_data->event_log_infos, parsed_data->event_log_count);
    SMBIOS_JSON_add_MemoryArrayInfo(json_writer, parsed_data->memory_array_infos, parsed_data->memory_array_count);
    SMBIOS_JSON_add_MemoryError32Info(json_writer, parsed_data->memory_error_32_infos, parsed_data->memory_error_32_count);
    SMBIOS_JSON_add_MemoryArrayMappedAddressInfo(json_writer, parsed_data->memory_array_mapped_address_infos, parsed_data->memory_array_mapped_address_count);
    SMBIOS_JSON_add_MemoryDeviceMappedAddressInfo(json_writer, parsed_data->memory_device_mapped_address_infos, parsed_data->memory_device_mapped_address_count);
    SMBIOS_JSON_add_PointingDeviceInfo(json_writer, parsed_data->pointing_device_infos, parsed_data->pointing_device_count);
    SMBIOS_JSON_add_BatteryInfo(json_writer, parsed_data->battery_infos, parsed_data->battery_count);
    SMBIOS_JSON_add_SystemResetInfo(json_writer, parsed_data->system_reset_info);
    SMBIOS_JSON_add_HardwareSecurityInfo(json_writer, parsed_data->hardware_security_info);
    SMBIOS_JSON_add_SystemPowerControlsInfo(json_writer, parsed_data->system_power_controls_info);
    SMBIOS_JSON_add_VoltageProbeInfo(json_writer, parsed_data->voltage_probe_infos, parsed_data->voltage_probe_count);
    SMBIOS_JSON_add_TemperatureProbeInfo(json_writer, parsed_data->temperature_probe_infos, parsed_data->temperature_probe_count);
    SMBIOS_JSON_add_CurrentProbeInfo(json_writer, parsed_data->current_probe_infos, parsed_data->current_probe_count);
    SMBIOS_JSON_add_CoolingDeviceInfo(json_writer, parsed_data->cooling_device_infos, parsed_data->cooling_device_count);
    SMBIOS_JSON_add_RemoteAccessInfo(json_writer, parsed_data->remote_access_infos, parsed_data->remote_access_count);
    SMBIOS_JSON_add_SystemBootInfo(json_writer, parsed_data->system_boot_info);
    SMBIOS_JSON_add_MemoryError64Info(json_writer, parsed_data->memory_error_64_infos, parsed_data->memory_error_64_count);
    SMBIOS_JSON_add_ManagementDeviceInfo(json_writer, parsed_data->management_device_infos, parsed_data->management_device_count);
    SMBIOS_JSON_add_ManagementDeviceComponentInfo(json_writer, parsed_data->management_device_component_infos, parsed_data->management_device_component_count);
    SMBIOS_JSON_add_ManagementDeviceThresholdInfo(json_writer, parsed_data->management_device_threshold_infos, parsed_data->management_device_threshold_count);
    SMBIOS_JSON_add_MemoryChannelInfo(json_writer, parsed_data->memory_channel_infos, parsed_data->memory_channel_count);
    SMBIOS_JSON_add_IPMIDeviceInfo(json_writer, parsed_data->ipmi_device_infos, parsed_data->ipmi_device_count);
    SMBIOS_JSON_add_PowerSupplyInfo(json_writer, parsed_data->power_supply_infos, parsed_data->power_supply_count);
    SMBIOS_JSON_add_AdditionalInformationInfo(json_writer, parsed_data->additional_information_infos, parsed_data->additional_information_count);
    SMBIOS_JSON_add_OnboardDeviceExtendedInfo(json_writer, parsed_data->onboard_device_extended_infos, parsed_data->onboard_device_extended_count);
    SMBIOS_JSON_add_FirmwareInventoryInfo(json_writer, parsed_data->firmware_inventory_infos, parsed_data->firmware_inventory_count);
    SMBIOS_JSON_add_StringPropertyInfo(json_writer, parsed_data->string_property_infos, parsed_data->string_property_count);

    SMBIOS_JSON_add_RAMInfo(
        json_writer,
        parsed_data->ram_infos,
        parsed_data->ram_count
    );

    return SMBIOS_API_SUCCESS;
}


SMBiosApiResult SMBIOS_JSON_convert_and_export_parsed_data_to_json(const char* json_file, const SMBiosParsedData* parsed_data)
{
    if (json_file == NULL || parsed_data == NULL)
        return SMBIOS_API_INVALID_ARGUMENT;
    
    JSONWriter* json_writer = JSON_create(json_file, JSON_DEFAULT_INDEX_DEPTH);
    if (json_writer == NULL)
        return SMBIOS_API_JSON_WRITER_CREATION_ERROR;

    SMBIOS_JSON_add_metadata(json_writer, parsed_data);

    SMBiosApiResult result = SMBIOS_JSON_convert_and_add_parsed_data_to_json(
        json_writer,
        parsed_data
    );
    if (result != SMBIOS_API_SUCCESS)
    {
        JSON_finish_and_destroy(json_writer);
        return result;
    }
        

    JSON_finish_and_destroy(json_writer);
    return SMBIOS_API_SUCCESS;
}



SMBiosApiResult SMBIOS_JSON_get_parsed_data_and_convert_export_to_json(const char* json_file, SMBiosDataDetailLevel detail_level)
{
    if (json_file == NULL)
        return SMBIOS_API_INVALID_ARGUMENT;

 
    SMBiosParsedData* parsed_data = NULL;
    SMBiosApiResult result = SMBIOS_get_parsed_data(
        &parsed_data,
        detail_level
    );
    if (result != SMBIOS_API_SUCCESS)
        return result;
    
        
    
    result = SMBIOS_JSON_convert_and_export_parsed_data_to_json(json_file, parsed_data);
    SMBIOS_destroy_parsed_data(parsed_data);

    return result;

}
