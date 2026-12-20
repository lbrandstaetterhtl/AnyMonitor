#include "../type_structs/type_07_cache_struct.h"

#include "../smbios_string.h"
#include "../smbios_types.h"

#include "../../../shared/makros.h"


static int32_t _Get_level(SMBIOS_Struct_CacheRaw* cache_info_raw)
{
    int32_t value = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(cache_info_raw, SMBIOS_Struct_CacheRaw, cache_configuration, int32_t, -2);
    return value < 0 ? value : (int32_t)KEEP_LOW_BITS(value, 3) + 1;
}

static int64_t _Get_size(SMBiosData* bios_data, int32_t value, int64_t extended_value)
{
    if (value < 0)
        return value;
    if (value == 0xFFFF && (bios_data->major_version > 3 || (bios_data->major_version == 3 && bios_data->minor_version >= 1)))
    {
        if (extended_value < 0)
            return extended_value;
        return (int64_t)KEEP_LOW_BITS(extended_value, 31) * (IS_BIT_SET(extended_value, 31) ? 65536 : 1024);
    }
    return (int64_t)KEEP_LOW_BITS(value, 15) * (IS_BIT_SET(value, 15) ? 65536 : 1024);
}


CacheInfoDefault SMBIOS_PARSE_TYPE_07_DEFAULT(
    SMBiosData* bios_data,
    SMBIOS_Struct_CacheRaw* cache_info_raw,
    SMBiosStringArea* string_area
)
{
    CacheInfoDefault cache_info_default = {0};


    cache_info_default.socket_designation = SMBIOS_GET_STRING(string_area, cache_info_raw, SMBIOS_Struct_CacheRaw, socket_designation);
    cache_info_default.level = _Get_level(cache_info_raw);
    cache_info_default.installed_size_bytes = _Get_size(bios_data, SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(cache_info_raw, SMBIOS_Struct_CacheRaw, installed_size, int32_t, -2), SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(cache_info_raw, SMBIOS_Struct_CacheRaw, installed_size_2, int64_t, -2));
    cache_info_default.system_cache_type = SMBIOS_GET_FIELD_WITH_UNKNOWN(cache_info_raw, SMBIOS_Struct_CacheRaw, system_cache_type, int32_t, 2);

    return cache_info_default;
}


CacheInfoDetailed SMBIOS_PARSE_TYPE_07_DETAILED(
    SMBiosData* bios_data,
    SMBIOS_Struct_CacheRaw* cache_info_raw,
    SMBiosStringArea* string_area
)
{
    CacheInfoDetailed cache_info_detailed = {0};

    (void)string_area;

    cache_info_detailed.maximum_size_bytes = _Get_size(bios_data, SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(cache_info_raw, SMBIOS_Struct_CacheRaw, maximum_cache_size, int32_t, -2), SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(cache_info_raw, SMBIOS_Struct_CacheRaw, maximum_cache_size_2, int64_t, -2));
    cache_info_detailed.cache_speed_ns = SMBIOS_GET_FIELD_WITH_UNKNOWN(cache_info_raw, SMBIOS_Struct_CacheRaw, cache_speed, int32_t, 0);
    cache_info_detailed.error_correction_type = SMBIOS_GET_FIELD_WITH_UNKNOWN(cache_info_raw, SMBIOS_Struct_CacheRaw, error_correction_type, int32_t, 2);
    cache_info_detailed.associativity = SMBIOS_GET_FIELD_WITH_UNKNOWN(cache_info_raw, SMBIOS_Struct_CacheRaw, associativity, int32_t, 2);

    return cache_info_detailed;
}


CacheInfoFull SMBIOS_PARSE_TYPE_07_FULL(
    SMBiosData* bios_data,
    SMBIOS_Struct_CacheRaw* cache_info_raw,
    SMBiosStringArea* string_area
)
{
    CacheInfoFull cache_info_full = {0};

    (void)bios_data;
    (void)string_area;

    cache_info_full.handle = cache_info_raw->header.handle;
    cache_info_full.cache_configuration = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(cache_info_raw, SMBIOS_Struct_CacheRaw, cache_configuration, int32_t, -2);
    cache_info_full.supported_sram_type = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(cache_info_raw, SMBIOS_Struct_CacheRaw, supported_sram_type, int32_t, -2);
    cache_info_full.current_sram_type = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(cache_info_raw, SMBIOS_Struct_CacheRaw, current_sram_type, int32_t, -2);

    return cache_info_full;
}

SMBIOS_DEFINE_GET_INFO(SMBIOS_get_cache_info, CacheInfo, SMBIOS_Struct_CacheRaw, 07)
