#ifndef SMBIOS_TYPE_TYPES_H
#define SMBIOS_TYPE_TYPES_H

//Header file for all supported SMBIOS fields
#include "type_structs/type_all_structs.h"
#include "smbios_string.h"
#include "smbios_api.h"

//Functions for all the types mapping functions and enum
//Makro for laziness. Every type uses the same concept to generate the parent Info Struct 
#define SMBIOS_DEFINE_GET_INFO(FUNCTION_NAME, INFO_TYPE, RAW_TYPE, TYPE_ID) \
INFO_TYPE FUNCTION_NAME(                                                 \
    SMBiosData* bios_data,                                               \
    RAW_TYPE* raw_info,                                                  \
    SMBiosStringArea* string_area,                                       \
    SMBiosDataDetailLevel detail_level                                  \
)                                                                        \
{                                                                        \
    INFO_TYPE info = {                                                   \
        .basic = SMBIOS_PARSE_TYPE_##TYPE_ID##_DEFAULT(                   \
            bios_data, raw_info, string_area                            \
        ),                                                               \
    };                                                                   \
                                                                         \
    if (detail_level >= SMBIOS_DATA_DETAIL_DETAILED)                      \
    {                                                                    \
        info.has_detailed_info = 1;                                      \
        info.detailed = SMBIOS_PARSE_TYPE_##TYPE_ID##_DETAILED(            \
            bios_data, raw_info, string_area                            \
        );                                                               \
    }                                                                    \
                                                                         \
    if (detail_level >= SMBIOS_DATA_DETAIL_FULL)                          \
    {                                                                    \
        info.has_full_info = 1;                                          \
        info.full = SMBIOS_PARSE_TYPE_##TYPE_ID##_FULL(                   \
            bios_data, raw_info, string_area                            \
        );                                                               \
    }                                                                    \
                                                                         \
    return info;                                                         \
}


BIOSInfo SMBIOS_get_bios_info(SMBiosData* bios_data, SMBIOS_Struct_BIOSRaw* raw_info, SMBiosStringArea* string_area, SMBiosDataDetailLevel detail_level);
SystemInfo SMBIOS_get_system_info(SMBiosData* bios_data, SMBIOS_Struct_SystemRaw* raw_info, SMBiosStringArea* string_area, SMBiosDataDetailLevel detail_level);
BaseboardInfo SMBIOS_get_baseboard_info(SMBiosData* bios_data, SMBIOS_Struct_BaseboardRaw* raw_info, SMBiosStringArea* string_area, SMBiosDataDetailLevel detail_level);
ChassisInfo SMBIOS_get_chassis_info(SMBiosData* bios_data, SMBIOS_Struct_ChassisRaw* raw_info, SMBiosStringArea* string_area, SMBiosDataDetailLevel detail_level);
CPUInfo SMBIOS_get_cpu_info(SMBiosData* bios_data, SMBIOS_Struct_ProcessorRaw* raw_info, SMBiosStringArea* string_area, SMBiosDataDetailLevel detail_level);
CacheInfo SMBIOS_get_cache_info(SMBiosData* bios_data, SMBIOS_Struct_CacheRaw* raw_info, SMBiosStringArea* string_area, SMBiosDataDetailLevel detail_level);
RAMInfo SMBIOS_get_ram_info(SMBiosData* bios_data, SMBIOS_Struct_MemoryDeviceRaw* raw_info, SMBiosStringArea* string_area, SMBiosDataDetailLevel detail_level);
TPMInfo SMBIOS_get_tpm_info(SMBiosData* bios_data, SMBIOS_Struct_TPMRaw* raw_info, SMBiosStringArea* string_area, SMBiosDataDetailLevel detail_level);


MemoryControllerInfo SMBIOS_get_memory_controller_info(SMBiosData* bios_data, SMBIOS_Struct_MemoryControllerRaw* raw_info, SMBiosStringArea* string_area, SMBiosDataDetailLevel detail_level);
MemoryModuleInfo SMBIOS_get_memory_module_info(SMBiosData* bios_data, SMBIOS_Struct_MemoryModuleRaw* raw_info, SMBiosStringArea* string_area, SMBiosDataDetailLevel detail_level);
PortConnectorInfo SMBIOS_get_port_connector_info(SMBiosData* bios_data, SMBIOS_Struct_PortConnectorRaw* raw_info, SMBiosStringArea* string_area, SMBiosDataDetailLevel detail_level);
SystemSlotInfo SMBIOS_get_system_slot_info(SMBiosData* bios_data, SMBIOS_Struct_SystemSlotRaw* raw_info, SMBiosStringArea* string_area, SMBiosDataDetailLevel detail_level);
OnboardDeviceInfo SMBIOS_get_onboard_device_info(SMBiosData* bios_data, SMBIOS_Struct_OnboardDeviceRaw* raw_info, SMBiosStringArea* string_area, SMBiosDataDetailLevel detail_level);
OEMStringsInfo SMBIOS_get_oem_strings_info(SMBiosData* bios_data, SMBIOS_Struct_OEMStringsRaw* raw_info, SMBiosStringArea* string_area, SMBiosDataDetailLevel detail_level);
SystemConfigInfo SMBIOS_get_system_config_info(SMBiosData* bios_data, SMBIOS_Struct_SystemConfigRaw* raw_info, SMBiosStringArea* string_area, SMBiosDataDetailLevel detail_level);
FirmwareLanguageInfo SMBIOS_get_firmware_language_info(SMBiosData* bios_data, SMBIOS_Struct_FirmwareLanguageRaw* raw_info, SMBiosStringArea* string_area, SMBiosDataDetailLevel detail_level);
GroupAssociationsInfo SMBIOS_get_group_associations_info(SMBiosData* bios_data, SMBIOS_Struct_GroupAssociationsRaw* raw_info, SMBiosStringArea* string_area, SMBiosDataDetailLevel detail_level);
EventLogInfo SMBIOS_get_event_log_info(SMBiosData* bios_data, SMBIOS_Struct_EventLogRaw* raw_info, SMBiosStringArea* string_area, SMBiosDataDetailLevel detail_level);
MemoryArrayInfo SMBIOS_get_memory_array_info(SMBiosData* bios_data, SMBIOS_Struct_MemoryArrayRaw* raw_info, SMBiosStringArea* string_area, SMBiosDataDetailLevel detail_level);
MemoryError32Info SMBIOS_get_memory_error_32_info(SMBiosData* bios_data, SMBIOS_Struct_MemoryError32Raw* raw_info, SMBiosStringArea* string_area, SMBiosDataDetailLevel detail_level);
MemoryArrayMappedAddressInfo SMBIOS_get_memory_array_mapped_address_info(SMBiosData* bios_data, SMBIOS_Struct_MemoryArrayMappedAddressRaw* raw_info, SMBiosStringArea* string_area, SMBiosDataDetailLevel detail_level);
MemoryDeviceMappedAddressInfo SMBIOS_get_memory_device_mapped_address_info(SMBiosData* bios_data, SMBIOS_Struct_MemoryDeviceMappedAddressRaw* raw_info, SMBiosStringArea* string_area, SMBiosDataDetailLevel detail_level);
PointingDeviceInfo SMBIOS_get_pointing_device_info(SMBiosData* bios_data, SMBIOS_Struct_PointingDeviceRaw* raw_info, SMBiosStringArea* string_area, SMBiosDataDetailLevel detail_level);
BatteryInfo SMBIOS_get_battery_info(SMBiosData* bios_data, SMBIOS_Struct_BatteryRaw* raw_info, SMBiosStringArea* string_area, SMBiosDataDetailLevel detail_level);
SystemResetInfo SMBIOS_get_system_reset_info(SMBiosData* bios_data, SMBIOS_Struct_SystemResetRaw* raw_info, SMBiosStringArea* string_area, SMBiosDataDetailLevel detail_level);
HardwareSecurityInfo SMBIOS_get_hardware_security_info(SMBiosData* bios_data, SMBIOS_Struct_HardwareSecurityRaw* raw_info, SMBiosStringArea* string_area, SMBiosDataDetailLevel detail_level);
SystemPowerControlsInfo SMBIOS_get_system_power_controls_info(SMBiosData* bios_data, SMBIOS_Struct_SystemPowerControlsRaw* raw_info, SMBiosStringArea* string_area, SMBiosDataDetailLevel detail_level);
VoltageProbeInfo SMBIOS_get_voltage_probe_info(SMBiosData* bios_data, SMBIOS_Struct_VoltageProbeRaw* raw_info, SMBiosStringArea* string_area, SMBiosDataDetailLevel detail_level);
TemperatureProbeInfo SMBIOS_get_temperature_probe_info(SMBiosData* bios_data, SMBIOS_Struct_TemperatureProbeRaw* raw_info, SMBiosStringArea* string_area, SMBiosDataDetailLevel detail_level);
CurrentProbeInfo SMBIOS_get_current_probe_info(SMBiosData* bios_data, SMBIOS_Struct_CurrentProbeRaw* raw_info, SMBiosStringArea* string_area, SMBiosDataDetailLevel detail_level);
CoolingDeviceInfo SMBIOS_get_cooling_device_info(SMBiosData* bios_data, SMBIOS_Struct_CoolingDeviceRaw* raw_info, SMBiosStringArea* string_area, SMBiosDataDetailLevel detail_level);
RemoteAccessInfo SMBIOS_get_remote_access_info(SMBiosData* bios_data, SMBIOS_Struct_RemoteAccessRaw* raw_info, SMBiosStringArea* string_area, SMBiosDataDetailLevel detail_level);
SystemBootInfo SMBIOS_get_system_boot_info(SMBiosData* bios_data, SMBIOS_Struct_SystemBootRaw* raw_info, SMBiosStringArea* string_area, SMBiosDataDetailLevel detail_level);
MemoryError64Info SMBIOS_get_memory_error_64_info(SMBiosData* bios_data, SMBIOS_Struct_MemoryError64Raw* raw_info, SMBiosStringArea* string_area, SMBiosDataDetailLevel detail_level);
ManagementDeviceInfo SMBIOS_get_management_device_info(SMBiosData* bios_data, SMBIOS_Struct_ManagementDeviceRaw* raw_info, SMBiosStringArea* string_area, SMBiosDataDetailLevel detail_level);
ManagementDeviceComponentInfo SMBIOS_get_management_device_component_info(SMBiosData* bios_data, SMBIOS_Struct_ManagementDeviceComponentRaw* raw_info, SMBiosStringArea* string_area, SMBiosDataDetailLevel detail_level);
ManagementDeviceThresholdInfo SMBIOS_get_management_device_threshold_info(SMBiosData* bios_data, SMBIOS_Struct_ManagementDeviceThresholdRaw* raw_info, SMBiosStringArea* string_area, SMBiosDataDetailLevel detail_level);
MemoryChannelInfo SMBIOS_get_memory_channel_info(SMBiosData* bios_data, SMBIOS_Struct_MemoryChannelRaw* raw_info, SMBiosStringArea* string_area, SMBiosDataDetailLevel detail_level);
IPMIDeviceInfo SMBIOS_get_ipmi_device_info(SMBiosData* bios_data, SMBIOS_Struct_IPMIDeviceRaw* raw_info, SMBiosStringArea* string_area, SMBiosDataDetailLevel detail_level);
PowerSupplyInfo SMBIOS_get_power_supply_info(SMBiosData* bios_data, SMBIOS_Struct_PowerSupplyRaw* raw_info, SMBiosStringArea* string_area, SMBiosDataDetailLevel detail_level);
AdditionalInformationInfo SMBIOS_get_additional_information_info(SMBiosData* bios_data, SMBIOS_Struct_AdditionalInformationRaw* raw_info, SMBiosStringArea* string_area, SMBiosDataDetailLevel detail_level);
OnboardDeviceExtendedInfo SMBIOS_get_onboard_device_extended_info(SMBiosData* bios_data, SMBIOS_Struct_OnboardDeviceExtendedRaw* raw_info, SMBiosStringArea* string_area, SMBiosDataDetailLevel detail_level);
FirmwareInventoryInfo SMBIOS_get_firmware_inventory_info(SMBiosData* bios_data, SMBIOS_Struct_FirmwareInventoryRaw* raw_info, SMBiosStringArea* string_area, SMBiosDataDetailLevel detail_level);
StringPropertyInfo SMBIOS_get_string_property_info(SMBiosData* bios_data, SMBIOS_Struct_StringPropertyRaw* raw_info, SMBiosStringArea* string_area, SMBiosDataDetailLevel detail_level);

//All values of the SMBiosHeader Type field mapping of the SMBIOS 3.10 standard
typedef enum
{
    SMBIOS_TYPE_FIRMWARE                    = 0,
    SMBIOS_TYPE_SYSTEM                      = 1,
    SMBIOS_TYPE_BASEBOARD                   = 2,
    SMBIOS_TYPE_CHASSIS                     = 3,
    SMBIOS_TYPE_CPU                         = 4,
    SMBIOS_TYPE_MEMORY_CONTROLLER           = 5,  // Obsolete
    SMBIOS_TYPE_MEMORY_MODULE               = 6,  // Obsolete
    SMBIOS_TYPE_CACHE                       = 7,
    SMBIOS_TYPE_PORT_CONNECTOR              = 8,
    SMBIOS_TYPE_SYSTEM_SLOT                 = 9,
    SMBIOS_TYPE_ONBOARD_DEVICE              = 10, // Obsolete
    SMBIOS_TYPE_OEM_STRINGS                 = 11,
    SMBIOS_TYPE_SYSTEM_CONFIG               = 12,
    SMBIOS_TYPE_FIRMWARE_LANGUAGE           = 13,
    SMBIOS_TYPE_GROUP_ASSOCIATIONS          = 14,
    SMBIOS_TYPE_SYSTEM_EVENT_LOG            = 15,
    SMBIOS_TYPE_PHYSICAL_MEMORY_ARRAY       = 16,
    SMBIOS_TYPE_RAM                         = 17,
    SMBIOS_TYPE_MEMORY_ERROR_32             = 18,
    SMBIOS_TYPE_MEMORY_ARRAY_MAPPED_ADDRESS = 19,
    SMBIOS_TYPE_MEMORY_DEVICE_MAPPED_ADDRESS = 20,
    SMBIOS_TYPE_POINTING_DEVICE             = 21,
    SMBIOS_TYPE_BATTERY                     = 22,
    SMBIOS_TYPE_SYSTEM_RESET                = 23,
    SMBIOS_TYPE_HARDWARE_SECURITY           = 24,
    SMBIOS_TYPE_SYSTEM_POWER_CONTROLS       = 25,
    SMBIOS_TYPE_VOLTAGE_PROBE               = 26,
    SMBIOS_TYPE_COOLING_DEVICE              = 27,
    SMBIOS_TYPE_TEMPERATURE_PROBE           = 28,
    SMBIOS_TYPE_CURRENT_PROBE               = 29,
    SMBIOS_TYPE_REMOTE_ACCESS               = 30,
    SMBIOS_TYPE_BIS_ENTRY_POINT             = 31,
    SMBIOS_TYPE_SYSTEM_BOOT                 = 32,
    SMBIOS_TYPE_MEMORY_ERROR_64             = 33,
    SMBIOS_TYPE_MANAGEMENT_DEVICE           = 34,
    SMBIOS_TYPE_MANAGEMENT_DEVICE_COMPONENT = 35,
    SMBIOS_TYPE_MANAGEMENT_DEVICE_THRESHOLD = 36,
    SMBIOS_TYPE_MEMORY_CHANNEL              = 37,
    SMBIOS_TYPE_IPMI_DEVICE                 = 38,
    SMBIOS_TYPE_POWER_SUPPLY                = 39,
    SMBIOS_TYPE_ADDITIONAL_INFORMATION      = 40,
    SMBIOS_TYPE_ONBOARD_DEVICE_EXTENDED     = 41,
    SMBIOS_TYPE_MANAGEMENT_HOST_INTERFACE   = 42,
    SMBIOS_TYPE_TPM_DEVICE                  = 43,
    SMBIOS_TYPE_CPU_ADDITIONAL_INFORMATION  = 44,
    SMBIOS_TYPE_FIRMWARE_INVENTORY          = 45,
    SMBIOS_TYPE_STRING_PROPERTY             = 46,

    // 47 - 125: Reserved

    SMBIOS_TYPE_INACTIVE                    = 126,
    SMBIOS_TYPE_END_OF_TABLE                = 127,

    // 128 - 255: OEM specific
    SMBIOS_TYPE_OEM_START                   = 128,
    SMBIOS_TYPE_OEM_END                     = 255

} SMBIOSType;



#endif
