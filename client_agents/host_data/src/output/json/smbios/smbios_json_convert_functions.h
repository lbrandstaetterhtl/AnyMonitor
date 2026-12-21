#ifndef SMBIOS_JSON_CONVERT_FUNCTIONS_H
#define SMBIOS_JSON_CONVERT_FUNCTIONS_H

#include "../json.h"
#include "../../../hardware/smbios/type_structs/type_all_structs.h"

void SMBIOS_JSON_add_RAMInfo(
    JSONWriter* json_writer,
    const RAMInfo* ram_info,
    size_t ram_info_count
);

void SMBIOS_JSON_add_BIOSInfo(JSONWriter* json_writer, const BIOSInfo* info);

void SMBIOS_JSON_add_SystemInfo(JSONWriter* json_writer, const SystemInfo* info);

void SMBIOS_JSON_add_BaseboardInfo(JSONWriter* json_writer, const BaseboardInfo* info, size_t count);

void SMBIOS_JSON_add_ChassisInfo(JSONWriter* json_writer, const ChassisInfo* info, size_t count);

void SMBIOS_JSON_add_CPUInfo(JSONWriter* json_writer, const CPUInfo* info, size_t count);

void SMBIOS_JSON_add_CacheInfo(JSONWriter* json_writer, const CacheInfo* info, size_t count);

void SMBIOS_JSON_add_TPMInfo(JSONWriter* json_writer, const TPMInfo* info, size_t count);

void SMBIOS_JSON_add_MemoryControllerInfo(JSONWriter* json_writer, const MemoryControllerInfo* info, size_t count);
void SMBIOS_JSON_add_MemoryModuleInfo(JSONWriter* json_writer, const MemoryModuleInfo* info, size_t count);
void SMBIOS_JSON_add_PortConnectorInfo(JSONWriter* json_writer, const PortConnectorInfo* info, size_t count);
void SMBIOS_JSON_add_SystemSlotInfo(JSONWriter* json_writer, const SystemSlotInfo* info, size_t count);
void SMBIOS_JSON_add_OnboardDeviceInfo(JSONWriter* json_writer, const OnboardDeviceInfo* info, size_t count);
void SMBIOS_JSON_add_OEMStringsInfo(JSONWriter* json_writer, const OEMStringsInfo* info, size_t count);
void SMBIOS_JSON_add_SystemConfigInfo(JSONWriter* json_writer, const SystemConfigInfo* info, size_t count);
void SMBIOS_JSON_add_FirmwareLanguageInfo(JSONWriter* json_writer, const FirmwareLanguageInfo* info, size_t count);
void SMBIOS_JSON_add_GroupAssociationsInfo(JSONWriter* json_writer, const GroupAssociationsInfo* info, size_t count);
void SMBIOS_JSON_add_EventLogInfo(JSONWriter* json_writer, const EventLogInfo* info, size_t count);
void SMBIOS_JSON_add_MemoryArrayInfo(JSONWriter* json_writer, const MemoryArrayInfo* info, size_t count);
void SMBIOS_JSON_add_MemoryError32Info(JSONWriter* json_writer, const MemoryError32Info* info, size_t count);
void SMBIOS_JSON_add_MemoryArrayMappedAddressInfo(JSONWriter* json_writer, const MemoryArrayMappedAddressInfo* info, size_t count);
void SMBIOS_JSON_add_MemoryDeviceMappedAddressInfo(JSONWriter* json_writer, const MemoryDeviceMappedAddressInfo* info, size_t count);
void SMBIOS_JSON_add_PointingDeviceInfo(JSONWriter* json_writer, const PointingDeviceInfo* info, size_t count);
void SMBIOS_JSON_add_BatteryInfo(JSONWriter* json_writer, const BatteryInfo* info, size_t count);
void SMBIOS_JSON_add_SystemResetInfo(JSONWriter* json_writer, const SystemResetInfo* info);
void SMBIOS_JSON_add_HardwareSecurityInfo(JSONWriter* json_writer, const HardwareSecurityInfo* info);
void SMBIOS_JSON_add_SystemPowerControlsInfo(JSONWriter* json_writer, const SystemPowerControlsInfo* info);
void SMBIOS_JSON_add_VoltageProbeInfo(JSONWriter* json_writer, const VoltageProbeInfo* info, size_t count);
void SMBIOS_JSON_add_TemperatureProbeInfo(JSONWriter* json_writer, const TemperatureProbeInfo* info, size_t count);
void SMBIOS_JSON_add_CurrentProbeInfo(JSONWriter* json_writer, const CurrentProbeInfo* info, size_t count);
void SMBIOS_JSON_add_CoolingDeviceInfo(JSONWriter* json_writer, const CoolingDeviceInfo* info, size_t count);
void SMBIOS_JSON_add_RemoteAccessInfo(JSONWriter* json_writer, const RemoteAccessInfo* info, size_t count);
void SMBIOS_JSON_add_SystemBootInfo(JSONWriter* json_writer, const SystemBootInfo* info);
void SMBIOS_JSON_add_MemoryError64Info(JSONWriter* json_writer, const MemoryError64Info* info, size_t count);
void SMBIOS_JSON_add_ManagementDeviceInfo(JSONWriter* json_writer, const ManagementDeviceInfo* info, size_t count);
void SMBIOS_JSON_add_ManagementDeviceComponentInfo(JSONWriter* json_writer, const ManagementDeviceComponentInfo* info, size_t count);
void SMBIOS_JSON_add_ManagementDeviceThresholdInfo(JSONWriter* json_writer, const ManagementDeviceThresholdInfo* info, size_t count);
void SMBIOS_JSON_add_MemoryChannelInfo(JSONWriter* json_writer, const MemoryChannelInfo* info, size_t count);
void SMBIOS_JSON_add_IPMIDeviceInfo(JSONWriter* json_writer, const IPMIDeviceInfo* info, size_t count);
void SMBIOS_JSON_add_PowerSupplyInfo(JSONWriter* json_writer, const PowerSupplyInfo* info, size_t count);
void SMBIOS_JSON_add_AdditionalInformationInfo(JSONWriter* json_writer, const AdditionalInformationInfo* info, size_t count);
void SMBIOS_JSON_add_OnboardDeviceExtendedInfo(JSONWriter* json_writer, const OnboardDeviceExtendedInfo* info, size_t count);
void SMBIOS_JSON_add_FirmwareInventoryInfo(JSONWriter* json_writer, const FirmwareInventoryInfo* info, size_t count);
void SMBIOS_JSON_add_StringPropertyInfo(JSONWriter* json_writer, const StringPropertyInfo* info, size_t count);

#endif
