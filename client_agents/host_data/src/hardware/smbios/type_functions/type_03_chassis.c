#include "../type_structs/type_03_chassis_struct.h"

#include "../smbios_string.h"
#include "../smbios_types.h"

#include "../../../shared/makros.h"


static int32_t _Get_chassis_type_id(SMBIOS_Struct_ChassisRaw* chassis_info_raw)
{
    int32_t value = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(chassis_info_raw, SMBIOS_Struct_ChassisRaw, type, int32_t, -2);
    return value < 0 ? value : (int32_t)KEEP_LOW_BITS(value, 7);
}

static const char* _Get_chassis_type(SMBIOS_Struct_ChassisRaw* chassis_info_raw)
{
    switch (_Get_chassis_type_id(chassis_info_raw))
    {
        case 1: return "OTHER";
        case 2: return "UNKNOWN";
        case 3: return "DESKTOP";
        case 4: return "LOW_PROFILE_DESKTOP";
        case 5: return "PIZZA_BOX";
        case 6: return "MINI_TOWER";
        case 7: return "TOWER";
        case 8: return "PORTABLE";
        case 9: return "LAPTOP";
        case 10: return "NOTEBOOK";
        case 11: return "HAND_HELD";
        case 12: return "DOCKING_STATION";
        case 13: return "ALL_IN_ONE";
        case 14: return "SUB_NOTEBOOK";
        case 15: return "SPACE_SAVING";
        case 16: return "LUNCH_BOX";
        case 17: return "MAIN_SERVER_CHASSIS";
        case 18: return "EXPANSION_CHASSIS";
        case 19: return "SUB_CHASSIS";
        case 20: return "BUS_EXPANSION_CHASSIS";
        case 21: return "PERIPHERAL_CHASSIS";
        case 22: return "RAID_CHASSIS";
        case 23: return "RACK_MOUNT_CHASSIS";
        case 24: return "SEALED_CASE_PC";
        case 25: return "MULTI_SYSTEM_CHASSIS";
        case 26: return "COMPACT_PCI";
        case 27: return "ADVANCED_TCA";
        case 28: return "BLADE";
        case 29: return "BLADE_ENCLOSURE";
        case 30: return "TABLET";
        case 31: return "CONVERTIBLE";
        case 32: return "DETACHABLE";
        case 33: return "IOT_GATEWAY";
        case 34: return "EMBEDDED_PC";
        case 35: return "MINI_PC";
        case 36: return "STICK_PC";
        case -2: return NULL;
        default: return "INVALID_TYPE";
    }
}

static int32_t _Get_lock_present(SMBIOS_Struct_ChassisRaw* chassis_info_raw)
{
    int32_t value = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(chassis_info_raw, SMBIOS_Struct_ChassisRaw, type, int32_t, -2);
    return value < 0 ? value : IS_BIT_SET(value, 7) ? 1 : -1;
}

// The SKU and rack fields follow the variable contained-element records.
static int32_t _Get_tail_byte(SMBiosData* bios_data, SMBIOS_Struct_ChassisRaw* chassis_info_raw, size_t offset)
{
    if (chassis_info_raw->header.length < 0x15)
        return -2;
    if (bios_data->major_version < 2 ||
        (bios_data->major_version == 2 && bios_data->minor_version < 7))
        return -2;
    if (offset > 0 && (bios_data->major_version < 3 ||
        (bios_data->major_version == 3 && bios_data->minor_version < 9)))
        return -2;
    size_t pos = 0x15 + (size_t)chassis_info_raw->contained_element_count * chassis_info_raw->contained_element_record_length + offset;
    if (pos >= chassis_info_raw->header.length)
        return -2;
    return bios_data->table_data[bios_data->read_pos + pos];
}

static int32_t _Get_height_u(SMBIOS_Struct_ChassisRaw* chassis_info_raw)
{
    int32_t value = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(chassis_info_raw, SMBIOS_Struct_ChassisRaw, height, int32_t, -2);
    // FFh indicates an extended rack height, not 255 U.
    return value == 0 || value == 0xFF ? -1 : value;
}

static const uint8_t* _Get_contained_elements(SMBiosData* bios_data, SMBIOS_Struct_ChassisRaw* chassis_info_raw)
{
    if (chassis_info_raw->header.length < 0x15 || chassis_info_raw->contained_element_count == 0 || chassis_info_raw->contained_element_record_length == 0)
        return NULL;
    size_t length = (size_t)chassis_info_raw->contained_element_count * chassis_info_raw->contained_element_record_length;
    if (length > (size_t)chassis_info_raw->header.length - 0x15)
        return NULL;
    return bios_data->table_data + bios_data->read_pos + 0x15;
}


ChassisInfoDefault SMBIOS_PARSE_TYPE_03_DEFAULT(
    SMBiosData* bios_data,
    SMBIOS_Struct_ChassisRaw* chassis_info_raw,
    SMBiosStringArea* string_area
)
{
    ChassisInfoDefault chassis_info_default = {0};

    (void)bios_data;

    chassis_info_default.manufacturer = SMBIOS_GET_STRING(string_area, chassis_info_raw, SMBIOS_Struct_ChassisRaw, manufacturer);
    chassis_info_default.chassis_type = _Get_chassis_type(chassis_info_raw);
    chassis_info_default.serial_number = SMBIOS_GET_STRING(string_area, chassis_info_raw, SMBIOS_Struct_ChassisRaw, serial_number);
    chassis_info_default.asset_tag = SMBIOS_GET_STRING(string_area, chassis_info_raw, SMBIOS_Struct_ChassisRaw, asset_tag);

    return chassis_info_default;
}


ChassisInfoDetailed SMBIOS_PARSE_TYPE_03_DETAILED(
    SMBiosData* bios_data,
    SMBIOS_Struct_ChassisRaw* chassis_info_raw,
    SMBiosStringArea* string_area
)
{
    ChassisInfoDetailed chassis_info_detailed = {0};


    chassis_info_detailed.version = SMBIOS_GET_STRING(string_area, chassis_info_raw, SMBIOS_Struct_ChassisRaw, version);
    chassis_info_detailed.lock_present = _Get_lock_present(chassis_info_raw);
    chassis_info_detailed.boot_up_state = SMBIOS_GET_FIELD_WITH_UNKNOWN(chassis_info_raw, SMBIOS_Struct_ChassisRaw, boot_up_state, int32_t, 2);
    chassis_info_detailed.power_supply_state = SMBIOS_GET_FIELD_WITH_UNKNOWN(chassis_info_raw, SMBIOS_Struct_ChassisRaw, power_supply_state, int32_t, 2);
    chassis_info_detailed.thermal_state = SMBIOS_GET_FIELD_WITH_UNKNOWN(chassis_info_raw, SMBIOS_Struct_ChassisRaw, thermal_state, int32_t, 2);
    chassis_info_detailed.security_status = SMBIOS_GET_FIELD_WITH_UNKNOWN(chassis_info_raw, SMBIOS_Struct_ChassisRaw, security_status, int32_t, 2);
    chassis_info_detailed.height_u = _Get_height_u(chassis_info_raw);
    chassis_info_detailed.power_cords = SMBIOS_GET_FIELD_WITH_UNKNOWN(chassis_info_raw, SMBIOS_Struct_ChassisRaw, power_cords, int32_t, 0);
    chassis_info_detailed.sku_number = SMBIOS_get_string_by_index(string_area, _Get_tail_byte(bios_data, chassis_info_raw, 0));

    return chassis_info_detailed;
}


ChassisInfoFull SMBIOS_PARSE_TYPE_03_FULL(
    SMBiosData* bios_data,
    SMBIOS_Struct_ChassisRaw* chassis_info_raw,
    SMBiosStringArea* string_area
)
{
    ChassisInfoFull chassis_info_full = {0};

    (void)string_area;

    chassis_info_full.handle = chassis_info_raw->header.handle;
    chassis_info_full.chassis_type_id = _Get_chassis_type_id(chassis_info_raw);
    chassis_info_full.oem_defined = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(chassis_info_raw, SMBIOS_Struct_ChassisRaw, oem_defined, int64_t, -2);
    chassis_info_full.contained_element_count = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(chassis_info_raw, SMBIOS_Struct_ChassisRaw, contained_element_count, int32_t, -2);
    chassis_info_full.contained_element_record_length = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(chassis_info_raw, SMBIOS_Struct_ChassisRaw, contained_element_record_length, int32_t, -2);
    chassis_info_full.contained_elements = _Get_contained_elements(bios_data, chassis_info_raw);
    chassis_info_full.rack_type = _Get_tail_byte(bios_data, chassis_info_raw, 1);
    chassis_info_full.rack_height = _Get_tail_byte(bios_data, chassis_info_raw, 2);

    return chassis_info_full;
}

SMBIOS_DEFINE_GET_INFO(SMBIOS_get_chassis_info, ChassisInfo, SMBIOS_Struct_ChassisRaw, 03)
