#include "../type_structs/type_01_system_struct.h"

#include "../smbios_string.h"
#include "../smbios_types.h"

#include "../../../shared/makros.h"

#include <stdbool.h>

static void _Get_uuid(SMBiosData* bios_data, SMBIOS_Struct_SystemRaw* system_info_raw, char dest[37])
{
    if (system_info_raw->header.length < 0x18)
        return;

    bool all_zero = true;
    bool all_ff = true;
    for (size_t i = 0; i < 16; i++)
    {
        all_zero = all_zero && system_info_raw->uuid[i] == 0;
        all_ff = all_ff && system_info_raw->uuid[i] == 0xFF;
    }
    if (all_zero || all_ff)
        return;

    const uint8_t little_endian_order[16] = {3, 2, 1, 0, 5, 4, 7, 6, 8, 9, 10, 11, 12, 13, 14, 15};
    bool little_endian = bios_data->major_version > 2 ||
        (bios_data->major_version == 2 && bios_data->minor_version >= 6);
    const char* hex = "0123456789abcdef";
    size_t pos = 0;
    for (size_t i = 0; i < 16; i++)
    {
        if (i == 4 || i == 6 || i == 8 || i == 10)
            dest[pos++] = '-';
        uint8_t value = system_info_raw->uuid[little_endian ? little_endian_order[i] : i];
        dest[pos++] = hex[value >> 4];
        dest[pos++] = hex[value & 0x0F];
    }
    dest[pos] = '\0';
}


static int32_t _Get_wake_up_type(SMBIOS_Struct_SystemRaw* system_info_raw)
{
    int32_t value = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(system_info_raw, SMBIOS_Struct_SystemRaw, wake_up_type, int32_t, -2);
    return value == 0 || value == 2 || value > 8 ? -1 : value;
}


SystemInfoDefault SMBIOS_PARSE_TYPE_01_DEFAULT(
    SMBiosData* bios_data,
    SMBIOS_Struct_SystemRaw* system_info_raw,
    SMBiosStringArea* string_area
)
{
    SystemInfoDefault system_info_default = {0};

    (void)bios_data;

    system_info_default.manufacturer = SMBIOS_GET_STRING(string_area, system_info_raw, SMBIOS_Struct_SystemRaw, manufacturer);
    system_info_default.product_name = SMBIOS_GET_STRING(string_area, system_info_raw, SMBIOS_Struct_SystemRaw, product_name);
    system_info_default.serial_number = SMBIOS_GET_STRING(string_area, system_info_raw, SMBIOS_Struct_SystemRaw, serial_number);
    system_info_default.family = SMBIOS_GET_STRING(string_area, system_info_raw, SMBIOS_Struct_SystemRaw, family);

    return system_info_default;
}


SystemInfoDetailed SMBIOS_PARSE_TYPE_01_DETAILED(
    SMBiosData* bios_data,
    SMBIOS_Struct_SystemRaw* system_info_raw,
    SMBiosStringArea* string_area
)
{
    SystemInfoDetailed system_info_detailed = {0};


    system_info_detailed.version = SMBIOS_GET_STRING(string_area, system_info_raw, SMBIOS_Struct_SystemRaw, version);
    system_info_detailed.sku_number = SMBIOS_GET_STRING(string_area, system_info_raw, SMBIOS_Struct_SystemRaw, sku_number);
    _Get_uuid(bios_data, system_info_raw, system_info_detailed.uuid);

    return system_info_detailed;
}


SystemInfoFull SMBIOS_PARSE_TYPE_01_FULL(
    SMBiosData* bios_data,
    SMBIOS_Struct_SystemRaw* system_info_raw,
    SMBiosStringArea* string_area
)
{
    SystemInfoFull system_info_full = {0};

    (void)bios_data;
    (void)string_area;

    system_info_full.handle = system_info_raw->header.handle;
    system_info_full.wake_up_type = _Get_wake_up_type(system_info_raw);

    return system_info_full;
}

SMBIOS_DEFINE_GET_INFO(SMBIOS_get_system_info, SystemInfo, SMBIOS_Struct_SystemRaw, 01)
