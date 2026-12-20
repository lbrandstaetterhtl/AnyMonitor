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

#endif
