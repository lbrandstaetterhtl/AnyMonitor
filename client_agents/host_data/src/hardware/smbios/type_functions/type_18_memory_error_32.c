#include "../type_structs/type_18_memory_error_32_struct.h"

#include "../smbios_string.h"
#include "../smbios_types.h"

#include "../../../shared/makros.h"



MemoryError32InfoDefault SMBIOS_PARSE_TYPE_18_DEFAULT(
    SMBiosData* bios_data,
    SMBIOS_Struct_MemoryError32Raw* memory_error_32_info_raw,
    SMBiosStringArea* string_area
)
{
    MemoryError32InfoDefault memory_error_32_info_default = {0};

    (void)bios_data;
    (void)string_area;

    memory_error_32_info_default.error_type = SMBIOS_GET_FIELD_WITH_UNKNOWN(memory_error_32_info_raw, SMBIOS_Struct_MemoryError32Raw, error_type, int32_t, 2);
    memory_error_32_info_default.error_granularity = SMBIOS_GET_FIELD_WITH_UNKNOWN(memory_error_32_info_raw, SMBIOS_Struct_MemoryError32Raw, error_granularity, int32_t, 2);
    memory_error_32_info_default.error_operation = SMBIOS_GET_FIELD_WITH_UNKNOWN(memory_error_32_info_raw, SMBIOS_Struct_MemoryError32Raw, error_operation, int32_t, 2);

    return memory_error_32_info_default;
}


MemoryError32InfoDetailed SMBIOS_PARSE_TYPE_18_DETAILED(
    SMBiosData* bios_data,
    SMBIOS_Struct_MemoryError32Raw* memory_error_32_info_raw,
    SMBiosStringArea* string_area
)
{
    MemoryError32InfoDetailed memory_error_32_info_detailed = {0};

    (void)bios_data;
    (void)string_area;

    memory_error_32_info_detailed.memory_array_error_address_bytes = SMBIOS_GET_FIELD_WITH_UNKNOWN(memory_error_32_info_raw, SMBIOS_Struct_MemoryError32Raw, memory_array_error_address_bytes, int64_t, 0x80000000);
    memory_error_32_info_detailed.device_error_address_bytes = SMBIOS_GET_FIELD_WITH_UNKNOWN(memory_error_32_info_raw, SMBIOS_Struct_MemoryError32Raw, device_error_address_bytes, int64_t, 0x80000000);
    memory_error_32_info_detailed.error_resolution_bytes = SMBIOS_GET_FIELD_WITH_UNKNOWN(memory_error_32_info_raw, SMBIOS_Struct_MemoryError32Raw, error_resolution_bytes, int64_t, 0x80000000);

    return memory_error_32_info_detailed;
}


MemoryError32InfoFull SMBIOS_PARSE_TYPE_18_FULL(
    SMBiosData* bios_data,
    SMBIOS_Struct_MemoryError32Raw* memory_error_32_info_raw,
    SMBiosStringArea* string_area
)
{
    MemoryError32InfoFull memory_error_32_info_full = {0};

    (void)bios_data;
    (void)string_area;

    memory_error_32_info_full.handle = memory_error_32_info_raw->header.handle;
    memory_error_32_info_full.vendor_syndrome = SMBIOS_GET_FIELD_WITH_UNKNOWN(memory_error_32_info_raw, SMBIOS_Struct_MemoryError32Raw, vendor_syndrome, int64_t, 0);

    return memory_error_32_info_full;
}

SMBIOS_DEFINE_GET_INFO(SMBIOS_get_memory_error_32_info, MemoryError32Info, SMBIOS_Struct_MemoryError32Raw, 18)
