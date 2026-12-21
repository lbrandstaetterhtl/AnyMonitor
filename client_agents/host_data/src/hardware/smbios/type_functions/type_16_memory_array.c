#include "../type_structs/type_16_memory_array_struct.h"

#include "../smbios_string.h"
#include "../smbios_types.h"

#include "../../../shared/makros.h"

static int64_t _Get_maximum_capacity(SMBIOS_Struct_MemoryArrayRaw* memory_array_info_raw)
{
    if (memory_array_info_raw->header.length < 0x0B)
        return -2;
    uint32_t capacity = memory_array_info_raw->maximum_capacity_kib;
    if (capacity != UINT32_C(0x80000000))
        return (int64_t)capacity * 1024;
    if (memory_array_info_raw->header.length < 0x17)
        return -2;
    uint64_t extended = memory_array_info_raw->extended_maximum_capacity_bytes;
    if (extended > INT64_MAX)
        return -3;
    return (int64_t)extended;
}


MemoryArrayInfoDefault SMBIOS_PARSE_TYPE_16_DEFAULT(
    SMBiosData* bios_data,
    SMBIOS_Struct_MemoryArrayRaw* memory_array_info_raw,
    SMBiosStringArea* string_area
)
{
    MemoryArrayInfoDefault memory_array_info_default = {0};

    (void)bios_data;
    (void)string_area;

    memory_array_info_default.location = SMBIOS_GET_FIELD_WITH_UNKNOWN(memory_array_info_raw, SMBIOS_Struct_MemoryArrayRaw, location, int32_t, 2);
    memory_array_info_default.use = SMBIOS_GET_FIELD_WITH_UNKNOWN(memory_array_info_raw, SMBIOS_Struct_MemoryArrayRaw, use, int32_t, 2);
    memory_array_info_default.memory_error_correction = SMBIOS_GET_FIELD_WITH_UNKNOWN(memory_array_info_raw, SMBIOS_Struct_MemoryArrayRaw, memory_error_correction, int32_t, 2);
    memory_array_info_default.number_of_memory_devices = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(memory_array_info_raw, SMBIOS_Struct_MemoryArrayRaw, number_of_memory_devices, int32_t, -2);
    memory_array_info_default.maximum_capacity_bytes = _Get_maximum_capacity(memory_array_info_raw);

    return memory_array_info_default;
}


MemoryArrayInfoDetailed SMBIOS_PARSE_TYPE_16_DETAILED(
    SMBiosData* bios_data,
    SMBIOS_Struct_MemoryArrayRaw* memory_array_info_raw,
    SMBiosStringArea* string_area
)
{
    MemoryArrayInfoDetailed memory_array_info_detailed = {0};

    (void)bios_data;
    (void)string_area;

    memory_array_info_detailed.formatted_length = memory_array_info_raw->header.length;

    return memory_array_info_detailed;
}


MemoryArrayInfoFull SMBIOS_PARSE_TYPE_16_FULL(
    SMBiosData* bios_data,
    SMBIOS_Struct_MemoryArrayRaw* memory_array_info_raw,
    SMBiosStringArea* string_area
)
{
    MemoryArrayInfoFull memory_array_info_full = {0};

    (void)bios_data;
    (void)string_area;

    memory_array_info_full.handle = memory_array_info_raw->header.handle;
    memory_array_info_full.memory_error_information_handle = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(memory_array_info_raw, SMBIOS_Struct_MemoryArrayRaw, memory_error_information_handle, int32_t, -2);

    return memory_array_info_full;
}

SMBIOS_DEFINE_GET_INFO(SMBIOS_get_memory_array_info, MemoryArrayInfo, SMBIOS_Struct_MemoryArrayRaw, 16)
