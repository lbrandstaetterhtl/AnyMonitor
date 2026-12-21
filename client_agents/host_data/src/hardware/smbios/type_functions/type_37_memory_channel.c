#include "../type_structs/type_37_memory_channel_struct.h"

#include "../smbios_string.h"
#include "../smbios_types.h"

#include "../../../shared/makros.h"



MemoryChannelInfoDefault SMBIOS_PARSE_TYPE_37_DEFAULT(
    SMBiosData* bios_data,
    SMBIOS_Struct_MemoryChannelRaw* memory_channel_info_raw,
    SMBiosStringArea* string_area
)
{
    MemoryChannelInfoDefault memory_channel_info_default = {0};

    (void)bios_data;
    (void)string_area;

    memory_channel_info_default.channel_type = SMBIOS_GET_FIELD_WITH_UNKNOWN(memory_channel_info_raw, SMBIOS_Struct_MemoryChannelRaw, channel_type, int32_t, 2);
    memory_channel_info_default.maximum_channel_load = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(memory_channel_info_raw, SMBIOS_Struct_MemoryChannelRaw, maximum_channel_load, int32_t, -2);

    return memory_channel_info_default;
}


MemoryChannelInfoDetailed SMBIOS_PARSE_TYPE_37_DETAILED(
    SMBiosData* bios_data,
    SMBIOS_Struct_MemoryChannelRaw* memory_channel_info_raw,
    SMBiosStringArea* string_area
)
{
    MemoryChannelInfoDetailed memory_channel_info_detailed = {0};

    (void)bios_data;
    (void)string_area;

    memory_channel_info_detailed.memory_device_count = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(memory_channel_info_raw, SMBIOS_Struct_MemoryChannelRaw, memory_device_count, int32_t, -2);

    return memory_channel_info_detailed;
}


MemoryChannelInfoFull SMBIOS_PARSE_TYPE_37_FULL(
    SMBiosData* bios_data,
    SMBIOS_Struct_MemoryChannelRaw* memory_channel_info_raw,
    SMBiosStringArea* string_area
)
{
    MemoryChannelInfoFull memory_channel_info_full = {0};

    (void)string_area;

    memory_channel_info_full.handle = memory_channel_info_raw->header.handle;
    memory_channel_info_full.memory_device_count = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(memory_channel_info_raw, SMBIOS_Struct_MemoryChannelRaw, memory_device_count, int32_t, -2);
    memory_channel_info_full.devices = (memory_channel_info_full.memory_device_count > 0) ? bios_data->table_data + bios_data->read_pos + 7 : NULL;

    return memory_channel_info_full;
}

SMBIOS_DEFINE_GET_INFO(SMBIOS_get_memory_channel_info, MemoryChannelInfo, SMBIOS_Struct_MemoryChannelRaw, 37)
