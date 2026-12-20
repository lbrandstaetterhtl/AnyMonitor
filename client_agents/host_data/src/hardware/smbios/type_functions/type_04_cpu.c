#include "../type_structs/type_04_cpu_struct.h"

#include "../smbios_string.h"
#include "../smbios_types.h"

#include "../../../shared/makros.h"


static int8_t _Get_installed_state(SMBIOS_Struct_ProcessorRaw* cpu_info_raw)
{
    int32_t value = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(cpu_info_raw, SMBIOS_Struct_ProcessorRaw, status, int32_t, -2);
    return value < 0 ? (int8_t)value : (int8_t)IS_BIT_SET(value, 6);
}

static int32_t _Get_cpu_status(SMBIOS_Struct_ProcessorRaw* cpu_info_raw)
{
    int32_t value = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(cpu_info_raw, SMBIOS_Struct_ProcessorRaw, status, int32_t, -2);
    if (value < 0)
        return value;
    value = (int32_t)KEEP_LOW_BITS(value, 3);
    return value == 0 || value == 5 || value == 6 ? -1 : value;
}

static int32_t _Get_count(SMBiosData* bios_data, int32_t value, int32_t extended_value)
{
    if (value == 0xFF && bios_data->major_version >= 3 && extended_value != -2)
        value = extended_value;
    return value == 0 || value == 0xFFFF ? -1 : value;
}

static int32_t _Get_core_count(SMBiosData* bios_data, SMBIOS_Struct_ProcessorRaw* cpu_info_raw)
{
    return _Get_count(bios_data,
        SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(cpu_info_raw, SMBIOS_Struct_ProcessorRaw, core_count, int32_t, -2),
        SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(cpu_info_raw, SMBIOS_Struct_ProcessorRaw, core_count_2, int32_t, -2));
}

static int32_t _Get_core_enabled(SMBiosData* bios_data, SMBIOS_Struct_ProcessorRaw* cpu_info_raw)
{
    return _Get_count(bios_data,
        SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(cpu_info_raw, SMBIOS_Struct_ProcessorRaw, core_enabled, int32_t, -2),
        SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(cpu_info_raw, SMBIOS_Struct_ProcessorRaw, core_enabled_2, int32_t, -2));
}

static int32_t _Get_thread_count(SMBiosData* bios_data, SMBIOS_Struct_ProcessorRaw* cpu_info_raw)
{
    return _Get_count(bios_data,
        SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(cpu_info_raw, SMBIOS_Struct_ProcessorRaw, thread_count, int32_t, -2),
        SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(cpu_info_raw, SMBIOS_Struct_ProcessorRaw, thread_count_2, int32_t, -2));
}

static int32_t _Get_thread_enabled(SMBIOS_Struct_ProcessorRaw* cpu_info_raw)
{
    int32_t value = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(cpu_info_raw, SMBIOS_Struct_ProcessorRaw, thread_enabled, int32_t, -2);
    return value == 0 || value == 0xFFFF ? -1 : value;
}

static int32_t _Get_processor_family(SMBiosData* bios_data, SMBIOS_Struct_ProcessorRaw* cpu_info_raw)
{
    int32_t value = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(cpu_info_raw, SMBIOS_Struct_ProcessorRaw, processor_family, int32_t, -2);
    if (value == 0xFE && (bios_data->major_version > 2 || (bios_data->major_version == 2 && bios_data->minor_version >= 6)))
        value = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(cpu_info_raw, SMBIOS_Struct_ProcessorRaw, processor_family_2, int32_t, -2);
    return value == 0 || value == 2 || value == 0xFF || value == 0xFFFF ? -1 : value;
}

static int32_t _Get_voltage(SMBIOS_Struct_ProcessorRaw* cpu_info_raw)
{
    int32_t value = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(cpu_info_raw, SMBIOS_Struct_ProcessorRaw, voltage, int32_t, -2);
    if (value < 0)
        return value;
    // Legacy bits indicate supported voltages, not an actual voltage.
    if (!IS_BIT_SET(value, 7) || KEEP_LOW_BITS(value, 7) == 0)
        return -1;
    return (int32_t)KEEP_LOW_BITS(value, 7) * 100;
}

static void _Get_processor_id(SMBIOS_Struct_ProcessorRaw* cpu_info_raw, char dest[17])
{
    if (cpu_info_raw->header.length < 0x10)
        return;
    const char* hex = "0123456789abcdef";
    for (size_t i = 0; i < 8; i++)
    {
        dest[i * 2] = hex[cpu_info_raw->processor_id[i] >> 4];
        dest[i * 2 + 1] = hex[cpu_info_raw->processor_id[i] & 0x0F];
    }
    dest[16] = '\0';
}


CPUInfoDefault SMBIOS_PARSE_TYPE_04_DEFAULT(
    SMBiosData* bios_data,
    SMBIOS_Struct_ProcessorRaw* cpu_info_raw,
    SMBiosStringArea* string_area
)
{
    CPUInfoDefault cpu_info_default = {0};


    cpu_info_default.installed_state = _Get_installed_state(cpu_info_raw);
    cpu_info_default.manufacturer = SMBIOS_GET_STRING(string_area, cpu_info_raw, SMBIOS_Struct_ProcessorRaw, manufacturer);
    cpu_info_default.processor_version = SMBIOS_GET_STRING(string_area, cpu_info_raw, SMBIOS_Struct_ProcessorRaw, processor_version);
    cpu_info_default.socket_designation = SMBIOS_GET_STRING(string_area, cpu_info_raw, SMBIOS_Struct_ProcessorRaw, socket_designation);
    cpu_info_default.core_count = _Get_core_count(bios_data, cpu_info_raw);
    cpu_info_default.thread_count = _Get_thread_count(bios_data, cpu_info_raw);
    cpu_info_default.max_speed_mhz = SMBIOS_GET_FIELD_WITH_UNKNOWN(cpu_info_raw, SMBIOS_Struct_ProcessorRaw, max_speed, int32_t, 0);
    cpu_info_default.current_speed_mhz = SMBIOS_GET_FIELD_WITH_UNKNOWN(cpu_info_raw, SMBIOS_Struct_ProcessorRaw, current_speed, int32_t, 0);

    return cpu_info_default;
}


CPUInfoDetailed SMBIOS_PARSE_TYPE_04_DETAILED(
    SMBiosData* bios_data,
    SMBIOS_Struct_ProcessorRaw* cpu_info_raw,
    SMBiosStringArea* string_area
)
{
    CPUInfoDetailed cpu_info_detailed = {0};


    cpu_info_detailed.core_enabled = _Get_core_enabled(bios_data, cpu_info_raw);
    cpu_info_detailed.thread_enabled = _Get_thread_enabled(cpu_info_raw);
    cpu_info_detailed.external_clock_mhz = SMBIOS_GET_FIELD_WITH_UNKNOWN(cpu_info_raw, SMBIOS_Struct_ProcessorRaw, external_clock, int32_t, 0);
    cpu_info_detailed.voltage_mv = _Get_voltage(cpu_info_raw);
    cpu_info_detailed.serial_number = SMBIOS_GET_STRING(string_area, cpu_info_raw, SMBIOS_Struct_ProcessorRaw, serial_number);
    cpu_info_detailed.asset_tag = SMBIOS_GET_STRING(string_area, cpu_info_raw, SMBIOS_Struct_ProcessorRaw, asset_tag);
    cpu_info_detailed.part_number = SMBIOS_GET_STRING(string_area, cpu_info_raw, SMBIOS_Struct_ProcessorRaw, part_number);
    cpu_info_detailed.socket_type = SMBIOS_GET_STRING(string_area, cpu_info_raw, SMBIOS_Struct_ProcessorRaw, socket_type);
    cpu_info_detailed.processor_type = SMBIOS_GET_FIELD_WITH_UNKNOWN(cpu_info_raw, SMBIOS_Struct_ProcessorRaw, processor_type, int32_t, 2);
    cpu_info_detailed.processor_family = _Get_processor_family(bios_data, cpu_info_raw);
    cpu_info_detailed.cpu_status = _Get_cpu_status(cpu_info_raw);

    return cpu_info_detailed;
}


CPUInfoFull SMBIOS_PARSE_TYPE_04_FULL(
    SMBiosData* bios_data,
    SMBIOS_Struct_ProcessorRaw* cpu_info_raw,
    SMBiosStringArea* string_area
)
{
    CPUInfoFull cpu_info_full = {0};

    (void)bios_data;
    (void)string_area;

    cpu_info_full.handle = cpu_info_raw->header.handle;
    _Get_processor_id(cpu_info_raw, cpu_info_full.processor_id);
    cpu_info_full.voltage_raw = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(cpu_info_raw, SMBIOS_Struct_ProcessorRaw, voltage, int32_t, -2);
    cpu_info_full.status_raw = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(cpu_info_raw, SMBIOS_Struct_ProcessorRaw, status, int32_t, -2);
    cpu_info_full.processor_upgrade = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(cpu_info_raw, SMBIOS_Struct_ProcessorRaw, processor_upgrade, int32_t, -2);
    cpu_info_full.l1_cache_handle = SMBIOS_GET_FIELD_WITH_UNKNOWN(cpu_info_raw, SMBIOS_Struct_ProcessorRaw, l1_cache_handle, int32_t, 0xFFFF);
    cpu_info_full.l2_cache_handle = SMBIOS_GET_FIELD_WITH_UNKNOWN(cpu_info_raw, SMBIOS_Struct_ProcessorRaw, l2_cache_handle, int32_t, 0xFFFF);
    cpu_info_full.l3_cache_handle = SMBIOS_GET_FIELD_WITH_UNKNOWN(cpu_info_raw, SMBIOS_Struct_ProcessorRaw, l3_cache_handle, int32_t, 0xFFFF);
    cpu_info_full.processor_characteristics = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(cpu_info_raw, SMBIOS_Struct_ProcessorRaw, processor_characteristics, int32_t, -2);

    return cpu_info_full;
}

SMBIOS_DEFINE_GET_INFO(SMBIOS_get_cpu_info, CPUInfo, SMBIOS_Struct_ProcessorRaw, 04)
