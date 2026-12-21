#include "../type_structs/type_06_memory_module_struct.h"

#include "../smbios_string.h"
#include "../smbios_types.h"

#include "../../../shared/makros.h"

static int64_t _Get_module_size(int32_t raw_value, int enabled_size)
{
    if (raw_value < 0)
        return raw_value;
    int32_t size = raw_value & 0x7F;
    if (size == 0x7F)
        return 0;
    if (size == 0x7E)
        return enabled_size ? 0 : -1;
    if (size == 0x7D)
        return -1;
    if (size >= 43)
        return -3;
    return (int64_t)(UINT64_C(1) << size) * 1024 * 1024;
}


MemoryModuleInfoDefault SMBIOS_PARSE_TYPE_06_DEFAULT(
    SMBiosData* bios_data,
    SMBIOS_Struct_MemoryModuleRaw* memory_module_info_raw,
    SMBiosStringArea* string_area
)
{
    MemoryModuleInfoDefault memory_module_info_default = {0};

    (void)bios_data;

    memory_module_info_default.socket_designation = SMBIOS_GET_STRING(string_area, memory_module_info_raw, SMBIOS_Struct_MemoryModuleRaw, socket_designation);
    memory_module_info_default.current_speed_ns = SMBIOS_GET_FIELD_WITH_UNKNOWN(memory_module_info_raw, SMBIOS_Struct_MemoryModuleRaw, current_speed_ns, int32_t, 0);
    memory_module_info_default.installed_size_raw = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(memory_module_info_raw, SMBIOS_Struct_MemoryModuleRaw, installed_size_raw, int32_t, -2);
    memory_module_info_default.installed_size_bytes = _Get_module_size(memory_module_info_default.installed_size_raw, 0);

    return memory_module_info_default;
}


MemoryModuleInfoDetailed SMBIOS_PARSE_TYPE_06_DETAILED(
    SMBiosData* bios_data,
    SMBIOS_Struct_MemoryModuleRaw* memory_module_info_raw,
    SMBiosStringArea* string_area
)
{
    MemoryModuleInfoDetailed memory_module_info_detailed = {0};

    (void)bios_data;
    (void)string_area;

    memory_module_info_detailed.bank_connections_raw = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(memory_module_info_raw, SMBIOS_Struct_MemoryModuleRaw, bank_connections_raw, int32_t, -2);
    memory_module_info_detailed.enabled_size_raw = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(memory_module_info_raw, SMBIOS_Struct_MemoryModuleRaw, enabled_size_raw, int32_t, -2);
    memory_module_info_detailed.enabled_size_bytes = _Get_module_size(memory_module_info_detailed.enabled_size_raw, 1);

    return memory_module_info_detailed;
}


MemoryModuleInfoFull SMBIOS_PARSE_TYPE_06_FULL(
    SMBiosData* bios_data,
    SMBIOS_Struct_MemoryModuleRaw* memory_module_info_raw,
    SMBiosStringArea* string_area
)
{
    MemoryModuleInfoFull memory_module_info_full = {0};

    (void)bios_data;
    (void)string_area;

    memory_module_info_full.handle = memory_module_info_raw->header.handle;
    memory_module_info_full.current_memory_type = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(memory_module_info_raw, SMBIOS_Struct_MemoryModuleRaw, current_memory_type, int32_t, -2);
    memory_module_info_full.error_status = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(memory_module_info_raw, SMBIOS_Struct_MemoryModuleRaw, error_status, int32_t, -2);

    return memory_module_info_full;
}

SMBIOS_DEFINE_GET_INFO(SMBIOS_get_memory_module_info, MemoryModuleInfo, SMBIOS_Struct_MemoryModuleRaw, 06)
