#include "../type_structs/type_19_memory_array_mapped_address_struct.h"

#include "../smbios_string.h"
#include "../smbios_types.h"

#include "../../../shared/makros.h"

static int64_t _Get_starting_address(SMBIOS_Struct_MemoryArrayMappedAddressRaw* memory_array_mapped_address_info_raw)
{
    if (memory_array_mapped_address_info_raw->header.length < offsetof(SMBIOS_Struct_MemoryArrayMappedAddressRaw, starting_address_kib) + sizeof(memory_array_mapped_address_info_raw->starting_address_kib))
        return -2;
    if (memory_array_mapped_address_info_raw->starting_address_kib != UINT32_MAX)
        return (int64_t)memory_array_mapped_address_info_raw->starting_address_kib * 1024;
    if (memory_array_mapped_address_info_raw->header.length < offsetof(SMBIOS_Struct_MemoryArrayMappedAddressRaw, extended_starting_address) + sizeof(memory_array_mapped_address_info_raw->extended_starting_address))
        return -2;
    uint64_t address = memory_array_mapped_address_info_raw->extended_starting_address;
    if (address > INT64_MAX)
        return -3;
    return (int64_t)address;
}

static int64_t _Get_ending_address(SMBIOS_Struct_MemoryArrayMappedAddressRaw* memory_array_mapped_address_info_raw)
{
    if (memory_array_mapped_address_info_raw->header.length < offsetof(SMBIOS_Struct_MemoryArrayMappedAddressRaw, ending_address_kib) + sizeof(memory_array_mapped_address_info_raw->ending_address_kib))
        return -2;
    if (memory_array_mapped_address_info_raw->ending_address_kib != UINT32_MAX)
        return (int64_t)memory_array_mapped_address_info_raw->ending_address_kib * 1024 + 1023;
    if (memory_array_mapped_address_info_raw->header.length < offsetof(SMBIOS_Struct_MemoryArrayMappedAddressRaw, extended_ending_address) + sizeof(memory_array_mapped_address_info_raw->extended_ending_address))
        return -2;
    uint64_t address = memory_array_mapped_address_info_raw->extended_ending_address;
    if (address > INT64_MAX)
        return -3;
    return (int64_t)address;
}


MemoryArrayMappedAddressInfoDefault SMBIOS_PARSE_TYPE_19_DEFAULT(
    SMBiosData* bios_data,
    SMBIOS_Struct_MemoryArrayMappedAddressRaw* memory_array_mapped_address_info_raw,
    SMBiosStringArea* string_area
)
{
    MemoryArrayMappedAddressInfoDefault memory_array_mapped_address_info_default = {0};

    (void)bios_data;
    (void)string_area;

    memory_array_mapped_address_info_default.memory_array_handle = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(memory_array_mapped_address_info_raw, SMBIOS_Struct_MemoryArrayMappedAddressRaw, memory_array_handle, int32_t, -2);
    memory_array_mapped_address_info_default.starting_address_bytes = _Get_starting_address(memory_array_mapped_address_info_raw);
    memory_array_mapped_address_info_default.ending_address_bytes = _Get_ending_address(memory_array_mapped_address_info_raw);

    return memory_array_mapped_address_info_default;
}


MemoryArrayMappedAddressInfoDetailed SMBIOS_PARSE_TYPE_19_DETAILED(
    SMBiosData* bios_data,
    SMBIOS_Struct_MemoryArrayMappedAddressRaw* memory_array_mapped_address_info_raw,
    SMBiosStringArea* string_area
)
{
    MemoryArrayMappedAddressInfoDetailed memory_array_mapped_address_info_detailed = {0};

    (void)bios_data;
    (void)string_area;

    memory_array_mapped_address_info_detailed.partition_width = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(memory_array_mapped_address_info_raw, SMBIOS_Struct_MemoryArrayMappedAddressRaw, partition_width, int32_t, -2);

    return memory_array_mapped_address_info_detailed;
}


MemoryArrayMappedAddressInfoFull SMBIOS_PARSE_TYPE_19_FULL(
    SMBiosData* bios_data,
    SMBIOS_Struct_MemoryArrayMappedAddressRaw* memory_array_mapped_address_info_raw,
    SMBiosStringArea* string_area
)
{
    MemoryArrayMappedAddressInfoFull memory_array_mapped_address_info_full = {0};

    (void)bios_data;
    (void)string_area;

    memory_array_mapped_address_info_full.handle = memory_array_mapped_address_info_raw->header.handle;

    return memory_array_mapped_address_info_full;
}

SMBIOS_DEFINE_GET_INFO(SMBIOS_get_memory_array_mapped_address_info, MemoryArrayMappedAddressInfo, SMBIOS_Struct_MemoryArrayMappedAddressRaw, 19)
