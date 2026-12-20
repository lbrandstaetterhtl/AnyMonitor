#include "../type_structs/type_00_bios_struct.h"

#include "../smbios_string.h"
#include "../smbios_types.h"

#include "../../../shared/makros.h"


static int8_t _Get_extension_bit(SMBIOS_Struct_BIOSRaw* bios_info_raw, unsigned bit)
{
    int16_t value = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(bios_info_raw, SMBIOS_Struct_BIOSRaw, characteristics_extension_2, int16_t, -2);
    return value < 0 ? (int8_t)value : (int8_t)IS_BIT_SET(value, bit);
}

static int8_t _Get_extension_1_bit(SMBIOS_Struct_BIOSRaw* bios_info_raw, unsigned bit)
{
    int16_t value = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(bios_info_raw, SMBIOS_Struct_BIOSRaw, characteristics_extension_1, int16_t, -2);
    return value < 0 ? (int8_t)value : (int8_t)IS_BIT_SET(value, bit);
}

static int8_t _Get_characteristic_bit(SMBIOS_Struct_BIOSRaw* bios_info_raw, unsigned bit)
{
    if (bios_info_raw->header.length < 0x12)
        return -2;
    if (IS_BIT_SET(bios_info_raw->characteristics, 2) || IS_BIT_SET(bios_info_raw->characteristics, 3))
        return -1;
    return IS_BIT_SET(bios_info_raw->characteristics, bit);
}

static int64_t _Get_rom_size(SMBiosData* bios_data, SMBIOS_Struct_BIOSRaw* bios_info_raw)
{
    int32_t size = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(bios_info_raw, SMBIOS_Struct_BIOSRaw, rom_size, int32_t, -2);
    if (size < 0)
        return size;
    if (size != 0xFF)
        return ((int64_t)size + 1) * 65536;
    // FFh means at least 16 MiB, not an exact size.
    if (bios_data->major_version < 3 ||
        (bios_data->major_version == 3 && bios_data->minor_version < 1))
        return -1;

    int32_t extended_size = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(bios_info_raw, SMBIOS_Struct_BIOSRaw, extended_rom_size, int32_t, -2);
    if (extended_size < 0)
        return extended_size;
    int32_t unit = extended_size >> 14;
    int64_t amount = KEEP_LOW_BITS(extended_size, 14);
    if (amount == 0)
        return -1;
    if (unit == 0)
        return amount * INT64_C(1048576);
    if (unit == 1)
        return amount * INT64_C(1073741824);
    return -1;
}


BIOSInfoDefault SMBIOS_PARSE_TYPE_00_DEFAULT(
    SMBiosData* bios_data,
    SMBIOS_Struct_BIOSRaw* bios_info_raw,
    SMBiosStringArea* string_area
)
{
    BIOSInfoDefault bios_info_default = {0};

    (void)bios_data;

    bios_info_default.vendor = SMBIOS_GET_STRING(string_area, bios_info_raw, SMBIOS_Struct_BIOSRaw, vendor);
    bios_info_default.bios_version = SMBIOS_GET_STRING(string_area, bios_info_raw, SMBIOS_Struct_BIOSRaw, bios_version);
    bios_info_default.release_date = SMBIOS_GET_STRING(string_area, bios_info_raw, SMBIOS_Struct_BIOSRaw, release_date);
    bios_info_default.uefi_supported = _Get_extension_bit(bios_info_raw, 3);

    return bios_info_default;
}


BIOSInfoDetailed SMBIOS_PARSE_TYPE_00_DETAILED(
    SMBiosData* bios_data,
    SMBIOS_Struct_BIOSRaw* bios_info_raw,
    SMBiosStringArea* string_area
)
{
    BIOSInfoDetailed bios_info_detailed = {0};

    (void)string_area;

    bios_info_detailed.rom_size_bytes = _Get_rom_size(bios_data, bios_info_raw);
    bios_info_detailed.bios_major_release = SMBIOS_GET_FIELD_WITH_UNKNOWN(bios_info_raw, SMBIOS_Struct_BIOSRaw, bios_major_release, int16_t, 0xFF);
    bios_info_detailed.bios_minor_release = SMBIOS_GET_FIELD_WITH_UNKNOWN(bios_info_raw, SMBIOS_Struct_BIOSRaw, bios_minor_release, int16_t, 0xFF);
    bios_info_detailed.ec_major_release = SMBIOS_GET_FIELD_WITH_UNKNOWN(bios_info_raw, SMBIOS_Struct_BIOSRaw, ec_major_release, int16_t, 0xFF);
    bios_info_detailed.ec_minor_release = SMBIOS_GET_FIELD_WITH_UNKNOWN(bios_info_raw, SMBIOS_Struct_BIOSRaw, ec_minor_release, int16_t, 0xFF);
    bios_info_detailed.acpi_supported = _Get_extension_1_bit(bios_info_raw, 0);
    bios_info_detailed.bios_upgradeable = _Get_characteristic_bit(bios_info_raw, 11);
    bios_info_detailed.virtual_machine_indicated = _Get_extension_bit(bios_info_raw, 4);

    return bios_info_detailed;
}


BIOSInfoFull SMBIOS_PARSE_TYPE_00_FULL(
    SMBiosData* bios_data,
    SMBIOS_Struct_BIOSRaw* bios_info_raw,
    SMBiosStringArea* string_area
)
{
    BIOSInfoFull bios_info_full = {0};

    (void)bios_data;
    (void)string_area;

    bios_info_full.handle = bios_info_raw->header.handle;
    bios_info_full.starting_address_segment = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(bios_info_raw, SMBIOS_Struct_BIOSRaw, starting_address_segment, int32_t, -2);
    bios_info_full.characteristics = bios_info_raw->characteristics;
    bios_info_full.characteristics_extension_1 = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(bios_info_raw, SMBIOS_Struct_BIOSRaw, characteristics_extension_1, int16_t, -2);
    bios_info_full.characteristics_extension_2 = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(bios_info_raw, SMBIOS_Struct_BIOSRaw, characteristics_extension_2, int16_t, -2);
    bios_info_full.has_characteristics = bios_info_raw->header.length >= 0x12;

    return bios_info_full;
}

SMBIOS_DEFINE_GET_INFO(SMBIOS_get_bios_info, BIOSInfo, SMBIOS_Struct_BIOSRaw, 00)
