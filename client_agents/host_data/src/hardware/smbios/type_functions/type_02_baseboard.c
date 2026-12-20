#include "../type_structs/type_02_baseboard_struct.h"

#include "../smbios_string.h"
#include "../smbios_types.h"

#include "../../../shared/makros.h"


// Variable length handle array follows the fixed raw prefix. Points into raw_data.
static const uint8_t* _Get_contained_objects(SMBiosData* bios_data, SMBIOS_Struct_BaseboardRaw* baseboard_info_raw)
{
    if (baseboard_info_raw->header.length < 0x0F || baseboard_info_raw->contained_object_count == 0)
        return NULL;
    if ((size_t)baseboard_info_raw->contained_object_count * 2 > (size_t)baseboard_info_raw->header.length - 0x0F)
        return NULL;
    return bios_data->table_data + bios_data->read_pos + 0x0F;
}


BaseboardInfoDefault SMBIOS_PARSE_TYPE_02_DEFAULT(
    SMBiosData* bios_data,
    SMBIOS_Struct_BaseboardRaw* baseboard_info_raw,
    SMBiosStringArea* string_area
)
{
    BaseboardInfoDefault baseboard_info_default = {0};

    (void)bios_data;

    baseboard_info_default.manufacturer = SMBIOS_GET_STRING(string_area, baseboard_info_raw, SMBIOS_Struct_BaseboardRaw, manufacturer);
    baseboard_info_default.product = SMBIOS_GET_STRING(string_area, baseboard_info_raw, SMBIOS_Struct_BaseboardRaw, product);
    baseboard_info_default.serial_number = SMBIOS_GET_STRING(string_area, baseboard_info_raw, SMBIOS_Struct_BaseboardRaw, serial_number);
    baseboard_info_default.board_type = SMBIOS_GET_FIELD_WITH_UNKNOWN(baseboard_info_raw, SMBIOS_Struct_BaseboardRaw, board_type, int32_t, 2);

    return baseboard_info_default;
}


BaseboardInfoDetailed SMBIOS_PARSE_TYPE_02_DETAILED(
    SMBiosData* bios_data,
    SMBIOS_Struct_BaseboardRaw* baseboard_info_raw,
    SMBiosStringArea* string_area
)
{
    BaseboardInfoDetailed baseboard_info_detailed = {0};

    (void)bios_data;

    baseboard_info_detailed.version = SMBIOS_GET_STRING(string_area, baseboard_info_raw, SMBIOS_Struct_BaseboardRaw, version);
    baseboard_info_detailed.asset_tag = SMBIOS_GET_STRING(string_area, baseboard_info_raw, SMBIOS_Struct_BaseboardRaw, asset_tag);
    baseboard_info_detailed.location_in_chassis = SMBIOS_GET_STRING(string_area, baseboard_info_raw, SMBIOS_Struct_BaseboardRaw, location_in_chassis);
    baseboard_info_detailed.feature_flags = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(baseboard_info_raw, SMBIOS_Struct_BaseboardRaw, feature_flags, int32_t, -2);
    baseboard_info_detailed.chassis_handle = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(baseboard_info_raw, SMBIOS_Struct_BaseboardRaw, chassis_handle, int32_t, -2);

    return baseboard_info_detailed;
}


BaseboardInfoFull SMBIOS_PARSE_TYPE_02_FULL(
    SMBiosData* bios_data,
    SMBIOS_Struct_BaseboardRaw* baseboard_info_raw,
    SMBiosStringArea* string_area
)
{
    BaseboardInfoFull baseboard_info_full = {0};

    (void)string_area;

    baseboard_info_full.handle = baseboard_info_raw->header.handle;
    baseboard_info_full.contained_object_count = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(baseboard_info_raw, SMBIOS_Struct_BaseboardRaw, contained_object_count, int32_t, -2);
    baseboard_info_full.contained_object_handles = _Get_contained_objects(bios_data, baseboard_info_raw);

    return baseboard_info_full;
}

SMBIOS_DEFINE_GET_INFO(SMBIOS_get_baseboard_info, BaseboardInfo, SMBIOS_Struct_BaseboardRaw, 02)
