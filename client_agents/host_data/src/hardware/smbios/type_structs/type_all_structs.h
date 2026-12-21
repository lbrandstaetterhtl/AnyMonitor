#ifndef TYPE_ALL_STRUCTS_H
#define TYPE_ALL_STRUCTS_H

#include <assert.h>

/*
------- ALL SUPPORTED SMBIOS FIELDS ---------
In this file all supported fields as structs get included.
Used for lazinnes and clean import on other files

All structs have all fields available of the SMBIOS 3.10 standard
Also checks if the structs are the defined size (padding is bad). Stops compiler if something isn't right
*/

#include "type_00_bios_struct.h"
#include "type_01_system_struct.h"
#include "type_02_baseboard_struct.h"
#include "type_03_chassis_struct.h"
#include "type_04_cpu_struct.h"
#include "type_07_cache_struct.h"
#include "type_43_tpm_struct.h"
#include "type_17_ram_struct.h"





#include "type_05_memory_controller_struct.h"
#include "type_06_memory_module_struct.h"
#include "type_08_port_connector_struct.h"
#include "type_09_system_slot_struct.h"
#include "type_10_onboard_device_struct.h"
#include "type_11_oem_strings_struct.h"
#include "type_12_system_config_struct.h"
#include "type_13_firmware_language_struct.h"
#include "type_14_group_associations_struct.h"
#include "type_15_event_log_struct.h"
#include "type_16_memory_array_struct.h"
#include "type_18_memory_error_32_struct.h"
#include "type_19_memory_array_mapped_address_struct.h"
#include "type_20_memory_device_mapped_address_struct.h"
#include "type_21_pointing_device_struct.h"
#include "type_22_battery_struct.h"
#include "type_23_system_reset_struct.h"
#include "type_24_hardware_security_struct.h"
#include "type_25_system_power_controls_struct.h"
#include "type_26_voltage_probe_struct.h"
#include "type_28_temperature_probe_struct.h"
#include "type_29_current_probe_struct.h"
#include "type_27_cooling_device_struct.h"
#include "type_30_remote_access_struct.h"
#include "type_32_system_boot_struct.h"
#include "type_33_memory_error_64_struct.h"
#include "type_34_management_device_struct.h"
#include "type_35_management_device_component_struct.h"
#include "type_36_management_device_threshold_struct.h"
#include "type_37_memory_channel_struct.h"
#include "type_38_ipmi_device_struct.h"
#include "type_39_power_supply_struct.h"
#include "type_40_additional_information_struct.h"
#include "type_41_onboard_device_extended_struct.h"
#include "type_45_firmware_inventory_struct.h"
#include "type_46_string_property_struct.h"

#endif
