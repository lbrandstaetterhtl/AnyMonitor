#include "../type_structs/type_20_memory_device_mapped_address_struct.h"

#include "../smbios_string.h"
#include "../smbios_types.h"

#include "../../../shared/makros.h"

static int64_t _Get_starting_address(SMBIOS_Struct_MemoryDeviceMappedAddressRaw* memory_device_mapped_address_info_raw)
{
    if (memory_device_mapped_address_info_raw->header.length < offsetof(SMBIOS_Struct_MemoryDeviceMappedAddressRaw, starting_address_kib) + sizeof(memory_device_mapped_address_info_raw->starting_address_kib))
        return -2;
    if (memory_device_mapped_address_info_raw->starting_address_kib != UINT32_MAX)
        return (int64_t)memory_device_mapped_address_info_raw->starting_address_kib * 1024;
    if (memory_device_mapped_address_info_raw->header.length < offsetof(SMBIOS_Struct_MemoryDeviceMappedAddressRaw, extended_starting_address) + sizeof(memory_device_mapped_address_info_raw->extended_starting_address))
        return -2;
    uint64_t address = memory_device_mapped_address_info_raw->extended_starting_address;
    if (address > INT64_MAX)
        return -3;
    return (int64_t)address;
}

static int64_t _Get_ending_address(SMBIOS_Struct_MemoryDeviceMappedAddressRaw* memory_device_mapped_address_info_raw)
{
    if (memory_device_mapped_address_info_raw->header.length < offsetof(SMBIOS_Struct_MemoryDeviceMappedAddressRaw, ending_address_kib) + sizeof(memory_device_mapped_address_info_raw->ending_address_kib))
        return -2;
    if (memory_device_mapped_address_info_raw->ending_address_kib != UINT32_MAX)
        return (int64_t)memory_device_mapped_address_info_raw->ending_address_kib * 1024 + 1023;
    if (memory_device_mapped_address_info_raw->header.length < offsetof(SMBIOS_Struct_MemoryDeviceMappedAddressRaw, extended_ending_address) + sizeof(memory_device_mapped_address_info_raw->extended_ending_address))
        return -2;
    uint64_t address = memory_device_mapped_address_info_raw->extended_ending_address;
    if (address > INT64_MAX)
        return -3;
    return (int64_t)address;
}


MemoryDeviceMappedAddressInfoDefault SMBIOS_PARSE_TYPE_20_DEFAULT(
    SMBiosData* bios_data,
    SMBIOS_Struct_MemoryDeviceMappedAddressRaw* memory_device_mapped_address_info_raw,
    SMBiosStringArea* string_area
)
{
    MemoryDeviceMappedAddressInfoDefault memory_device_mapped_address_info_default = {0};

    (void)bios_data;
    (void)string_area;

    memory_device_mapped_address_info_default.memory_device_handle = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(memory_device_mapped_address_info_raw, SMBIOS_Struct_MemoryDeviceMappedAddressRaw, memory_device_handle, int32_t, -2);
    memory_device_mapped_address_info_default.starting_address_bytes = _Get_starting_address(memory_device_mapped_address_info_raw);
    memory_device_mapped_address_info_default.ending_address_bytes = _Get_ending_address(memory_device_mapped_address_info_raw);

    return memory_device_mapped_address_info_default;
}


MemoryDeviceMappedAddressInfoDetailed SMBIOS_PARSE_TYPE_20_DETAILED(
    SMBiosData* bios_data,
    SMBIOS_Struct_MemoryDeviceMappedAddressRaw* memory_device_mapped_address_info_raw,
    SMBiosStringArea* string_area
)
{
    MemoryDeviceMappedAddressInfoDetailed memory_device_mapped_address_info_detailed = {0};

    (void)bios_data;
    (void)string_area;

    memory_device_mapped_address_info_detailed.memory_array_mapped_address_handle = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(memory_device_mapped_address_info_raw, SMBIOS_Struct_MemoryDeviceMappedAddressRaw, memory_array_mapped_address_handle, int32_t, -2);
    memory_device_mapped_address_info_detailed.partition_row_position = SMBIOS_GET_FIELD_WITH_UNKNOWN(memory_device_mapped_address_info_raw, SMBIOS_Struct_MemoryDeviceMappedAddressRaw, partition_row_position, int32_t, 255);
    memory_device_mapped_address_info_detailed.interleave_position = SMBIOS_GET_FIELD_WITH_UNKNOWN(memory_device_mapped_address_info_raw, SMBIOS_Struct_MemoryDeviceMappedAddressRaw, interleave_position, int32_t, 255);
    memory_device_mapped_address_info_detailed.interleaved_data_depth = SMBIOS_GET_FIELD_WITH_UNKNOWN(memory_device_mapped_address_info_raw, SMBIOS_Struct_MemoryDeviceMappedAddressRaw, interleaved_data_depth, int32_t, 255);

    return memory_device_mapped_address_info_detailed;
}


MemoryDeviceMappedAddressInfoFull SMBIOS_PARSE_TYPE_20_FULL(
    SMBiosData* bios_data,
    SMBIOS_Struct_MemoryDeviceMappedAddressRaw* memory_device_mapped_address_info_raw,
    SMBiosStringArea* string_area
)
{
    MemoryDeviceMappedAddressInfoFull memory_device_mapped_address_info_full = {0};

    (void)bios_data;
    (void)string_area;

    memory_device_mapped_address_info_full.handle = memory_device_mapped_address_info_raw->header.handle;

    return memory_device_mapped_address_info_full;
}

SMBIOS_DEFINE_GET_INFO(SMBIOS_get_memory_device_mapped_address_info, MemoryDeviceMappedAddressInfo, SMBIOS_Struct_MemoryDeviceMappedAddressRaw, 20)
