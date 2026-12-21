#ifndef SMBIOS_API_H
#define SMBIOS_API_H

#include <stddef.h>
#include "type_structs/type_all_structs.h"

typedef enum 
{
    SMBIOS_DATA_DETAIL_DEFAULT = 0,
    SMBIOS_DATA_DETAIL_DETAILED = 1,
    SMBIOS_DATA_DETAIL_FULL = 2

} SMBiosDataDetailLevel;

typedef enum 
{
    SMBIOS_API_SUCCESS = 0,
    SMBIOS_API_INVALID_ARGUMENT,
    SMBIOS_API_PARSED_DATA_CREATION_ERROR,
    SMBIOS_API_GET_TABLE_ERROR,
    SMBIOS_API_INVALID_TABLE_HEADER,
    SMBIOS_API_INVALID_TABLE,
    SMBIOS_API_INVALID_STRING_END,
    SMBIOS_API_STRING_AREA_ERROR,
    SMBIOS_API_UNEXPECTED_BUFFER_END,
    SMBIOS_API_DID_NOT_FIND_END_TABLE,
    SMBIOS_API_JSON_WRITER_CREATION_ERROR,
    SMBIOS_API_UNKNOWN_ERROR
} SMBiosApiResult;


struct _SMBiosParsedData 
{
    size_t ram_count;
    RAMInfo* ram_infos;

//Only 1 must exist
    BIOSInfo* bios_info;

//Used to keep alive all strings, gets destroyed with this struct
    SMBiosData* raw_data;

    SMBiosDataDetailLevel detail_level;

    // Only 1 must exist, allocated and freed like bios_info.
    SystemInfo* system_info;

    size_t baseboard_count;
    BaseboardInfo* baseboard_infos;

    size_t chassis_count;
    ChassisInfo* chassis_infos;

    size_t cpu_count;
    CPUInfo* cpu_infos;

    size_t cache_count;
    CacheInfo* cache_infos;

    size_t tpm_count;
    TPMInfo* tpm_infos;

    size_t memory_controller_count;
    MemoryControllerInfo* memory_controller_infos;

    size_t memory_module_count;
    MemoryModuleInfo* memory_module_infos;

    size_t port_connector_count;
    PortConnectorInfo* port_connector_infos;

    size_t system_slot_count;
    SystemSlotInfo* system_slot_infos;

    size_t onboard_device_count;
    OnboardDeviceInfo* onboard_device_infos;

    size_t oem_strings_count;
    OEMStringsInfo* oem_strings_infos;

    size_t system_config_count;
    SystemConfigInfo* system_config_infos;

    size_t firmware_language_count;
    FirmwareLanguageInfo* firmware_language_infos;

    size_t group_associations_count;
    GroupAssociationsInfo* group_associations_infos;

    size_t event_log_count;
    EventLogInfo* event_log_infos;

    size_t memory_array_count;
    MemoryArrayInfo* memory_array_infos;

    size_t memory_error_32_count;
    MemoryError32Info* memory_error_32_infos;

    size_t memory_array_mapped_address_count;
    MemoryArrayMappedAddressInfo* memory_array_mapped_address_infos;

    size_t memory_device_mapped_address_count;
    MemoryDeviceMappedAddressInfo* memory_device_mapped_address_infos;

    size_t pointing_device_count;
    PointingDeviceInfo* pointing_device_infos;

    size_t battery_count;
    BatteryInfo* battery_infos;

    SystemResetInfo* system_reset_info;

    HardwareSecurityInfo* hardware_security_info;

    SystemPowerControlsInfo* system_power_controls_info;

    size_t voltage_probe_count;
    VoltageProbeInfo* voltage_probe_infos;

    size_t temperature_probe_count;
    TemperatureProbeInfo* temperature_probe_infos;

    size_t current_probe_count;
    CurrentProbeInfo* current_probe_infos;

    size_t cooling_device_count;
    CoolingDeviceInfo* cooling_device_infos;

    size_t remote_access_count;
    RemoteAccessInfo* remote_access_infos;

    SystemBootInfo* system_boot_info;

    size_t memory_error_64_count;
    MemoryError64Info* memory_error_64_infos;

    size_t management_device_count;
    ManagementDeviceInfo* management_device_infos;

    size_t management_device_component_count;
    ManagementDeviceComponentInfo* management_device_component_infos;

    size_t management_device_threshold_count;
    ManagementDeviceThresholdInfo* management_device_threshold_infos;

    size_t memory_channel_count;
    MemoryChannelInfo* memory_channel_infos;

    size_t ipmi_device_count;
    IPMIDeviceInfo* ipmi_device_infos;

    size_t power_supply_count;
    PowerSupplyInfo* power_supply_infos;

    size_t additional_information_count;
    AdditionalInformationInfo* additional_information_infos;

    size_t onboard_device_extended_count;
    OnboardDeviceExtendedInfo* onboard_device_extended_infos;

    size_t firmware_inventory_count;
    FirmwareInventoryInfo* firmware_inventory_infos;

    size_t string_property_count;
    StringPropertyInfo* string_property_infos;


};

typedef struct _SMBiosParsedData SMBiosParsedData;




void SMBIOS_destroy_parsed_data(SMBiosParsedData* parsed_data);

SMBiosApiResult SMBIOS_get_parsed_data(SMBiosParsedData** dest_data, SMBiosDataDetailLevel detail_level);

#endif
