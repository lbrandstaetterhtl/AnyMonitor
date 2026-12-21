#include "../type_structs/type_33_memory_error_64_struct.h"

#include "../smbios_string.h"
#include "../smbios_types.h"

#include "../../../shared/makros.h"

static int64_t _Get_memory_array_error_address_bytes(SMBIOS_Struct_MemoryError64Raw* memory_error_64_info_raw)
{
    if (memory_error_64_info_raw->header.length < offsetof(SMBIOS_Struct_MemoryError64Raw, memory_array_error_address_bytes) + sizeof(memory_error_64_info_raw->memory_array_error_address_bytes))
        return -2;
    uint64_t value = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(memory_error_64_info_raw, SMBIOS_Struct_MemoryError64Raw, memory_array_error_address_bytes, uint64_t, 0);
    if (value == UINT64_C(0x8000000000000000))
        return -1;
    if (value > INT64_MAX)
        return -3;
    return (int64_t)value;
}

static int64_t _Get_device_error_address_bytes(SMBIOS_Struct_MemoryError64Raw* memory_error_64_info_raw)
{
    if (memory_error_64_info_raw->header.length < offsetof(SMBIOS_Struct_MemoryError64Raw, device_error_address_bytes) + sizeof(memory_error_64_info_raw->device_error_address_bytes))
        return -2;
    uint64_t value = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(memory_error_64_info_raw, SMBIOS_Struct_MemoryError64Raw, device_error_address_bytes, uint64_t, 0);
    if (value == UINT64_C(0x8000000000000000))
        return -1;
    if (value > INT64_MAX)
        return -3;
    return (int64_t)value;
}


MemoryError64InfoDefault SMBIOS_PARSE_TYPE_33_DEFAULT(
    SMBiosData* bios_data,
    SMBIOS_Struct_MemoryError64Raw* memory_error_64_info_raw,
    SMBiosStringArea* string_area
)
{
    MemoryError64InfoDefault memory_error_64_info_default = {0};

    (void)bios_data;
    (void)string_area;

    memory_error_64_info_default.error_type = SMBIOS_GET_FIELD_WITH_UNKNOWN(memory_error_64_info_raw, SMBIOS_Struct_MemoryError64Raw, error_type, int32_t, 2);
    memory_error_64_info_default.error_granularity = SMBIOS_GET_FIELD_WITH_UNKNOWN(memory_error_64_info_raw, SMBIOS_Struct_MemoryError64Raw, error_granularity, int32_t, 2);
    memory_error_64_info_default.error_operation = SMBIOS_GET_FIELD_WITH_UNKNOWN(memory_error_64_info_raw, SMBIOS_Struct_MemoryError64Raw, error_operation, int32_t, 2);

    return memory_error_64_info_default;
}


MemoryError64InfoDetailed SMBIOS_PARSE_TYPE_33_DETAILED(
    SMBiosData* bios_data,
    SMBIOS_Struct_MemoryError64Raw* memory_error_64_info_raw,
    SMBiosStringArea* string_area
)
{
    MemoryError64InfoDetailed memory_error_64_info_detailed = {0};

    (void)bios_data;
    (void)string_area;

    memory_error_64_info_detailed.memory_array_error_address_bytes = _Get_memory_array_error_address_bytes(memory_error_64_info_raw);
    memory_error_64_info_detailed.device_error_address_bytes = _Get_device_error_address_bytes(memory_error_64_info_raw);
    memory_error_64_info_detailed.error_resolution_bytes = SMBIOS_GET_FIELD_WITH_UNKNOWN(memory_error_64_info_raw, SMBIOS_Struct_MemoryError64Raw, error_resolution_bytes, int64_t, 0x80000000);

    return memory_error_64_info_detailed;
}


MemoryError64InfoFull SMBIOS_PARSE_TYPE_33_FULL(
    SMBiosData* bios_data,
    SMBIOS_Struct_MemoryError64Raw* memory_error_64_info_raw,
    SMBiosStringArea* string_area
)
{
    MemoryError64InfoFull memory_error_64_info_full = {0};

    (void)bios_data;
    (void)string_area;

    memory_error_64_info_full.handle = memory_error_64_info_raw->header.handle;
    memory_error_64_info_full.vendor_syndrome = SMBIOS_GET_FIELD_WITH_UNKNOWN(memory_error_64_info_raw, SMBIOS_Struct_MemoryError64Raw, vendor_syndrome, int64_t, 0);

    return memory_error_64_info_full;
}

SMBIOS_DEFINE_GET_INFO(SMBIOS_get_memory_error_64_info, MemoryError64Info, SMBIOS_Struct_MemoryError64Raw, 33)
