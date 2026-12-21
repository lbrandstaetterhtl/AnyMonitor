#include "../type_structs/type_45_firmware_inventory_struct.h"

#include "../smbios_string.h"
#include "../smbios_types.h"

#include "../../../shared/makros.h"

static int64_t _Get_image_size_bytes(SMBIOS_Struct_FirmwareInventoryRaw* firmware_inventory_info_raw)
{
    if (firmware_inventory_info_raw->header.length < offsetof(SMBIOS_Struct_FirmwareInventoryRaw, image_size_bytes) + sizeof(firmware_inventory_info_raw->image_size_bytes))
        return -2;
    uint64_t value = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(firmware_inventory_info_raw, SMBIOS_Struct_FirmwareInventoryRaw, image_size_bytes, uint64_t, 0);
    if (value == UINT64_C(0xFFFFFFFFFFFFFFFF))
        return -1;
    if (value > INT64_MAX)
        return -3;
    return (int64_t)value;
}


FirmwareInventoryInfoDefault SMBIOS_PARSE_TYPE_45_DEFAULT(
    SMBiosData* bios_data,
    SMBIOS_Struct_FirmwareInventoryRaw* firmware_inventory_info_raw,
    SMBiosStringArea* string_area
)
{
    FirmwareInventoryInfoDefault firmware_inventory_info_default = {0};

    (void)bios_data;

    firmware_inventory_info_default.component_name = SMBIOS_GET_STRING(string_area, firmware_inventory_info_raw, SMBIOS_Struct_FirmwareInventoryRaw, component_name);
    firmware_inventory_info_default.firmware_version = SMBIOS_GET_STRING(string_area, firmware_inventory_info_raw, SMBIOS_Struct_FirmwareInventoryRaw, firmware_version);
    firmware_inventory_info_default.manufacturer = SMBIOS_GET_STRING(string_area, firmware_inventory_info_raw, SMBIOS_Struct_FirmwareInventoryRaw, manufacturer);
    firmware_inventory_info_default.state = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(firmware_inventory_info_raw, SMBIOS_Struct_FirmwareInventoryRaw, state, int32_t, -2);

    return firmware_inventory_info_default;
}


FirmwareInventoryInfoDetailed SMBIOS_PARSE_TYPE_45_DETAILED(
    SMBiosData* bios_data,
    SMBIOS_Struct_FirmwareInventoryRaw* firmware_inventory_info_raw,
    SMBiosStringArea* string_area
)
{
    FirmwareInventoryInfoDetailed firmware_inventory_info_detailed = {0};

    (void)bios_data;

    firmware_inventory_info_detailed.version_format = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(firmware_inventory_info_raw, SMBIOS_Struct_FirmwareInventoryRaw, version_format, int32_t, -2);
    firmware_inventory_info_detailed.firmware_id = SMBIOS_GET_STRING(string_area, firmware_inventory_info_raw, SMBIOS_Struct_FirmwareInventoryRaw, firmware_id);
    firmware_inventory_info_detailed.firmware_id_format = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(firmware_inventory_info_raw, SMBIOS_Struct_FirmwareInventoryRaw, firmware_id_format, int32_t, -2);
    firmware_inventory_info_detailed.release_date = SMBIOS_GET_STRING(string_area, firmware_inventory_info_raw, SMBIOS_Struct_FirmwareInventoryRaw, release_date);
    firmware_inventory_info_detailed.lowest_supported_version = SMBIOS_GET_STRING(string_area, firmware_inventory_info_raw, SMBIOS_Struct_FirmwareInventoryRaw, lowest_supported_version);
    firmware_inventory_info_detailed.image_size_bytes = _Get_image_size_bytes(firmware_inventory_info_raw);

    return firmware_inventory_info_detailed;
}


FirmwareInventoryInfoFull SMBIOS_PARSE_TYPE_45_FULL(
    SMBiosData* bios_data,
    SMBIOS_Struct_FirmwareInventoryRaw* firmware_inventory_info_raw,
    SMBiosStringArea* string_area
)
{
    FirmwareInventoryInfoFull firmware_inventory_info_full = {0};

    (void)string_area;

    firmware_inventory_info_full.handle = firmware_inventory_info_raw->header.handle;
    firmware_inventory_info_full.characteristics = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(firmware_inventory_info_raw, SMBIOS_Struct_FirmwareInventoryRaw, characteristics, int32_t, -2);
    firmware_inventory_info_full.associated_component_count = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(firmware_inventory_info_raw, SMBIOS_Struct_FirmwareInventoryRaw, associated_component_count, int32_t, -2);
    firmware_inventory_info_full.associated_component_handles = (firmware_inventory_info_full.associated_component_count > 0) ? bios_data->table_data + bios_data->read_pos + 24 : NULL;

    return firmware_inventory_info_full;
}

SMBIOS_DEFINE_GET_INFO(SMBIOS_get_firmware_inventory_info, FirmwareInventoryInfo, SMBIOS_Struct_FirmwareInventoryRaw, 45)
