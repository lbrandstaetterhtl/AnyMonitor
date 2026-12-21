#include "../type_structs/type_05_memory_controller_struct.h"

#include "../smbios_string.h"
#include "../smbios_types.h"

#include "../../../shared/makros.h"

static int64_t _Get_maximum_module_size(SMBIOS_Struct_MemoryControllerRaw* memory_controller_info_raw)
{
    int32_t exponent = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(memory_controller_info_raw, SMBIOS_Struct_MemoryControllerRaw, maximum_memory_module_size_exponent, int32_t, -2);
    if (exponent < 0)
        return exponent;
    if (exponent >= 43)
        return -3;
    return (int64_t)(UINT64_C(1) << exponent) * 1024 * 1024;
}

static int32_t _Get_enabled_error_correcting_capability(SMBiosData* bios_data, SMBIOS_Struct_MemoryControllerRaw* memory_controller_info_raw)
{
    size_t offset = 15 + (size_t)memory_controller_info_raw->memory_slot_count * 2;
    if (offset >= memory_controller_info_raw->header.length)
        return -2;
    return bios_data->table_data[bios_data->read_pos + offset];
}


MemoryControllerInfoDefault SMBIOS_PARSE_TYPE_05_DEFAULT(
    SMBiosData* bios_data,
    SMBIOS_Struct_MemoryControllerRaw* memory_controller_info_raw,
    SMBiosStringArea* string_area
)
{
    MemoryControllerInfoDefault memory_controller_info_default = {0};

    (void)bios_data;
    (void)string_area;

    memory_controller_info_default.error_detecting_method = SMBIOS_GET_FIELD_WITH_UNKNOWN(memory_controller_info_raw, SMBIOS_Struct_MemoryControllerRaw, error_detecting_method, int32_t, 2);
    memory_controller_info_default.memory_slot_count = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(memory_controller_info_raw, SMBIOS_Struct_MemoryControllerRaw, memory_slot_count, int32_t, -2);
    memory_controller_info_default.maximum_module_size_bytes = _Get_maximum_module_size(memory_controller_info_raw);

    return memory_controller_info_default;
}


MemoryControllerInfoDetailed SMBIOS_PARSE_TYPE_05_DETAILED(
    SMBiosData* bios_data,
    SMBIOS_Struct_MemoryControllerRaw* memory_controller_info_raw,
    SMBiosStringArea* string_area
)
{
    MemoryControllerInfoDetailed memory_controller_info_detailed = {0};

    (void)bios_data;
    (void)string_area;

    memory_controller_info_detailed.error_correcting_capability = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(memory_controller_info_raw, SMBIOS_Struct_MemoryControllerRaw, error_correcting_capability, int32_t, -2);
    memory_controller_info_detailed.supported_interleave = SMBIOS_GET_FIELD_WITH_UNKNOWN(memory_controller_info_raw, SMBIOS_Struct_MemoryControllerRaw, supported_interleave, int32_t, 2);
    memory_controller_info_detailed.current_interleave = SMBIOS_GET_FIELD_WITH_UNKNOWN(memory_controller_info_raw, SMBIOS_Struct_MemoryControllerRaw, current_interleave, int32_t, 2);
    memory_controller_info_detailed.memory_module_voltage = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(memory_controller_info_raw, SMBIOS_Struct_MemoryControllerRaw, memory_module_voltage, int32_t, -2);

    return memory_controller_info_detailed;
}


MemoryControllerInfoFull SMBIOS_PARSE_TYPE_05_FULL(
    SMBiosData* bios_data,
    SMBIOS_Struct_MemoryControllerRaw* memory_controller_info_raw,
    SMBiosStringArea* string_area
)
{
    MemoryControllerInfoFull memory_controller_info_full = {0};

    (void)string_area;

    memory_controller_info_full.handle = memory_controller_info_raw->header.handle;
    memory_controller_info_full.maximum_memory_module_size_exponent = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(memory_controller_info_raw, SMBIOS_Struct_MemoryControllerRaw, maximum_memory_module_size_exponent, int32_t, -2);
    memory_controller_info_full.supported_speeds = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(memory_controller_info_raw, SMBIOS_Struct_MemoryControllerRaw, supported_speeds, int32_t, -2);
    memory_controller_info_full.supported_memory_types = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(memory_controller_info_raw, SMBIOS_Struct_MemoryControllerRaw, supported_memory_types, int32_t, -2);
    memory_controller_info_full.memory_slot_count = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(memory_controller_info_raw, SMBIOS_Struct_MemoryControllerRaw, memory_slot_count, int32_t, -2);
    memory_controller_info_full.memory_module_handles = (memory_controller_info_full.memory_slot_count > 0) ? bios_data->table_data + bios_data->read_pos + 15 : NULL;
    memory_controller_info_full.enabled_error_correcting_capability = _Get_enabled_error_correcting_capability(bios_data, memory_controller_info_raw);

    return memory_controller_info_full;
}

SMBIOS_DEFINE_GET_INFO(SMBIOS_get_memory_controller_info, MemoryControllerInfo, SMBIOS_Struct_MemoryControllerRaw, 05)
