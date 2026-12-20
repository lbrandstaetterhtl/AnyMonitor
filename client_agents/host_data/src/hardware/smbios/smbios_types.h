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
