#include "smbios_api.h"
#include "smbios_types.h"
#include "smbios_string.h"
#include "smbios.h"

#include "../../shared/read.h"


#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include "../../platform/windows/smbios_windows.h"
#elif defined(__linux__)
#include "../../platform/linux/smbios_linux.h"

#endif



static SMBiosHeader _SMBIOS_get_header(SMBiosData *data)
{
    size_t read_pos = data->read_pos;

    uint8_t type = data->table_data[read_pos];
    uint8_t length = data->table_data[read_pos + 1];
    uint16_t handle = read_u16(data->table_data + (read_pos + 2));

    SMBiosHeader header = {
        .type = type,
        .length = length,
        .handle = handle};


    return header;
}










static void _SMBIOS_copy_raw_struct_from_tables(
    void* dest,
    size_t dest_size,
    const SMBiosData* bios_data,
    SMBiosHeader header
)
{
    size_t copy_length = header.length;

    if (copy_length > dest_size)
        copy_length = dest_size;
        
    memset(dest, 0, dest_size);

    memcpy(
        dest,
        bios_data->table_data + bios_data->read_pos,
        copy_length
    );


}


//For laziness so I don't have to always write sizeof lmao
#define _SMBIOS_COPY_RAW(obj, data, header) \
    _SMBIOS_copy_raw_struct_from_tables(    \
        &(obj),                             \
        sizeof(obj),                        \
        (data),                              \
        (header)                            \
    )







typedef struct 
{
    size_t ram_info_amount;
    size_t bios_info_amount;
    size_t system_info_amount;
    size_t baseboard_info_amount;
    size_t chassis_info_amount;
    size_t cpu_info_amount;
    size_t cache_info_amount;
    size_t tpm_info_amount;
    size_t memory_controller_info_amount;
    size_t memory_module_info_amount;
    size_t port_connector_info_amount;
    size_t system_slot_info_amount;
    size_t onboard_device_info_amount;
    size_t oem_strings_info_amount;
    size_t system_config_info_amount;
    size_t firmware_language_info_amount;
    size_t group_associations_info_amount;
    size_t event_log_info_amount;
    size_t memory_array_info_amount;
    size_t memory_error_32_info_amount;
    size_t memory_array_mapped_address_info_amount;
    size_t memory_device_mapped_address_info_amount;
    size_t pointing_device_info_amount;
    size_t battery_info_amount;
    size_t system_reset_info_amount;
    size_t hardware_security_info_amount;
    size_t system_power_controls_info_amount;
    size_t voltage_probe_info_amount;
    size_t temperature_probe_info_amount;
    size_t current_probe_info_amount;
    size_t cooling_device_info_amount;
    size_t remote_access_info_amount;
    size_t system_boot_info_amount;
    size_t memory_error_64_info_amount;
    size_t management_device_info_amount;
    size_t management_device_component_info_amount;
    size_t management_device_threshold_info_amount;
    size_t memory_channel_info_amount;
    size_t ipmi_device_info_amount;
    size_t power_supply_info_amount;
    size_t additional_information_info_amount;
    size_t onboard_device_extended_info_amount;
    size_t firmware_inventory_info_amount;
    size_t string_property_info_amount;


} SMBiosFieldAmount;



//Count supported tables and validate singleton and variable-length structures.
static SMBiosApiResult _SMBIOS_get_field_stats(
    SMBiosData* bios_data,
    SMBiosFieldAmount* field_stats
)
{

    bios_data->read_pos = 0;


    while (bios_data->read_pos < bios_data->length)
    {
        size_t available_data_bytes =
        bios_data->length - bios_data->read_pos;

        if (available_data_bytes < SMBIOS_HEADER_SIZE)
            return SMBIOS_API_UNEXPECTED_BUFFER_END;

            

        SMBiosHeader header = _SMBIOS_get_header(bios_data);


        if (header.length < SMBIOS_HEADER_SIZE ||
            header.length > available_data_bytes)
                return SMBIOS_API_INVALID_TABLE_HEADER;
         
        

        SMBiosStringArea string_area;
        if (SMBIOS_get_string_area(bios_data, (bios_data->read_pos + header.length), &string_area) != 0)
            return SMBIOS_API_STRING_AREA_ERROR;
    
        
        if (header.type == SMBIOS_TYPE_END_OF_TABLE)
        {
            if (header.length != SMBIOS_HEADER_SIZE)
                return SMBIOS_API_INVALID_TABLE_HEADER;

            if (field_stats->bios_info_amount != 1 || field_stats->system_info_amount != 1)
                return SMBIOS_API_INVALID_TABLE;

            return SMBIOS_API_SUCCESS;
               
        }
        

        switch (header.type)
        {
        case SMBIOS_TYPE_RAM:
            field_stats->ram_info_amount += 1;
            break;
        
        case SMBIOS_TYPE_FIRMWARE:
            if (header.length < 0x12)
                return SMBIOS_API_INVALID_TABLE;
            if (++field_stats->bios_info_amount > 1)
                return SMBIOS_API_INVALID_TABLE;
            break;

        case SMBIOS_TYPE_SYSTEM:
            if (header.length < 0x08)
                return SMBIOS_API_INVALID_TABLE;
            if (++field_stats->system_info_amount > 1)
                return SMBIOS_API_INVALID_TABLE;
            break;

        case SMBIOS_TYPE_BASEBOARD:
            if (header.length < 0x08)
                return SMBIOS_API_INVALID_TABLE;
            if (header.length >= 0x0F &&
                (size_t)bios_data->table_data[bios_data->read_pos + 0x0E] * 2 > (size_t)header.length - 0x0F)
                return SMBIOS_API_INVALID_TABLE;
            field_stats->baseboard_info_amount++;
            break;

        case SMBIOS_TYPE_CHASSIS:
            if (header.length < 0x09)
                return SMBIOS_API_INVALID_TABLE;
            if (header.length == 0x14 && bios_data->table_data[bios_data->read_pos + 0x13] != 0)
                return SMBIOS_API_INVALID_TABLE;
            if (header.length >= 0x15)
            {
                size_t count = bios_data->table_data[bios_data->read_pos + 0x13];
                size_t record_length = bios_data->table_data[bios_data->read_pos + 0x14];
                if ((count > 0 && record_length == 0) || count * record_length > (size_t)header.length - 0x15)
                    return SMBIOS_API_INVALID_TABLE;
                if (count > 0 && record_length < 3 &&
                    (bios_data->major_version > 2 || (bios_data->major_version == 2 && bios_data->minor_version >= 4)))
                    return SMBIOS_API_INVALID_TABLE;
            }
            field_stats->chassis_info_amount++;
            break;

        case SMBIOS_TYPE_CPU:
            if (header.length < 0x1A)
                return SMBIOS_API_INVALID_TABLE;
            field_stats->cpu_info_amount++;
            break;

        case SMBIOS_TYPE_CACHE:
            if (header.length < 0x0F)
                return SMBIOS_API_INVALID_TABLE;
            field_stats->cache_info_amount++;
            break;

        case SMBIOS_TYPE_TPM_DEVICE:
            if (header.length < 0x1F)
                return SMBIOS_API_INVALID_TABLE;
            field_stats->tpm_info_amount++;
            break;
        
        case SMBIOS_TYPE_MEMORY_CONTROLLER:
            if (header.length < 15)
                return SMBIOS_API_INVALID_TABLE;
            if ((size_t)bios_data->table_data[bios_data->read_pos + 14] * 2 > (size_t)header.length - 15)
                return SMBIOS_API_INVALID_TABLE;
            field_stats->memory_controller_info_amount++;
            break;

        case SMBIOS_TYPE_MEMORY_MODULE:
            if (header.length < 12)
                return SMBIOS_API_INVALID_TABLE;
            field_stats->memory_module_info_amount++;
            break;

        case SMBIOS_TYPE_PORT_CONNECTOR:
            if (header.length < 9)
                return SMBIOS_API_INVALID_TABLE;
            field_stats->port_connector_info_amount++;
            break;

        case SMBIOS_TYPE_SYSTEM_SLOT:
            if (header.length < 12)
                return SMBIOS_API_INVALID_TABLE;
            if (header.length >= 19 && (size_t)bios_data->table_data[bios_data->read_pos + 18] * 5 > (size_t)header.length - 19)
                return SMBIOS_API_INVALID_TABLE;
            field_stats->system_slot_info_amount++;
            break;

        case SMBIOS_TYPE_ONBOARD_DEVICE:
            if (header.length < 4)
                return SMBIOS_API_INVALID_TABLE;
            if ((header.length - 4) % 2 != 0)
                return SMBIOS_API_INVALID_TABLE;
            field_stats->onboard_device_info_amount++;
            break;

        case SMBIOS_TYPE_OEM_STRINGS:
            if (header.length < 5)
                return SMBIOS_API_INVALID_TABLE;
            field_stats->oem_strings_info_amount++;
            break;

        case SMBIOS_TYPE_SYSTEM_CONFIG:
            if (header.length < 5)
                return SMBIOS_API_INVALID_TABLE;
            field_stats->system_config_info_amount++;
            break;

        case SMBIOS_TYPE_FIRMWARE_LANGUAGE:
            if (header.length < 22)
                return SMBIOS_API_INVALID_TABLE;
            field_stats->firmware_language_info_amount++;
            break;

        case SMBIOS_TYPE_GROUP_ASSOCIATIONS:
            if (header.length < 5)
                return SMBIOS_API_INVALID_TABLE;
            if ((header.length - 5) % 3 != 0)
                return SMBIOS_API_INVALID_TABLE;
            field_stats->group_associations_info_amount++;
            break;

        case SMBIOS_TYPE_SYSTEM_EVENT_LOG:
            if (header.length < 20)
                return SMBIOS_API_INVALID_TABLE;
            if (header.length >= 23 && ((bios_data->table_data[bios_data->read_pos + 21] > 0 && bios_data->table_data[bios_data->read_pos + 22] < 2) || (size_t)bios_data->table_data[bios_data->read_pos + 21] * bios_data->table_data[bios_data->read_pos + 22] > (size_t)header.length - 23))
                return SMBIOS_API_INVALID_TABLE;
            if (header.length == 22 && bios_data->table_data[bios_data->read_pos + 21] != 0)
                return SMBIOS_API_INVALID_TABLE;
            field_stats->event_log_info_amount++;
            break;

        case SMBIOS_TYPE_PHYSICAL_MEMORY_ARRAY:
            if (header.length < 15)
                return SMBIOS_API_INVALID_TABLE;
            field_stats->memory_array_info_amount++;
            break;

        case SMBIOS_TYPE_MEMORY_ERROR_32:
            if (header.length < 23)
                return SMBIOS_API_INVALID_TABLE;
            field_stats->memory_error_32_info_amount++;
            break;

        case SMBIOS_TYPE_MEMORY_ARRAY_MAPPED_ADDRESS:
            if (header.length < 15)
                return SMBIOS_API_INVALID_TABLE;
            field_stats->memory_array_mapped_address_info_amount++;
            break;

        case SMBIOS_TYPE_MEMORY_DEVICE_MAPPED_ADDRESS:
            if (header.length < 19)
                return SMBIOS_API_INVALID_TABLE;
            field_stats->memory_device_mapped_address_info_amount++;
            break;

        case SMBIOS_TYPE_POINTING_DEVICE:
            if (header.length < 7)
                return SMBIOS_API_INVALID_TABLE;
            field_stats->pointing_device_info_amount++;
            break;

        case SMBIOS_TYPE_BATTERY:
            if (header.length < 16)
                return SMBIOS_API_INVALID_TABLE;
            field_stats->battery_info_amount++;
            break;

        case SMBIOS_TYPE_SYSTEM_RESET:
            if (header.length < 13)
                return SMBIOS_API_INVALID_TABLE;
            if (++field_stats->system_reset_info_amount > 1)
                return SMBIOS_API_INVALID_TABLE;
            break;

        case SMBIOS_TYPE_HARDWARE_SECURITY:
            if (header.length < 5)
                return SMBIOS_API_INVALID_TABLE;
            if (++field_stats->hardware_security_info_amount > 1)
                return SMBIOS_API_INVALID_TABLE;
            break;

        case SMBIOS_TYPE_SYSTEM_POWER_CONTROLS:
            if (header.length < 9)
                return SMBIOS_API_INVALID_TABLE;
            if (++field_stats->system_power_controls_info_amount > 1)
                return SMBIOS_API_INVALID_TABLE;
            break;

        case SMBIOS_TYPE_VOLTAGE_PROBE:
            if (header.length < 20)
                return SMBIOS_API_INVALID_TABLE;
            field_stats->voltage_probe_info_amount++;
            break;

        case SMBIOS_TYPE_TEMPERATURE_PROBE:
            if (header.length < 20)
                return SMBIOS_API_INVALID_TABLE;
            field_stats->temperature_probe_info_amount++;
            break;

        case SMBIOS_TYPE_CURRENT_PROBE:
            if (header.length < 20)
                return SMBIOS_API_INVALID_TABLE;
            field_stats->current_probe_info_amount++;
            break;

        case SMBIOS_TYPE_COOLING_DEVICE:
            if (header.length < 12)
                return SMBIOS_API_INVALID_TABLE;
            field_stats->cooling_device_info_amount++;
            break;

        case SMBIOS_TYPE_REMOTE_ACCESS:
            if (header.length < 6)
                return SMBIOS_API_INVALID_TABLE;
            field_stats->remote_access_info_amount++;
            break;

        case SMBIOS_TYPE_SYSTEM_BOOT:
            if (header.length < 11)
                return SMBIOS_API_INVALID_TABLE;
            if (++field_stats->system_boot_info_amount > 1)
                return SMBIOS_API_INVALID_TABLE;
            break;

        case SMBIOS_TYPE_MEMORY_ERROR_64:
            if (header.length < 31)
                return SMBIOS_API_INVALID_TABLE;
            field_stats->memory_error_64_info_amount++;
            break;

        case SMBIOS_TYPE_MANAGEMENT_DEVICE:
            if (header.length < 11)
                return SMBIOS_API_INVALID_TABLE;
            field_stats->management_device_info_amount++;
            break;

        case SMBIOS_TYPE_MANAGEMENT_DEVICE_COMPONENT:
            if (header.length < 11)
                return SMBIOS_API_INVALID_TABLE;
            field_stats->management_device_component_info_amount++;
            break;

        case SMBIOS_TYPE_MANAGEMENT_DEVICE_THRESHOLD:
            if (header.length < 16)
                return SMBIOS_API_INVALID_TABLE;
            field_stats->management_device_threshold_info_amount++;
            break;

        case SMBIOS_TYPE_MEMORY_CHANNEL:
            if (header.length < 7)
                return SMBIOS_API_INVALID_TABLE;
            if ((size_t)bios_data->table_data[bios_data->read_pos + 6] * 3 > (size_t)header.length - 7)
                return SMBIOS_API_INVALID_TABLE;
            field_stats->memory_channel_info_amount++;
            break;

        case SMBIOS_TYPE_IPMI_DEVICE:
            if (header.length < 16)
                return SMBIOS_API_INVALID_TABLE;
            field_stats->ipmi_device_info_amount++;
            break;

        case SMBIOS_TYPE_POWER_SUPPLY:
            if (header.length < 16)
                return SMBIOS_API_INVALID_TABLE;
            field_stats->power_supply_info_amount++;
            break;

        case SMBIOS_TYPE_ADDITIONAL_INFORMATION:
            if (header.length < 11)
                return SMBIOS_API_INVALID_TABLE;
            {
                const uint8_t* table = bios_data->table_data + bios_data->read_pos;
                size_t offset = 5;
                for (size_t i = 0; i < table[4]; i++)
                {
                    if (offset >= header.length || table[offset] < 6 || table[offset] > (size_t)header.length - offset)
                        return SMBIOS_API_INVALID_TABLE;
                    offset += table[offset];
                }
                if (offset != header.length || table[4] == 0)
                    return SMBIOS_API_INVALID_TABLE;
            }
            field_stats->additional_information_info_amount++;
            break;

        case SMBIOS_TYPE_ONBOARD_DEVICE_EXTENDED:
            if (header.length < 11)
                return SMBIOS_API_INVALID_TABLE;
            field_stats->onboard_device_extended_info_amount++;
            break;

        case SMBIOS_TYPE_FIRMWARE_INVENTORY:
            if (header.length < 24)
                return SMBIOS_API_INVALID_TABLE;
            if ((size_t)bios_data->table_data[bios_data->read_pos + 23] * 2 > (size_t)header.length - 24)
                return SMBIOS_API_INVALID_TABLE;
            field_stats->firmware_inventory_info_amount++;
            break;

        case SMBIOS_TYPE_STRING_PROPERTY:
            if (header.length < 9)
                return SMBIOS_API_INVALID_TABLE;
            field_stats->string_property_info_amount++;
            break;

        default:
            break;
        }
        bios_data->read_pos += header.length;
        SMBIOS_skip_strings(bios_data, &string_area);


    }
    return SMBIOS_API_DID_NOT_FIND_END_TABLE;


    
}








static SMBiosParsedData* _SMBIOS_create_parsed_data(SMBiosFieldAmount field_stats)
{
    SMBiosParsedData* parsed_data = NULL;
    parsed_data = calloc(1, sizeof(SMBiosParsedData));
    if (parsed_data == NULL)
        return NULL;
    

    if (field_stats.ram_info_amount > 0)
    {
       parsed_data->ram_infos = calloc(
            field_stats.ram_info_amount,
            sizeof(RAMInfo)
       );
        if (parsed_data->ram_infos == NULL)
            goto cleanup;
    }

    parsed_data->bios_info = calloc(1, sizeof(BIOSInfo));
    if (parsed_data->bios_info == NULL)
        goto cleanup;

    parsed_data->system_info = calloc(1, sizeof(SystemInfo));
    if (parsed_data->system_info == NULL)
        goto cleanup;

    if (field_stats.baseboard_info_amount > 0)
    {
        parsed_data->baseboard_infos = calloc(field_stats.baseboard_info_amount, sizeof(BaseboardInfo));
        if (parsed_data->baseboard_infos == NULL)
            goto cleanup;
    }

    if (field_stats.chassis_info_amount > 0)
    {
        parsed_data->chassis_infos = calloc(field_stats.chassis_info_amount, sizeof(ChassisInfo));
        if (parsed_data->chassis_infos == NULL)
            goto cleanup;
    }

    if (field_stats.cpu_info_amount > 0)
    {
        parsed_data->cpu_infos = calloc(field_stats.cpu_info_amount, sizeof(CPUInfo));
        if (parsed_data->cpu_infos == NULL)
            goto cleanup;
    }

    if (field_stats.cache_info_amount > 0)
    {
        parsed_data->cache_infos = calloc(field_stats.cache_info_amount, sizeof(CacheInfo));
        if (parsed_data->cache_infos == NULL)
            goto cleanup;
    }

    if (field_stats.tpm_info_amount > 0)
    {
        parsed_data->tpm_infos = calloc(field_stats.tpm_info_amount, sizeof(TPMInfo));
        if (parsed_data->tpm_infos == NULL)
            goto cleanup;
    }

    

    
    if (field_stats.memory_controller_info_amount > 0)
    {
        parsed_data->memory_controller_infos = calloc(field_stats.memory_controller_info_amount, sizeof(MemoryControllerInfo));
        if (parsed_data->memory_controller_infos == NULL)
            goto cleanup;
    }

    if (field_stats.memory_module_info_amount > 0)
    {
        parsed_data->memory_module_infos = calloc(field_stats.memory_module_info_amount, sizeof(MemoryModuleInfo));
        if (parsed_data->memory_module_infos == NULL)
            goto cleanup;
    }

    if (field_stats.port_connector_info_amount > 0)
    {
        parsed_data->port_connector_infos = calloc(field_stats.port_connector_info_amount, sizeof(PortConnectorInfo));
        if (parsed_data->port_connector_infos == NULL)
            goto cleanup;
    }

    if (field_stats.system_slot_info_amount > 0)
    {
        parsed_data->system_slot_infos = calloc(field_stats.system_slot_info_amount, sizeof(SystemSlotInfo));
        if (parsed_data->system_slot_infos == NULL)
            goto cleanup;
    }

    if (field_stats.onboard_device_info_amount > 0)
    {
        parsed_data->onboard_device_infos = calloc(field_stats.onboard_device_info_amount, sizeof(OnboardDeviceInfo));
        if (parsed_data->onboard_device_infos == NULL)
            goto cleanup;
    }

    if (field_stats.oem_strings_info_amount > 0)
    {
        parsed_data->oem_strings_infos = calloc(field_stats.oem_strings_info_amount, sizeof(OEMStringsInfo));
        if (parsed_data->oem_strings_infos == NULL)
            goto cleanup;
    }

    if (field_stats.system_config_info_amount > 0)
    {
        parsed_data->system_config_infos = calloc(field_stats.system_config_info_amount, sizeof(SystemConfigInfo));
        if (parsed_data->system_config_infos == NULL)
            goto cleanup;
    }

    if (field_stats.firmware_language_info_amount > 0)
    {
        parsed_data->firmware_language_infos = calloc(field_stats.firmware_language_info_amount, sizeof(FirmwareLanguageInfo));
        if (parsed_data->firmware_language_infos == NULL)
            goto cleanup;
    }

    if (field_stats.group_associations_info_amount > 0)
    {
        parsed_data->group_associations_infos = calloc(field_stats.group_associations_info_amount, sizeof(GroupAssociationsInfo));
        if (parsed_data->group_associations_infos == NULL)
            goto cleanup;
    }

    if (field_stats.event_log_info_amount > 0)
    {
        parsed_data->event_log_infos = calloc(field_stats.event_log_info_amount, sizeof(EventLogInfo));
        if (parsed_data->event_log_infos == NULL)
            goto cleanup;
    }

    if (field_stats.memory_array_info_amount > 0)
    {
        parsed_data->memory_array_infos = calloc(field_stats.memory_array_info_amount, sizeof(MemoryArrayInfo));
        if (parsed_data->memory_array_infos == NULL)
            goto cleanup;
    }

    if (field_stats.memory_error_32_info_amount > 0)
    {
        parsed_data->memory_error_32_infos = calloc(field_stats.memory_error_32_info_amount, sizeof(MemoryError32Info));
        if (parsed_data->memory_error_32_infos == NULL)
            goto cleanup;
    }

    if (field_stats.memory_array_mapped_address_info_amount > 0)
    {
        parsed_data->memory_array_mapped_address_infos = calloc(field_stats.memory_array_mapped_address_info_amount, sizeof(MemoryArrayMappedAddressInfo));
        if (parsed_data->memory_array_mapped_address_infos == NULL)
            goto cleanup;
    }

    if (field_stats.memory_device_mapped_address_info_amount > 0)
    {
        parsed_data->memory_device_mapped_address_infos = calloc(field_stats.memory_device_mapped_address_info_amount, sizeof(MemoryDeviceMappedAddressInfo));
        if (parsed_data->memory_device_mapped_address_infos == NULL)
            goto cleanup;
    }

    if (field_stats.pointing_device_info_amount > 0)
    {
        parsed_data->pointing_device_infos = calloc(field_stats.pointing_device_info_amount, sizeof(PointingDeviceInfo));
        if (parsed_data->pointing_device_infos == NULL)
            goto cleanup;
    }

    if (field_stats.battery_info_amount > 0)
    {
        parsed_data->battery_infos = calloc(field_stats.battery_info_amount, sizeof(BatteryInfo));
        if (parsed_data->battery_infos == NULL)
            goto cleanup;
    }

    if (field_stats.system_reset_info_amount > 0)
    {
        parsed_data->system_reset_info = calloc(field_stats.system_reset_info_amount, sizeof(SystemResetInfo));
        if (parsed_data->system_reset_info == NULL)
            goto cleanup;
    }

    if (field_stats.hardware_security_info_amount > 0)
    {
        parsed_data->hardware_security_info = calloc(field_stats.hardware_security_info_amount, sizeof(HardwareSecurityInfo));
        if (parsed_data->hardware_security_info == NULL)
            goto cleanup;
    }

    if (field_stats.system_power_controls_info_amount > 0)
    {
        parsed_data->system_power_controls_info = calloc(field_stats.system_power_controls_info_amount, sizeof(SystemPowerControlsInfo));
        if (parsed_data->system_power_controls_info == NULL)
            goto cleanup;
    }

    if (field_stats.voltage_probe_info_amount > 0)
    {
        parsed_data->voltage_probe_infos = calloc(field_stats.voltage_probe_info_amount, sizeof(VoltageProbeInfo));
        if (parsed_data->voltage_probe_infos == NULL)
            goto cleanup;
    }

    if (field_stats.temperature_probe_info_amount > 0)
    {
        parsed_data->temperature_probe_infos = calloc(field_stats.temperature_probe_info_amount, sizeof(TemperatureProbeInfo));
        if (parsed_data->temperature_probe_infos == NULL)
            goto cleanup;
    }

    if (field_stats.current_probe_info_amount > 0)
    {
        parsed_data->current_probe_infos = calloc(field_stats.current_probe_info_amount, sizeof(CurrentProbeInfo));
        if (parsed_data->current_probe_infos == NULL)
            goto cleanup;
    }

    if (field_stats.cooling_device_info_amount > 0)
    {
        parsed_data->cooling_device_infos = calloc(field_stats.cooling_device_info_amount, sizeof(CoolingDeviceInfo));
        if (parsed_data->cooling_device_infos == NULL)
            goto cleanup;
    }

    if (field_stats.remote_access_info_amount > 0)
    {
        parsed_data->remote_access_infos = calloc(field_stats.remote_access_info_amount, sizeof(RemoteAccessInfo));
        if (parsed_data->remote_access_infos == NULL)
            goto cleanup;
    }

    if (field_stats.system_boot_info_amount > 0)
    {
        parsed_data->system_boot_info = calloc(field_stats.system_boot_info_amount, sizeof(SystemBootInfo));
        if (parsed_data->system_boot_info == NULL)
            goto cleanup;
    }

    if (field_stats.memory_error_64_info_amount > 0)
    {
        parsed_data->memory_error_64_infos = calloc(field_stats.memory_error_64_info_amount, sizeof(MemoryError64Info));
        if (parsed_data->memory_error_64_infos == NULL)
            goto cleanup;
    }

    if (field_stats.management_device_info_amount > 0)
    {
        parsed_data->management_device_infos = calloc(field_stats.management_device_info_amount, sizeof(ManagementDeviceInfo));
        if (parsed_data->management_device_infos == NULL)
            goto cleanup;
    }

    if (field_stats.management_device_component_info_amount > 0)
    {
        parsed_data->management_device_component_infos = calloc(field_stats.management_device_component_info_amount, sizeof(ManagementDeviceComponentInfo));
        if (parsed_data->management_device_component_infos == NULL)
            goto cleanup;
    }

    if (field_stats.management_device_threshold_info_amount > 0)
    {
        parsed_data->management_device_threshold_infos = calloc(field_stats.management_device_threshold_info_amount, sizeof(ManagementDeviceThresholdInfo));
        if (parsed_data->management_device_threshold_infos == NULL)
            goto cleanup;
    }

    if (field_stats.memory_channel_info_amount > 0)
    {
        parsed_data->memory_channel_infos = calloc(field_stats.memory_channel_info_amount, sizeof(MemoryChannelInfo));
        if (parsed_data->memory_channel_infos == NULL)
            goto cleanup;
    }

    if (field_stats.ipmi_device_info_amount > 0)
    {
        parsed_data->ipmi_device_infos = calloc(field_stats.ipmi_device_info_amount, sizeof(IPMIDeviceInfo));
        if (parsed_data->ipmi_device_infos == NULL)
            goto cleanup;
    }

    if (field_stats.power_supply_info_amount > 0)
    {
        parsed_data->power_supply_infos = calloc(field_stats.power_supply_info_amount, sizeof(PowerSupplyInfo));
        if (parsed_data->power_supply_infos == NULL)
            goto cleanup;
    }

    if (field_stats.additional_information_info_amount > 0)
    {
        parsed_data->additional_information_infos = calloc(field_stats.additional_information_info_amount, sizeof(AdditionalInformationInfo));
        if (parsed_data->additional_information_infos == NULL)
            goto cleanup;
    }

    if (field_stats.onboard_device_extended_info_amount > 0)
    {
        parsed_data->onboard_device_extended_infos = calloc(field_stats.onboard_device_extended_info_amount, sizeof(OnboardDeviceExtendedInfo));
        if (parsed_data->onboard_device_extended_infos == NULL)
            goto cleanup;
    }

    if (field_stats.firmware_inventory_info_amount > 0)
    {
        parsed_data->firmware_inventory_infos = calloc(field_stats.firmware_inventory_info_amount, sizeof(FirmwareInventoryInfo));
        if (parsed_data->firmware_inventory_infos == NULL)
            goto cleanup;
    }

    if (field_stats.string_property_info_amount > 0)
    {
        parsed_data->string_property_infos = calloc(field_stats.string_property_info_amount, sizeof(StringPropertyInfo));
        if (parsed_data->string_property_infos == NULL)
            goto cleanup;
    }

    return parsed_data;

    cleanup:
        SMBIOS_destroy_parsed_data(parsed_data);
        return NULL;
}







void SMBIOS_destroy_parsed_data(SMBiosParsedData* parsed_data)
{
    if (parsed_data == NULL)
        return;
    free(parsed_data->ram_infos);
    free(parsed_data->bios_info);
    free(parsed_data->system_info);
    free(parsed_data->baseboard_infos);
    free(parsed_data->chassis_infos);
    free(parsed_data->cpu_infos);
    free(parsed_data->cache_infos);
    free(parsed_data->tpm_infos);
    free(parsed_data->memory_controller_infos);
    free(parsed_data->memory_module_infos);
    free(parsed_data->port_connector_infos);
    free(parsed_data->system_slot_infos);
    free(parsed_data->onboard_device_infos);
    free(parsed_data->oem_strings_infos);
    free(parsed_data->system_config_infos);
    free(parsed_data->firmware_language_infos);
    free(parsed_data->group_associations_infos);
    free(parsed_data->event_log_infos);
    free(parsed_data->memory_array_infos);
    free(parsed_data->memory_error_32_infos);
    free(parsed_data->memory_array_mapped_address_infos);
    free(parsed_data->memory_device_mapped_address_infos);
    free(parsed_data->pointing_device_infos);
    free(parsed_data->battery_infos);
    free(parsed_data->system_reset_info);
    free(parsed_data->hardware_security_info);
    free(parsed_data->system_power_controls_info);
    free(parsed_data->voltage_probe_infos);
    free(parsed_data->temperature_probe_infos);
    free(parsed_data->current_probe_infos);
    free(parsed_data->cooling_device_infos);
    free(parsed_data->remote_access_infos);
    free(parsed_data->system_boot_info);
    free(parsed_data->memory_error_64_infos);
    free(parsed_data->management_device_infos);
    free(parsed_data->management_device_component_infos);
    free(parsed_data->management_device_threshold_infos);
    free(parsed_data->memory_channel_infos);
    free(parsed_data->ipmi_device_infos);
    free(parsed_data->power_supply_infos);
    free(parsed_data->additional_information_infos);
    free(parsed_data->onboard_device_extended_infos);
    free(parsed_data->firmware_inventory_infos);
    free(parsed_data->string_property_infos);

    free(parsed_data->raw_data);
    free(parsed_data);
}







SMBiosApiResult SMBIOS_get_parsed_data(SMBiosParsedData** dest_data, SMBiosDataDetailLevel detail_level)
{
//Don't care about detail level check since above the current max level of 2 (full) it is okay if full is read
    if (dest_data == NULL)
        return SMBIOS_API_INVALID_ARGUMENT;
    
    *dest_data = NULL;
        
    SMBiosParsedData* parsed_data = NULL;
    SMBiosApiResult last_return_code = SMBIOS_API_SUCCESS;


    // bios_data struct got malloced on heap -> don't forget to free!!
    SMBiosData *bios_data = SMBIOS_get_tables();
    if (bios_data == NULL)
        return SMBIOS_API_GET_TABLE_ERROR;

    SMBiosFieldAmount field_stats = {0};
    last_return_code = _SMBIOS_get_field_stats(bios_data, &field_stats);
    if (last_return_code != SMBIOS_API_SUCCESS)
    {
        goto cleanup;
    }
//Type 0 and Type 1 were already verified by _SMBIOS_get_field_stats.

    
    parsed_data = _SMBIOS_create_parsed_data(field_stats);
    if (parsed_data == NULL)
    {
        last_return_code = SMBIOS_API_PARSED_DATA_CREATION_ERROR;
        goto cleanup;
    }




// Make sure we start at the beginning. Also malloc doesn't initialize it
    bios_data->read_pos = 0;
    last_return_code = SMBIOS_API_DID_NOT_FIND_END_TABLE;
    
//LOOP
    while (bios_data->read_pos < bios_data->length)
    {
        size_t available_data_bytes = bios_data->length - bios_data->read_pos;
        if (available_data_bytes < SMBIOS_HEADER_SIZE)
        {
            last_return_code = SMBIOS_API_UNEXPECTED_BUFFER_END;
            goto cleanup;
        }
          

        // Get a copy of the header; read_pos remains at the start of the table.
        SMBiosHeader header = _SMBIOS_get_header(bios_data);
        if (header.length < SMBIOS_HEADER_SIZE)
        {
            last_return_code = SMBIOS_API_INVALID_TABLE_HEADER;
            goto cleanup;
        }

//Inclusive of header
        size_t formatted_length = header.length;
        if (formatted_length > available_data_bytes)
        {
            last_return_code = SMBIOS_API_UNEXPECTED_BUFFER_END;
            goto cleanup;
        }

        SMBiosStringArea string_area;
        if (SMBIOS_get_string_area(bios_data, (bios_data->read_pos + formatted_length), &string_area) != 0)
        {
            last_return_code = SMBIOS_API_STRING_AREA_ERROR;
            goto cleanup;
        }


        if (header.type == SMBIOS_TYPE_END_OF_TABLE)
        {
            if (header.length != SMBIOS_HEADER_SIZE || string_area.length != 2)
            {
                last_return_code = SMBIOS_API_INVALID_TABLE_HEADER;
                goto cleanup;
            }

            last_return_code = SMBIOS_API_SUCCESS;
            goto cleanup;
        }

        // MAIN Switch to map all header types
        switch (header.type)
        {

        case SMBIOS_TYPE_FIRMWARE:
        {
            SMBIOS_Struct_BIOSRaw bios_info_raw;
            _SMBIOS_COPY_RAW(bios_info_raw, bios_data, header);

            *parsed_data->bios_info =
                SMBIOS_get_bios_info(bios_data, &bios_info_raw, &string_area, detail_level);
            break;
        }

        case SMBIOS_TYPE_SYSTEM:
        {
            SMBIOS_Struct_SystemRaw system_info_raw;
            _SMBIOS_COPY_RAW(system_info_raw, bios_data, header);

            *parsed_data->system_info =
                SMBIOS_get_system_info(bios_data, &system_info_raw, &string_area, detail_level);
            break;
        }

        case SMBIOS_TYPE_BASEBOARD:
        {
            if (parsed_data->baseboard_count >= field_stats.baseboard_info_amount)
            {
                last_return_code = SMBIOS_API_INVALID_TABLE;
                goto cleanup;
            }

            SMBIOS_Struct_BaseboardRaw baseboard_info_raw;
            _SMBIOS_COPY_RAW(baseboard_info_raw, bios_data, header);

            parsed_data->baseboard_infos[parsed_data->baseboard_count] =
                SMBIOS_get_baseboard_info(bios_data, &baseboard_info_raw, &string_area, detail_level);
            parsed_data->baseboard_count++;
            break;
        }

        case SMBIOS_TYPE_CHASSIS:
        {
            if (parsed_data->chassis_count >= field_stats.chassis_info_amount)
            {
                last_return_code = SMBIOS_API_INVALID_TABLE;
                goto cleanup;
            }

            SMBIOS_Struct_ChassisRaw chassis_info_raw;
            _SMBIOS_COPY_RAW(chassis_info_raw, bios_data, header);

            parsed_data->chassis_infos[parsed_data->chassis_count] =
                SMBIOS_get_chassis_info(bios_data, &chassis_info_raw, &string_area, detail_level);
            parsed_data->chassis_count++;
            break;
        }

        case SMBIOS_TYPE_CPU:
        {
            if (parsed_data->cpu_count >= field_stats.cpu_info_amount)
            {
                last_return_code = SMBIOS_API_INVALID_TABLE;
                goto cleanup;
            }

            SMBIOS_Struct_ProcessorRaw cpu_info_raw;
            _SMBIOS_COPY_RAW(cpu_info_raw, bios_data, header);

            parsed_data->cpu_infos[parsed_data->cpu_count] =
                SMBIOS_get_cpu_info(bios_data, &cpu_info_raw, &string_area, detail_level);
            parsed_data->cpu_count++;
            break;
        }

        case SMBIOS_TYPE_CACHE:
        {
            if (parsed_data->cache_count >= field_stats.cache_info_amount)
            {
                last_return_code = SMBIOS_API_INVALID_TABLE;
                goto cleanup;
            }

            SMBIOS_Struct_CacheRaw cache_info_raw;
            _SMBIOS_COPY_RAW(cache_info_raw, bios_data, header);

            parsed_data->cache_infos[parsed_data->cache_count] =
                SMBIOS_get_cache_info(bios_data, &cache_info_raw, &string_area, detail_level);
            parsed_data->cache_count++;
            break;
        }

        case SMBIOS_TYPE_TPM_DEVICE:
        {
            if (parsed_data->tpm_count >= field_stats.tpm_info_amount)
            {
                last_return_code = SMBIOS_API_INVALID_TABLE;
                goto cleanup;
            }

            SMBIOS_Struct_TPMRaw tpm_info_raw;
            _SMBIOS_COPY_RAW(tpm_info_raw, bios_data, header);

            parsed_data->tpm_infos[parsed_data->tpm_count] =
                SMBIOS_get_tpm_info(bios_data, &tpm_info_raw, &string_area, detail_level);
            parsed_data->tpm_count++;
            break;
        }

        case SMBIOS_TYPE_MEMORY_CONTROLLER:
        {
            if (parsed_data->memory_controller_count >= field_stats.memory_controller_info_amount)
            {
                last_return_code = SMBIOS_API_INVALID_TABLE;
                goto cleanup;
            }

            SMBIOS_Struct_MemoryControllerRaw memory_controller_info_raw;
            _SMBIOS_COPY_RAW(memory_controller_info_raw, bios_data, header);

            parsed_data->memory_controller_infos[parsed_data->memory_controller_count] =
                SMBIOS_get_memory_controller_info(bios_data, &memory_controller_info_raw, &string_area, detail_level);
            parsed_data->memory_controller_count++;
            break;
        }

        case SMBIOS_TYPE_MEMORY_MODULE:
        {
            if (parsed_data->memory_module_count >= field_stats.memory_module_info_amount)
            {
                last_return_code = SMBIOS_API_INVALID_TABLE;
                goto cleanup;
            }

            SMBIOS_Struct_MemoryModuleRaw memory_module_info_raw;
            _SMBIOS_COPY_RAW(memory_module_info_raw, bios_data, header);

            parsed_data->memory_module_infos[parsed_data->memory_module_count] =
                SMBIOS_get_memory_module_info(bios_data, &memory_module_info_raw, &string_area, detail_level);
            parsed_data->memory_module_count++;
            break;
        }

        case SMBIOS_TYPE_PORT_CONNECTOR:
        {
            if (parsed_data->port_connector_count >= field_stats.port_connector_info_amount)
            {
                last_return_code = SMBIOS_API_INVALID_TABLE;
                goto cleanup;
            }

            SMBIOS_Struct_PortConnectorRaw port_connector_info_raw;
            _SMBIOS_COPY_RAW(port_connector_info_raw, bios_data, header);

            parsed_data->port_connector_infos[parsed_data->port_connector_count] =
                SMBIOS_get_port_connector_info(bios_data, &port_connector_info_raw, &string_area, detail_level);
            parsed_data->port_connector_count++;
            break;
        }

        case SMBIOS_TYPE_SYSTEM_SLOT:
        {
            if (parsed_data->system_slot_count >= field_stats.system_slot_info_amount)
            {
                last_return_code = SMBIOS_API_INVALID_TABLE;
                goto cleanup;
            }

            SMBIOS_Struct_SystemSlotRaw system_slot_info_raw;
            _SMBIOS_COPY_RAW(system_slot_info_raw, bios_data, header);

            parsed_data->system_slot_infos[parsed_data->system_slot_count] =
                SMBIOS_get_system_slot_info(bios_data, &system_slot_info_raw, &string_area, detail_level);
            parsed_data->system_slot_count++;
            break;
        }

        case SMBIOS_TYPE_ONBOARD_DEVICE:
        {
            if (parsed_data->onboard_device_count >= field_stats.onboard_device_info_amount)
            {
                last_return_code = SMBIOS_API_INVALID_TABLE;
                goto cleanup;
            }

            SMBIOS_Struct_OnboardDeviceRaw onboard_device_info_raw;
            _SMBIOS_COPY_RAW(onboard_device_info_raw, bios_data, header);

            parsed_data->onboard_device_infos[parsed_data->onboard_device_count] =
                SMBIOS_get_onboard_device_info(bios_data, &onboard_device_info_raw, &string_area, detail_level);
            parsed_data->onboard_device_count++;
            break;
        }

        case SMBIOS_TYPE_OEM_STRINGS:
        {
            if (parsed_data->oem_strings_count >= field_stats.oem_strings_info_amount)
            {
                last_return_code = SMBIOS_API_INVALID_TABLE;
                goto cleanup;
            }

            SMBIOS_Struct_OEMStringsRaw oem_strings_info_raw;
            _SMBIOS_COPY_RAW(oem_strings_info_raw, bios_data, header);

            parsed_data->oem_strings_infos[parsed_data->oem_strings_count] =
                SMBIOS_get_oem_strings_info(bios_data, &oem_strings_info_raw, &string_area, detail_level);
            parsed_data->oem_strings_count++;
            break;
        }

        case SMBIOS_TYPE_SYSTEM_CONFIG:
        {
            if (parsed_data->system_config_count >= field_stats.system_config_info_amount)
            {
                last_return_code = SMBIOS_API_INVALID_TABLE;
                goto cleanup;
            }

            SMBIOS_Struct_SystemConfigRaw system_config_info_raw;
            _SMBIOS_COPY_RAW(system_config_info_raw, bios_data, header);

            parsed_data->system_config_infos[parsed_data->system_config_count] =
                SMBIOS_get_system_config_info(bios_data, &system_config_info_raw, &string_area, detail_level);
            parsed_data->system_config_count++;
            break;
        }

        case SMBIOS_TYPE_FIRMWARE_LANGUAGE:
        {
            if (parsed_data->firmware_language_count >= field_stats.firmware_language_info_amount)
            {
                last_return_code = SMBIOS_API_INVALID_TABLE;
                goto cleanup;
            }

            SMBIOS_Struct_FirmwareLanguageRaw firmware_language_info_raw;
            _SMBIOS_COPY_RAW(firmware_language_info_raw, bios_data, header);

            parsed_data->firmware_language_infos[parsed_data->firmware_language_count] =
                SMBIOS_get_firmware_language_info(bios_data, &firmware_language_info_raw, &string_area, detail_level);
            parsed_data->firmware_language_count++;
            break;
        }

        case SMBIOS_TYPE_GROUP_ASSOCIATIONS:
        {
            if (parsed_data->group_associations_count >= field_stats.group_associations_info_amount)
            {
                last_return_code = SMBIOS_API_INVALID_TABLE;
                goto cleanup;
            }

            SMBIOS_Struct_GroupAssociationsRaw group_associations_info_raw;
            _SMBIOS_COPY_RAW(group_associations_info_raw, bios_data, header);

            parsed_data->group_associations_infos[parsed_data->group_associations_count] =
                SMBIOS_get_group_associations_info(bios_data, &group_associations_info_raw, &string_area, detail_level);
            parsed_data->group_associations_count++;
            break;
        }

        case SMBIOS_TYPE_SYSTEM_EVENT_LOG:
        {
            if (parsed_data->event_log_count >= field_stats.event_log_info_amount)
            {
                last_return_code = SMBIOS_API_INVALID_TABLE;
                goto cleanup;
            }

            SMBIOS_Struct_EventLogRaw event_log_info_raw;
            _SMBIOS_COPY_RAW(event_log_info_raw, bios_data, header);

            parsed_data->event_log_infos[parsed_data->event_log_count] =
                SMBIOS_get_event_log_info(bios_data, &event_log_info_raw, &string_area, detail_level);
            parsed_data->event_log_count++;
            break;
        }

        case SMBIOS_TYPE_PHYSICAL_MEMORY_ARRAY:
        {
            if (parsed_data->memory_array_count >= field_stats.memory_array_info_amount)
            {
                last_return_code = SMBIOS_API_INVALID_TABLE;
                goto cleanup;
            }

            SMBIOS_Struct_MemoryArrayRaw memory_array_info_raw;
            _SMBIOS_COPY_RAW(memory_array_info_raw, bios_data, header);

            parsed_data->memory_array_infos[parsed_data->memory_array_count] =
                SMBIOS_get_memory_array_info(bios_data, &memory_array_info_raw, &string_area, detail_level);
            parsed_data->memory_array_count++;
            break;
        }

        case SMBIOS_TYPE_MEMORY_ERROR_32:
        {
            if (parsed_data->memory_error_32_count >= field_stats.memory_error_32_info_amount)
            {
                last_return_code = SMBIOS_API_INVALID_TABLE;
                goto cleanup;
            }

            SMBIOS_Struct_MemoryError32Raw memory_error_32_info_raw;
            _SMBIOS_COPY_RAW(memory_error_32_info_raw, bios_data, header);

            parsed_data->memory_error_32_infos[parsed_data->memory_error_32_count] =
                SMBIOS_get_memory_error_32_info(bios_data, &memory_error_32_info_raw, &string_area, detail_level);
            parsed_data->memory_error_32_count++;
            break;
        }

        case SMBIOS_TYPE_MEMORY_ARRAY_MAPPED_ADDRESS:
        {
            if (parsed_data->memory_array_mapped_address_count >= field_stats.memory_array_mapped_address_info_amount)
            {
                last_return_code = SMBIOS_API_INVALID_TABLE;
                goto cleanup;
            }

            SMBIOS_Struct_MemoryArrayMappedAddressRaw memory_array_mapped_address_info_raw;
            _SMBIOS_COPY_RAW(memory_array_mapped_address_info_raw, bios_data, header);

            parsed_data->memory_array_mapped_address_infos[parsed_data->memory_array_mapped_address_count] =
                SMBIOS_get_memory_array_mapped_address_info(bios_data, &memory_array_mapped_address_info_raw, &string_area, detail_level);
            parsed_data->memory_array_mapped_address_count++;
            break;
        }

        case SMBIOS_TYPE_MEMORY_DEVICE_MAPPED_ADDRESS:
        {
            if (parsed_data->memory_device_mapped_address_count >= field_stats.memory_device_mapped_address_info_amount)
            {
                last_return_code = SMBIOS_API_INVALID_TABLE;
                goto cleanup;
            }

            SMBIOS_Struct_MemoryDeviceMappedAddressRaw memory_device_mapped_address_info_raw;
            _SMBIOS_COPY_RAW(memory_device_mapped_address_info_raw, bios_data, header);

            parsed_data->memory_device_mapped_address_infos[parsed_data->memory_device_mapped_address_count] =
                SMBIOS_get_memory_device_mapped_address_info(bios_data, &memory_device_mapped_address_info_raw, &string_area, detail_level);
            parsed_data->memory_device_mapped_address_count++;
            break;
        }

        case SMBIOS_TYPE_POINTING_DEVICE:
        {
            if (parsed_data->pointing_device_count >= field_stats.pointing_device_info_amount)
            {
                last_return_code = SMBIOS_API_INVALID_TABLE;
                goto cleanup;
            }

            SMBIOS_Struct_PointingDeviceRaw pointing_device_info_raw;
            _SMBIOS_COPY_RAW(pointing_device_info_raw, bios_data, header);

            parsed_data->pointing_device_infos[parsed_data->pointing_device_count] =
                SMBIOS_get_pointing_device_info(bios_data, &pointing_device_info_raw, &string_area, detail_level);
            parsed_data->pointing_device_count++;
            break;
        }

        case SMBIOS_TYPE_BATTERY:
        {
            if (parsed_data->battery_count >= field_stats.battery_info_amount)
            {
                last_return_code = SMBIOS_API_INVALID_TABLE;
                goto cleanup;
            }

            SMBIOS_Struct_BatteryRaw battery_info_raw;
            _SMBIOS_COPY_RAW(battery_info_raw, bios_data, header);

            parsed_data->battery_infos[parsed_data->battery_count] =
                SMBIOS_get_battery_info(bios_data, &battery_info_raw, &string_area, detail_level);
            parsed_data->battery_count++;
            break;
        }

        case SMBIOS_TYPE_SYSTEM_RESET:
        {
            SMBIOS_Struct_SystemResetRaw system_reset_info_raw;
            _SMBIOS_COPY_RAW(system_reset_info_raw, bios_data, header);

            *parsed_data->system_reset_info =
                SMBIOS_get_system_reset_info(bios_data, &system_reset_info_raw, &string_area, detail_level);
            break;
        }

        case SMBIOS_TYPE_HARDWARE_SECURITY:
        {
            SMBIOS_Struct_HardwareSecurityRaw hardware_security_info_raw;
            _SMBIOS_COPY_RAW(hardware_security_info_raw, bios_data, header);

            *parsed_data->hardware_security_info =
                SMBIOS_get_hardware_security_info(bios_data, &hardware_security_info_raw, &string_area, detail_level);
            break;
        }

        case SMBIOS_TYPE_SYSTEM_POWER_CONTROLS:
        {
            SMBIOS_Struct_SystemPowerControlsRaw system_power_controls_info_raw;
            _SMBIOS_COPY_RAW(system_power_controls_info_raw, bios_data, header);

            *parsed_data->system_power_controls_info =
                SMBIOS_get_system_power_controls_info(bios_data, &system_power_controls_info_raw, &string_area, detail_level);
            break;
        }

        case SMBIOS_TYPE_VOLTAGE_PROBE:
        {
            if (parsed_data->voltage_probe_count >= field_stats.voltage_probe_info_amount)
            {
                last_return_code = SMBIOS_API_INVALID_TABLE;
                goto cleanup;
            }

            SMBIOS_Struct_VoltageProbeRaw voltage_probe_info_raw;
            _SMBIOS_COPY_RAW(voltage_probe_info_raw, bios_data, header);

            parsed_data->voltage_probe_infos[parsed_data->voltage_probe_count] =
                SMBIOS_get_voltage_probe_info(bios_data, &voltage_probe_info_raw, &string_area, detail_level);
            parsed_data->voltage_probe_count++;
            break;
        }

        case SMBIOS_TYPE_TEMPERATURE_PROBE:
        {
            if (parsed_data->temperature_probe_count >= field_stats.temperature_probe_info_amount)
            {
                last_return_code = SMBIOS_API_INVALID_TABLE;
                goto cleanup;
            }

            SMBIOS_Struct_TemperatureProbeRaw temperature_probe_info_raw;
            _SMBIOS_COPY_RAW(temperature_probe_info_raw, bios_data, header);

            parsed_data->temperature_probe_infos[parsed_data->temperature_probe_count] =
                SMBIOS_get_temperature_probe_info(bios_data, &temperature_probe_info_raw, &string_area, detail_level);
            parsed_data->temperature_probe_count++;
            break;
        }

        case SMBIOS_TYPE_CURRENT_PROBE:
        {
            if (parsed_data->current_probe_count >= field_stats.current_probe_info_amount)
            {
                last_return_code = SMBIOS_API_INVALID_TABLE;
                goto cleanup;
            }

            SMBIOS_Struct_CurrentProbeRaw current_probe_info_raw;
            _SMBIOS_COPY_RAW(current_probe_info_raw, bios_data, header);

            parsed_data->current_probe_infos[parsed_data->current_probe_count] =
                SMBIOS_get_current_probe_info(bios_data, &current_probe_info_raw, &string_area, detail_level);
            parsed_data->current_probe_count++;
            break;
        }

        case SMBIOS_TYPE_COOLING_DEVICE:
        {
            if (parsed_data->cooling_device_count >= field_stats.cooling_device_info_amount)
            {
                last_return_code = SMBIOS_API_INVALID_TABLE;
                goto cleanup;
            }

            SMBIOS_Struct_CoolingDeviceRaw cooling_device_info_raw;
            _SMBIOS_COPY_RAW(cooling_device_info_raw, bios_data, header);

            parsed_data->cooling_device_infos[parsed_data->cooling_device_count] =
                SMBIOS_get_cooling_device_info(bios_data, &cooling_device_info_raw, &string_area, detail_level);
            parsed_data->cooling_device_count++;
            break;
        }

        case SMBIOS_TYPE_REMOTE_ACCESS:
        {
            if (parsed_data->remote_access_count >= field_stats.remote_access_info_amount)
            {
                last_return_code = SMBIOS_API_INVALID_TABLE;
                goto cleanup;
            }

            SMBIOS_Struct_RemoteAccessRaw remote_access_info_raw;
            _SMBIOS_COPY_RAW(remote_access_info_raw, bios_data, header);

            parsed_data->remote_access_infos[parsed_data->remote_access_count] =
                SMBIOS_get_remote_access_info(bios_data, &remote_access_info_raw, &string_area, detail_level);
            parsed_data->remote_access_count++;
            break;
        }

        case SMBIOS_TYPE_SYSTEM_BOOT:
        {
            SMBIOS_Struct_SystemBootRaw system_boot_info_raw;
            _SMBIOS_COPY_RAW(system_boot_info_raw, bios_data, header);

            *parsed_data->system_boot_info =
                SMBIOS_get_system_boot_info(bios_data, &system_boot_info_raw, &string_area, detail_level);
            break;
        }

        case SMBIOS_TYPE_MEMORY_ERROR_64:
        {
            if (parsed_data->memory_error_64_count >= field_stats.memory_error_64_info_amount)
            {
                last_return_code = SMBIOS_API_INVALID_TABLE;
                goto cleanup;
            }

            SMBIOS_Struct_MemoryError64Raw memory_error_64_info_raw;
            _SMBIOS_COPY_RAW(memory_error_64_info_raw, bios_data, header);

            parsed_data->memory_error_64_infos[parsed_data->memory_error_64_count] =
                SMBIOS_get_memory_error_64_info(bios_data, &memory_error_64_info_raw, &string_area, detail_level);
            parsed_data->memory_error_64_count++;
            break;
        }

        case SMBIOS_TYPE_MANAGEMENT_DEVICE:
        {
            if (parsed_data->management_device_count >= field_stats.management_device_info_amount)
            {
                last_return_code = SMBIOS_API_INVALID_TABLE;
                goto cleanup;
            }

            SMBIOS_Struct_ManagementDeviceRaw management_device_info_raw;
            _SMBIOS_COPY_RAW(management_device_info_raw, bios_data, header);

            parsed_data->management_device_infos[parsed_data->management_device_count] =
                SMBIOS_get_management_device_info(bios_data, &management_device_info_raw, &string_area, detail_level);
            parsed_data->management_device_count++;
            break;
        }

        case SMBIOS_TYPE_MANAGEMENT_DEVICE_COMPONENT:
        {
            if (parsed_data->management_device_component_count >= field_stats.management_device_component_info_amount)
            {
                last_return_code = SMBIOS_API_INVALID_TABLE;
                goto cleanup;
            }

            SMBIOS_Struct_ManagementDeviceComponentRaw management_device_component_info_raw;
            _SMBIOS_COPY_RAW(management_device_component_info_raw, bios_data, header);

            parsed_data->management_device_component_infos[parsed_data->management_device_component_count] =
                SMBIOS_get_management_device_component_info(bios_data, &management_device_component_info_raw, &string_area, detail_level);
            parsed_data->management_device_component_count++;
            break;
        }

        case SMBIOS_TYPE_MANAGEMENT_DEVICE_THRESHOLD:
        {
            if (parsed_data->management_device_threshold_count >= field_stats.management_device_threshold_info_amount)
            {
                last_return_code = SMBIOS_API_INVALID_TABLE;
                goto cleanup;
            }

            SMBIOS_Struct_ManagementDeviceThresholdRaw management_device_threshold_info_raw;
            _SMBIOS_COPY_RAW(management_device_threshold_info_raw, bios_data, header);

            parsed_data->management_device_threshold_infos[parsed_data->management_device_threshold_count] =
                SMBIOS_get_management_device_threshold_info(bios_data, &management_device_threshold_info_raw, &string_area, detail_level);
            parsed_data->management_device_threshold_count++;
            break;
        }

        case SMBIOS_TYPE_MEMORY_CHANNEL:
        {
            if (parsed_data->memory_channel_count >= field_stats.memory_channel_info_amount)
            {
                last_return_code = SMBIOS_API_INVALID_TABLE;
                goto cleanup;
            }

            SMBIOS_Struct_MemoryChannelRaw memory_channel_info_raw;
            _SMBIOS_COPY_RAW(memory_channel_info_raw, bios_data, header);

            parsed_data->memory_channel_infos[parsed_data->memory_channel_count] =
                SMBIOS_get_memory_channel_info(bios_data, &memory_channel_info_raw, &string_area, detail_level);
            parsed_data->memory_channel_count++;
            break;
        }

        case SMBIOS_TYPE_IPMI_DEVICE:
        {
            if (parsed_data->ipmi_device_count >= field_stats.ipmi_device_info_amount)
            {
                last_return_code = SMBIOS_API_INVALID_TABLE;
                goto cleanup;
            }

            SMBIOS_Struct_IPMIDeviceRaw ipmi_device_info_raw;
            _SMBIOS_COPY_RAW(ipmi_device_info_raw, bios_data, header);

            parsed_data->ipmi_device_infos[parsed_data->ipmi_device_count] =
                SMBIOS_get_ipmi_device_info(bios_data, &ipmi_device_info_raw, &string_area, detail_level);
            parsed_data->ipmi_device_count++;
            break;
        }

        case SMBIOS_TYPE_POWER_SUPPLY:
        {
            if (parsed_data->power_supply_count >= field_stats.power_supply_info_amount)
            {
                last_return_code = SMBIOS_API_INVALID_TABLE;
                goto cleanup;
            }

            SMBIOS_Struct_PowerSupplyRaw power_supply_info_raw;
            _SMBIOS_COPY_RAW(power_supply_info_raw, bios_data, header);

            parsed_data->power_supply_infos[parsed_data->power_supply_count] =
                SMBIOS_get_power_supply_info(bios_data, &power_supply_info_raw, &string_area, detail_level);
            parsed_data->power_supply_count++;
            break;
        }

        case SMBIOS_TYPE_ADDITIONAL_INFORMATION:
        {
            if (parsed_data->additional_information_count >= field_stats.additional_information_info_amount)
            {
                last_return_code = SMBIOS_API_INVALID_TABLE;
                goto cleanup;
            }

            SMBIOS_Struct_AdditionalInformationRaw additional_information_info_raw;
            _SMBIOS_COPY_RAW(additional_information_info_raw, bios_data, header);

            parsed_data->additional_information_infos[parsed_data->additional_information_count] =
                SMBIOS_get_additional_information_info(bios_data, &additional_information_info_raw, &string_area, detail_level);
            parsed_data->additional_information_count++;
            break;
        }

        case SMBIOS_TYPE_ONBOARD_DEVICE_EXTENDED:
        {
            if (parsed_data->onboard_device_extended_count >= field_stats.onboard_device_extended_info_amount)
            {
                last_return_code = SMBIOS_API_INVALID_TABLE;
                goto cleanup;
            }

            SMBIOS_Struct_OnboardDeviceExtendedRaw onboard_device_extended_info_raw;
            _SMBIOS_COPY_RAW(onboard_device_extended_info_raw, bios_data, header);

            parsed_data->onboard_device_extended_infos[parsed_data->onboard_device_extended_count] =
                SMBIOS_get_onboard_device_extended_info(bios_data, &onboard_device_extended_info_raw, &string_area, detail_level);
            parsed_data->onboard_device_extended_count++;
            break;
        }

        case SMBIOS_TYPE_FIRMWARE_INVENTORY:
        {
            if (parsed_data->firmware_inventory_count >= field_stats.firmware_inventory_info_amount)
            {
                last_return_code = SMBIOS_API_INVALID_TABLE;
                goto cleanup;
            }

            SMBIOS_Struct_FirmwareInventoryRaw firmware_inventory_info_raw;
            _SMBIOS_COPY_RAW(firmware_inventory_info_raw, bios_data, header);

            parsed_data->firmware_inventory_infos[parsed_data->firmware_inventory_count] =
                SMBIOS_get_firmware_inventory_info(bios_data, &firmware_inventory_info_raw, &string_area, detail_level);
            parsed_data->firmware_inventory_count++;
            break;
        }

        case SMBIOS_TYPE_STRING_PROPERTY:
        {
            if (parsed_data->string_property_count >= field_stats.string_property_info_amount)
            {
                last_return_code = SMBIOS_API_INVALID_TABLE;
                goto cleanup;
            }

            SMBIOS_Struct_StringPropertyRaw string_property_info_raw;
            _SMBIOS_COPY_RAW(string_property_info_raw, bios_data, header);

            parsed_data->string_property_infos[parsed_data->string_property_count] =
                SMBIOS_get_string_property_info(bios_data, &string_property_info_raw, &string_area, detail_level);
            parsed_data->string_property_count++;
            break;
        }

        case SMBIOS_TYPE_RAM:
        {

            if (parsed_data->ram_count >= field_stats.ram_info_amount)
            {
                last_return_code = SMBIOS_API_UNKNOWN_ERROR;
                goto cleanup;
            }
            
            SMBIOS_Struct_MemoryDeviceRaw ram_info_raw;
            _SMBIOS_COPY_RAW(ram_info_raw, bios_data, header);

            parsed_data->ram_infos[parsed_data->ram_count] = 
                SMBIOS_get_ram_info(bios_data, &ram_info_raw, &string_area, detail_level);

            parsed_data->ram_count++;
            break;
        }





// Every unsupported field gets skipped as default so I don't have to include everything
        default:
            break;
            
        }
 
    bios_data->read_pos += formatted_length;
    SMBIOS_skip_strings(bios_data, &string_area);
    }

// MAIN Switch statement end

// Uses the enum value of last_return_code (type of SMBIOSApiResult) to tell the user what happened
cleanup:

    if (last_return_code == SMBIOS_API_SUCCESS)
    {
        parsed_data->raw_data = bios_data;
        parsed_data->detail_level = detail_level >= SMBIOS_DATA_DETAIL_FULL ? SMBIOS_DATA_DETAIL_FULL :
            detail_level >= SMBIOS_DATA_DETAIL_DETAILED ? SMBIOS_DATA_DETAIL_DETAILED : SMBIOS_DATA_DETAIL_DEFAULT;


        *dest_data = parsed_data;
    }
    else
    {
        SMBIOS_destroy_parsed_data(parsed_data);
        free(bios_data);
    }

    return last_return_code;

}
