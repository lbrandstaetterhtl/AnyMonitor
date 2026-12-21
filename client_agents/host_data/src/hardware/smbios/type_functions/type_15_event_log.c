#include "../type_structs/type_15_event_log_struct.h"

#include "../smbios_string.h"
#include "../smbios_types.h"

#include "../../../shared/makros.h"



EventLogInfoDefault SMBIOS_PARSE_TYPE_15_DEFAULT(
    SMBiosData* bios_data,
    SMBIOS_Struct_EventLogRaw* event_log_info_raw,
    SMBiosStringArea* string_area
)
{
    EventLogInfoDefault event_log_info_default = {0};

    (void)bios_data;
    (void)string_area;

    event_log_info_default.log_area_length_bytes = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(event_log_info_raw, SMBIOS_Struct_EventLogRaw, log_area_length_bytes, int32_t, -2);
    event_log_info_default.log_status_raw = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(event_log_info_raw, SMBIOS_Struct_EventLogRaw, log_status_raw, int32_t, -2);

    return event_log_info_default;
}


EventLogInfoDetailed SMBIOS_PARSE_TYPE_15_DETAILED(
    SMBiosData* bios_data,
    SMBIOS_Struct_EventLogRaw* event_log_info_raw,
    SMBiosStringArea* string_area
)
{
    EventLogInfoDetailed event_log_info_detailed = {0};

    (void)bios_data;
    (void)string_area;

    event_log_info_detailed.log_header_start_offset = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(event_log_info_raw, SMBIOS_Struct_EventLogRaw, log_header_start_offset, int32_t, -2);
    event_log_info_detailed.log_data_start_offset = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(event_log_info_raw, SMBIOS_Struct_EventLogRaw, log_data_start_offset, int32_t, -2);
    event_log_info_detailed.access_method = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(event_log_info_raw, SMBIOS_Struct_EventLogRaw, access_method, int32_t, -2);
    event_log_info_detailed.log_header_format = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(event_log_info_raw, SMBIOS_Struct_EventLogRaw, log_header_format, int32_t, -2);

    return event_log_info_detailed;
}


EventLogInfoFull SMBIOS_PARSE_TYPE_15_FULL(
    SMBiosData* bios_data,
    SMBIOS_Struct_EventLogRaw* event_log_info_raw,
    SMBiosStringArea* string_area
)
{
    EventLogInfoFull event_log_info_full = {0};

    (void)string_area;

    event_log_info_full.handle = event_log_info_raw->header.handle;
    event_log_info_full.log_change_token = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(event_log_info_raw, SMBIOS_Struct_EventLogRaw, log_change_token, int64_t, -2);
    event_log_info_full.access_method_address_raw = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(event_log_info_raw, SMBIOS_Struct_EventLogRaw, access_method_address_raw, int64_t, -2);
    event_log_info_full.descriptor_count = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(event_log_info_raw, SMBIOS_Struct_EventLogRaw, descriptor_count, int32_t, -2);
    event_log_info_full.descriptor_length = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(event_log_info_raw, SMBIOS_Struct_EventLogRaw, descriptor_length, int32_t, -2);
    event_log_info_full.descriptors = ((event_log_info_full.descriptor_count > 0 && event_log_info_full.descriptor_length >= 2) > 0) ? bios_data->table_data + bios_data->read_pos + 23 : NULL;

    return event_log_info_full;
}

SMBIOS_DEFINE_GET_INFO(SMBIOS_get_event_log_info, EventLogInfo, SMBIOS_Struct_EventLogRaw, 15)
