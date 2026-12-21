#include "../type_structs/type_09_system_slot_struct.h"

#include "../smbios_string.h"
#include "../smbios_types.h"

#include "../../../shared/makros.h"
#include "../../../shared/read.h"

static int32_t _Get_extended_field(SMBiosData* bios_data, SMBIOS_Struct_SystemSlotRaw* system_slot_info_raw, size_t relative_offset, size_t width)
{
    if (system_slot_info_raw->header.length < 19)
        return -2;
    size_t offset = 19 + (size_t)system_slot_info_raw->peer_group_count * 5 + relative_offset;
    if (offset > system_slot_info_raw->header.length || width > system_slot_info_raw->header.length - offset)
        return -2;
    const uint8_t* value = bios_data->table_data + bios_data->read_pos + offset;
    return width == 2 ? read_u16(value) : value[0];
}


SystemSlotInfoDefault SMBIOS_PARSE_TYPE_09_DEFAULT(
    SMBiosData* bios_data,
    SMBIOS_Struct_SystemSlotRaw* system_slot_info_raw,
    SMBiosStringArea* string_area
)
{
    SystemSlotInfoDefault system_slot_info_default = {0};

    (void)bios_data;

    system_slot_info_default.slot_designation = SMBIOS_GET_STRING(string_area, system_slot_info_raw, SMBIOS_Struct_SystemSlotRaw, slot_designation);
    system_slot_info_default.slot_type = SMBIOS_GET_FIELD_WITH_UNKNOWN(system_slot_info_raw, SMBIOS_Struct_SystemSlotRaw, slot_type, int32_t, 2);
    system_slot_info_default.slot_data_bus_width = SMBIOS_GET_FIELD_WITH_UNKNOWN(system_slot_info_raw, SMBIOS_Struct_SystemSlotRaw, slot_data_bus_width, int32_t, 2);
    system_slot_info_default.current_usage = SMBIOS_GET_FIELD_WITH_UNKNOWN(system_slot_info_raw, SMBIOS_Struct_SystemSlotRaw, current_usage, int32_t, 2);

    return system_slot_info_default;
}


SystemSlotInfoDetailed SMBIOS_PARSE_TYPE_09_DETAILED(
    SMBiosData* bios_data,
    SMBIOS_Struct_SystemSlotRaw* system_slot_info_raw,
    SMBiosStringArea* string_area
)
{
    SystemSlotInfoDetailed system_slot_info_detailed = {0};

    (void)bios_data;
    (void)string_area;

    system_slot_info_detailed.slot_length = SMBIOS_GET_FIELD_WITH_UNKNOWN(system_slot_info_raw, SMBIOS_Struct_SystemSlotRaw, slot_length, int32_t, 2);
    system_slot_info_detailed.slot_id = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(system_slot_info_raw, SMBIOS_Struct_SystemSlotRaw, slot_id, int32_t, -2);
    system_slot_info_detailed.segment_group = SMBIOS_GET_FIELD_WITH_UNKNOWN(system_slot_info_raw, SMBIOS_Struct_SystemSlotRaw, segment_group, int32_t, 65535);
    system_slot_info_detailed.bus_number = SMBIOS_GET_FIELD_WITH_UNKNOWN(system_slot_info_raw, SMBIOS_Struct_SystemSlotRaw, bus_number, int32_t, 255);
    system_slot_info_detailed.data_bus_width = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(system_slot_info_raw, SMBIOS_Struct_SystemSlotRaw, data_bus_width, int32_t, -2);

    return system_slot_info_detailed;
}


SystemSlotInfoFull SMBIOS_PARSE_TYPE_09_FULL(
    SMBiosData* bios_data,
    SMBIOS_Struct_SystemSlotRaw* system_slot_info_raw,
    SMBiosStringArea* string_area
)
{
    SystemSlotInfoFull system_slot_info_full = {0};

    (void)string_area;

    system_slot_info_full.handle = system_slot_info_raw->header.handle;
    system_slot_info_full.slot_characteristics_1 = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(system_slot_info_raw, SMBIOS_Struct_SystemSlotRaw, slot_characteristics_1, int32_t, -2);
    system_slot_info_full.slot_characteristics_2 = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(system_slot_info_raw, SMBIOS_Struct_SystemSlotRaw, slot_characteristics_2, int32_t, -2);
    system_slot_info_full.device_function_raw = SMBIOS_GET_FIELD_WITH_UNKNOWN(system_slot_info_raw, SMBIOS_Struct_SystemSlotRaw, device_function_raw, int32_t, 255);
    system_slot_info_full.peer_group_count = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(system_slot_info_raw, SMBIOS_Struct_SystemSlotRaw, peer_group_count, int32_t, -2);
    system_slot_info_full.peer_groups = (system_slot_info_full.peer_group_count > 0) ? bios_data->table_data + bios_data->read_pos + 19 : NULL;
    system_slot_info_full.slot_information = _Get_extended_field(bios_data, system_slot_info_raw, 0, 1);
    system_slot_info_full.slot_physical_width = _Get_extended_field(bios_data, system_slot_info_raw, 1, 1);
    system_slot_info_full.slot_pitch_hundredth_mm = REPLACE_VALUE(_Get_extended_field(bios_data, system_slot_info_raw, 2, 2), 0, -1);
    system_slot_info_full.slot_height = REPLACE_VALUE(_Get_extended_field(bios_data, system_slot_info_raw, 4, 1), 2, -1);

    return system_slot_info_full;
}

SMBIOS_DEFINE_GET_INFO(SMBIOS_get_system_slot_info, SystemSlotInfo, SMBIOS_Struct_SystemSlotRaw, 09)
