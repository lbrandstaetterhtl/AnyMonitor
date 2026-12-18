#include "../type_structs/type_17_ram_struct.h"
#include "../../../shared/makros.h"

#include "../smbios_string.h"
#include "../../../shared/read.h"

#include "../smbios_types.h"

//Every RAM default information, the most basic informations you can get

//RAM DEFAULT FUNCTIONS START

#define MiB_TO_BYTES_MULTIPLIER 1048576
#define KiB_TO_BYTES_MULTIPLIER 1024

//Gets the installed state of the ram slot. 0 not installed, 1 installed, else error getting value
static int8_t _Get_default_installed_state(SMBIOS_Struct_MemoryDeviceRaw* ram_info_raw)
{

    int32_t installed_amount = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(ram_info_raw, SMBIOS_Struct_MemoryDeviceRaw, size , int32_t, -2);

    
    if (installed_amount == 0xFFFF)
        return -1;
    if (installed_amount == -2)
        return -2;
    return installed_amount != 0;
}

//Gets the ram capacity of the RAM stick in bytes
//normal size: check bit 15, if bit 15 == 0 then it is MiB, if 1 then KiB
//extended_size: Bit 31 must be 0 since it is reserved. Always in MiB
int64_t _Get_default_ram_capacity(SMBiosData* bios_data,SMBIOS_Struct_MemoryDeviceRaw* ram_info_raw)
{
    int64_t ram_capacity = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(ram_info_raw, SMBIOS_Struct_MemoryDeviceRaw, size, int64_t, -2);;
 

    if (ram_capacity == 0xFFFF)
        return -1;

    if (ram_capacity < 0)
        return ram_capacity;

//Since SMBIOS 2.7 use extended size instead of size if size == 0x7FFF
    if (
        ram_capacity == 0x7FFF &&
        (bios_data->major_version > 2 || 
        (bios_data->major_version == 2 && bios_data->minor_version >= 7))
    )
    {

        ram_capacity = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(ram_info_raw, SMBIOS_Struct_MemoryDeviceRaw, extended_size, int64_t, -2);
        if (ram_capacity < 0)
            return ram_capacity;

        if (IS_BIT_SET(ram_capacity, 31))
            return -1;

        
        ram_capacity *= MiB_TO_BYTES_MULTIPLIER;
        
    }
//Either bios version is lower than 2.7 or RAM Capacity is smaller than 0x7FFF
    else
    {
        
        if (IS_BIT_SET(ram_capacity, 15))
        {
            ram_capacity = KEEP_LOW_BITS(ram_capacity, 15);
            ram_capacity *= KiB_TO_BYTES_MULTIPLIER;
        }   
            
        else
            ram_capacity *= MiB_TO_BYTES_MULTIPLIER;
    }

    return ram_capacity;
}

//Gets the speed of the ram stick in MT/s
//Older BIOS previous to SMBIOS 3.1 sometimes used MHz and sometimes already used MT. Too lazy now lol
static int64_t _Get_default_speed_mt(SMBiosData* bios_data, SMBIOS_Struct_MemoryDeviceRaw* ram_info_raw)
{
    int64_t ram_speed = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(ram_info_raw, SMBIOS_Struct_MemoryDeviceRaw, speed, int64_t, -2);
    if (ram_speed == 0x0000)
        return -1;

    if (ram_speed < 0)
        return -2;
//Since SMBIOS 3.3 use extended speed i
    if (
        ram_speed == 0xFFFF &&
        (bios_data->major_version > 3 ||
        (bios_data->major_version >= 3 && bios_data->minor_version >= 3))
    )
    {
//Bit 31 is reserved
        ram_speed = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(ram_info_raw, SMBIOS_Struct_MemoryDeviceRaw, extended_speed, int64_t, -2);
        if (ram_speed < 0)
            return ram_speed;
        
        if (IS_BIT_SET(ram_speed, 31))
            return -1;
        
    }
    return ram_speed;
}


static int64_t _Get_default_configured_speed_mt(SMBiosData* bios_data, SMBIOS_Struct_MemoryDeviceRaw* ram_info_raw)
{
    int64_t configured_speed = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(ram_info_raw, SMBIOS_Struct_MemoryDeviceRaw, configured_memory_speed, int64_t, -2);
    if (configured_speed == 0x0000)
        return -1;

    if (configured_speed < 0)
        return -2;
//Since SMBIOS 3.3 use extended speed i
    if (
        configured_speed == 0xFFFF &&
        (bios_data->major_version > 3 ||
        (bios_data->major_version >= 3 && bios_data->minor_version >= 3))
    )
    {
//Bit 31 is reserved
        configured_speed = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(ram_info_raw, SMBIOS_Struct_MemoryDeviceRaw, extended_configured_memory_speed, int64_t, -2);
        if (configured_speed < 0)
            return configured_speed;
            
        if (IS_BIT_SET(configured_speed, 31))
            return -1;
        
    }
    return configured_speed;
}

// Mapping for memory_type
#define SMBIOS_MEMORY_CASE(name) \
    case SMBIOS_MEMORY_##name: return #name;

typedef enum
{
    SMBIOS_MEMORY_OTHER   = 0x01,
    SMBIOS_MEMORY_UNKNOWN = 0x02,

    SMBIOS_MEMORY_DDR     = 0x12,
    SMBIOS_MEMORY_DDR2    = 0x13,
    SMBIOS_MEMORY_DDR3    = 0x18,
    SMBIOS_MEMORY_DDR4    = 0x1A,

    SMBIOS_MEMORY_LPDDR   = 0x1B,
    SMBIOS_MEMORY_LPDDR2  = 0x1C,
    SMBIOS_MEMORY_LPDDR3  = 0x1D,
    SMBIOS_MEMORY_LPDDR4  = 0x1E,

    SMBIOS_MEMORY_HBM     = 0x20,
    SMBIOS_MEMORY_HBM2    = 0x21,

    SMBIOS_MEMORY_DDR5    = 0x22,
    SMBIOS_MEMORY_LPDDR5  = 0x23,
    SMBIOS_MEMORY_HBM3    = 0x24,
    SMBIOS_MEMORY_MRDIMM  = 0x25,
    SMBIOS_MEMORY_LPDDR6  = 0x26

} SMBIOSMemoryType;

static const char* _Get_default_ram_type(SMBIOS_Struct_MemoryDeviceRaw* ram_info_raw)
{
    int16_t memory_type_int = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(ram_info_raw, SMBIOS_Struct_MemoryDeviceRaw, memory_type, int16_t, -2);
    switch (memory_type_int)
    {
        SMBIOS_MEMORY_CASE(OTHER)
        SMBIOS_MEMORY_CASE(UNKNOWN)

        SMBIOS_MEMORY_CASE(DDR)
        SMBIOS_MEMORY_CASE(DDR2)
        SMBIOS_MEMORY_CASE(DDR3)
        SMBIOS_MEMORY_CASE(DDR4)
        SMBIOS_MEMORY_CASE(DDR5)

        SMBIOS_MEMORY_CASE(LPDDR)
        SMBIOS_MEMORY_CASE(LPDDR2)
        SMBIOS_MEMORY_CASE(LPDDR3)
        SMBIOS_MEMORY_CASE(LPDDR4)
        SMBIOS_MEMORY_CASE(LPDDR5)
        SMBIOS_MEMORY_CASE(LPDDR6)

        SMBIOS_MEMORY_CASE(HBM)
        SMBIOS_MEMORY_CASE(HBM2)
        SMBIOS_MEMORY_CASE(HBM3)

        SMBIOS_MEMORY_CASE(MRDIMM)

        default:
            return "INVALID_TYPE";
    }
}



//RAM DEFAULT FUNCTIONS END


RAMInfoDefault SMBIOS_PARSE_TYPE_17_DEFAULT(
    SMBiosData* bios_data, 
    SMBIOS_Struct_MemoryDeviceRaw* ram_info_raw, 
    SMBiosStringArea* string_area
)
{
    RAMInfoDefault ram_info_default = {
        .installed_state = -2,

        .capacity_bytes = -2,

        .speed_mt = -2,
        .configured_speed_mt = -2,

        .memory_type = NULL,

        .device_locator = NULL,
        
    };

    ram_info_default.installed_state = _Get_default_installed_state(ram_info_raw);
    ram_info_default.capacity_bytes = _Get_default_ram_capacity(bios_data, ram_info_raw);
    ram_info_default.speed_mt = _Get_default_speed_mt(bios_data, ram_info_raw);
    ram_info_default.configured_speed_mt = _Get_default_configured_speed_mt(bios_data, ram_info_raw);
    ram_info_default.memory_type = _Get_default_ram_type(ram_info_raw);
    ram_info_default.device_locator = SMBIOS_GET_STRING(string_area, ram_info_raw, SMBIOS_Struct_MemoryDeviceRaw, device_locator);
   

    return ram_info_default;

}





//RAM DETAILED FUNCTIONS START

typedef enum
{
    SMBIOS_FORM_FACTOR_OTHER            = 0x01,
    SMBIOS_FORM_FACTOR_UNKNOWN          = 0x02,
    SMBIOS_FORM_FACTOR_SIMM             = 0x03,
    SMBIOS_FORM_FACTOR_SIP              = 0x04,
    SMBIOS_FORM_FACTOR_CHIP             = 0x05,
    SMBIOS_FORM_FACTOR_DIP              = 0x06,
    SMBIOS_FORM_FACTOR_ZIP              = 0x07,
    SMBIOS_FORM_FACTOR_PROPRIETARY_CARD = 0x08,
    SMBIOS_FORM_FACTOR_DIMM             = 0x09,
    SMBIOS_FORM_FACTOR_TSOP             = 0x0A,
    SMBIOS_FORM_FACTOR_ROW_OF_CHIPS     = 0x0B,
    SMBIOS_FORM_FACTOR_RIMM             = 0x0C,
    SMBIOS_FORM_FACTOR_SODIMM           = 0x0D,
    SMBIOS_FORM_FACTOR_SRIMM            = 0x0E,
    SMBIOS_FORM_FACTOR_FB_DIMM          = 0x0F,
    SMBIOS_FORM_FACTOR_DIE              = 0x10,
    SMBIOS_FORM_FACTOR_CAMM             = 0x11,
    SMBIOS_FORM_FACTOR_CUDIMM           = 0x12,
    SMBIOS_FORM_FACTOR_CSODIMM          = 0x13

} SMBIOSMemoryFormFactor;

#define SMBIOS_FORM_FACTOR_CASE(name) \
    case SMBIOS_FORM_FACTOR_##name: return #name;

static const char* _Get_detailed_form_factor(SMBIOS_Struct_MemoryDeviceRaw* ram_info_raw)
{
  
    int16_t form_factor_int = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(ram_info_raw, SMBIOS_Struct_MemoryDeviceRaw, form_factor, int16_t, -2);
    if (form_factor_int < 0)
        return NULL;

    switch (form_factor_int)
    {
        SMBIOS_FORM_FACTOR_CASE(OTHER)
        SMBIOS_FORM_FACTOR_CASE(UNKNOWN)

        SMBIOS_FORM_FACTOR_CASE(SIMM)
        SMBIOS_FORM_FACTOR_CASE(SIP)
        SMBIOS_FORM_FACTOR_CASE(CHIP)
        SMBIOS_FORM_FACTOR_CASE(DIP)
        SMBIOS_FORM_FACTOR_CASE(ZIP)

        SMBIOS_FORM_FACTOR_CASE(PROPRIETARY_CARD)
        SMBIOS_FORM_FACTOR_CASE(DIMM)
        SMBIOS_FORM_FACTOR_CASE(TSOP)
        SMBIOS_FORM_FACTOR_CASE(ROW_OF_CHIPS)
        SMBIOS_FORM_FACTOR_CASE(RIMM)
        SMBIOS_FORM_FACTOR_CASE(SODIMM)

        SMBIOS_FORM_FACTOR_CASE(SRIMM)
        SMBIOS_FORM_FACTOR_CASE(FB_DIMM)
        SMBIOS_FORM_FACTOR_CASE(DIE)
        SMBIOS_FORM_FACTOR_CASE(CAMM)

        SMBIOS_FORM_FACTOR_CASE(CUDIMM)
        SMBIOS_FORM_FACTOR_CASE(CSODIMM)

        default:
            return NULL;
    }
}

int16_t _Get_detailed_ranks(SMBiosData* bios_data,SMBIOS_Struct_MemoryDeviceRaw* ram_info_raw)
{
    
    int16_t ranks = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(ram_info_raw, SMBIOS_Struct_MemoryDeviceRaw, attributes, int16_t, -2);
    if (ranks < 0)
        return ranks;

    if (
        bios_data->major_version > 3 ||
        (bios_data->major_version == 3 && bios_data->minor_version >= 10)
    )
        ranks = KEEP_LOW_BITS(ranks, 5);
    else
        ranks = KEEP_LOW_BITS(ranks, 4);

    return ranks == 0 ? -1 : ranks;

}


//RAM DETAILED FUNCTIONS END


RAMInfoDetailed SMBIOS_PARSE_TYPE_17_DETAILED(
    SMBiosData* bios_data, 
    SMBIOS_Struct_MemoryDeviceRaw* ram_info_raw, 
    SMBiosStringArea* string_area
)
{
    RAMInfoDetailed ram_info_detailed = {
        .manufacturer = NULL,
        .serial_number = NULL,
        .asset_tag = NULL,
        .part_number = NULL,
        .bank_locator = NULL,
        .firmware_version = NULL,

        .form_factor = NULL,
        .ranks = -2,

        .total_width_bits = -2,
        .data_width_bits = -2,

        .minimum_voltage_mv = -2,
        .maximum_voltage_mv = -2,
        .configured_voltage_mv = -2

    };

    ram_info_detailed.manufacturer = SMBIOS_GET_STRING(string_area, ram_info_raw, SMBIOS_Struct_MemoryDeviceRaw, manufacturer);
    ram_info_detailed.serial_number = SMBIOS_GET_STRING(string_area, ram_info_raw, SMBIOS_Struct_MemoryDeviceRaw, serial_number);
    ram_info_detailed.asset_tag = SMBIOS_GET_STRING(string_area, ram_info_raw, SMBIOS_Struct_MemoryDeviceRaw, asset_tag);
    ram_info_detailed.part_number = SMBIOS_GET_STRING(string_area, ram_info_raw, SMBIOS_Struct_MemoryDeviceRaw, part_number);
    ram_info_detailed.bank_locator = SMBIOS_GET_STRING(string_area, ram_info_raw, SMBIOS_Struct_MemoryDeviceRaw, bank_locator);
    ram_info_detailed.firmware_version = SMBIOS_GET_STRING(string_area, ram_info_raw, SMBIOS_Struct_MemoryDeviceRaw, firmware_version);

    ram_info_detailed.form_factor = _Get_detailed_form_factor(ram_info_raw);

    ram_info_detailed.ranks = _Get_detailed_ranks(bios_data, ram_info_raw);

    ram_info_detailed.total_width_bits = SMBIOS_GET_FIELD_WITH_UNKNOWN(ram_info_raw, SMBIOS_Struct_MemoryDeviceRaw, total_width, int32_t, 0xFFFF);
    ram_info_detailed.data_width_bits = SMBIOS_GET_FIELD_WITH_UNKNOWN(ram_info_raw, SMBIOS_Struct_MemoryDeviceRaw, data_width, int32_t, 0xFFFF);

    ram_info_detailed.minimum_voltage_mv = SMBIOS_GET_FIELD_WITH_UNKNOWN(ram_info_raw, SMBIOS_Struct_MemoryDeviceRaw, minimum_voltage, int32_t, 0);
    ram_info_detailed.maximum_voltage_mv = SMBIOS_GET_FIELD_WITH_UNKNOWN(ram_info_raw, SMBIOS_Struct_MemoryDeviceRaw, maximum_voltage, int32_t, 0);
    ram_info_detailed.configured_voltage_mv = SMBIOS_GET_FIELD_WITH_UNKNOWN(ram_info_raw, SMBIOS_Struct_MemoryDeviceRaw, configured_voltage, int32_t, 0);

    return ram_info_detailed;

}


//RAM FULL FUNCTIONS START
typedef enum
{
    SMBIOS_MEMORY_TECHNOLOGY_OTHER            = 0x01,
    SMBIOS_MEMORY_TECHNOLOGY_UNKNOWN          = 0x02,
    SMBIOS_MEMORY_TECHNOLOGY_DRAM             = 0x03,
    SMBIOS_MEMORY_TECHNOLOGY_NVDIMM_N         = 0x04,
    SMBIOS_MEMORY_TECHNOLOGY_NVDIMM_F         = 0x05,
    SMBIOS_MEMORY_TECHNOLOGY_NVDIMM_P         = 0x06,
    SMBIOS_MEMORY_TECHNOLOGY_INTEL_OPTANE     = 0x07,
    SMBIOS_MEMORY_TECHNOLOGY_MRDIMM          = 0x08, //deprecated

} SMBIOSMemoryTechnology;

#define SMBIOS_MEMORY_TECHNOLOGY_CASE(name) \
    case SMBIOS_MEMORY_TECHNOLOGY_##name: return #name;

static const char* _Get_full_memory_technology(SMBIOS_Struct_MemoryDeviceRaw* ram_info_raw)
{
  
    int16_t memory_technology_int = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(ram_info_raw, SMBIOS_Struct_MemoryDeviceRaw, memory_technology, int16_t, -2);
    if (memory_technology_int < 0)
        return NULL;

    switch (memory_technology_int)
    {
        
        SMBIOS_MEMORY_TECHNOLOGY_CASE(OTHER)
        SMBIOS_MEMORY_TECHNOLOGY_CASE(UNKNOWN)
        SMBIOS_MEMORY_TECHNOLOGY_CASE(DRAM)

        SMBIOS_MEMORY_TECHNOLOGY_CASE(NVDIMM_N)
        SMBIOS_MEMORY_TECHNOLOGY_CASE(NVDIMM_F)
        SMBIOS_MEMORY_TECHNOLOGY_CASE(NVDIMM_P)

        SMBIOS_MEMORY_TECHNOLOGY_CASE(INTEL_OPTANE)
        SMBIOS_MEMORY_TECHNOLOGY_CASE(MRDIMM)

      

        default:
            return NULL;
    }
}


int64_t _Get_full_size_bytes(SMBIOS_Struct_MemoryDeviceRaw* ram_info_raw, size_t offset)
{
    size_t uint64_size = sizeof(uint64_t);
    if (ram_info_raw->header.length < offset + uint64_size)
        return -2;
    
    
    uint64_t value = read_u64(
        (const uint8_t*)ram_info_raw + offset
    );

    if (value == UINT64_MAX)
        return -1;

    if (value > INT64_MAX)
        return -3;
    
    
    return (int64_t)value;
}


//RAM FULL FUNCTIONS END

RAMInfoFull SMBIOS_PARSE_TYPE_17_FULL(
    SMBiosData* bios_data,
    SMBIOS_Struct_MemoryDeviceRaw* ram_info_raw,
    SMBiosStringArea* string_area
)
{
    RAMInfoFull ram_info_full = {
        .handle = -2,
        .physical_memory_array_handle = -2,
        .memory_error_information_handle = -2,

        .device_set = -2,

        .type_detail = -2,

        .memory_technology = NULL,
        .memory_operating_mode_capability = -2,

        .non_volatile_size_bytes = -2,
        .volatile_size_bytes = -2,
        .cache_size_bytes = -2,
        .logical_size_bytes = -2,

        .module_manufacturer_id = -2,
        .module_product_id = -2,

        .memory_subsystem_controller_manufacturer_id = -2,
        .memory_subsystem_controller_product_id = -2,

        .pmic0_manufacturer_id = -2,
        .pmic0_revision_number = -2,

        .rcd_manufacturer_id = -2,
        .rcd_revision_number = -2
    };

    // Currently unused, void it so compiler doesn't complain
    (void)bios_data;
    (void)string_area;

    // Handles
    ram_info_full.handle = ram_info_raw->header.handle;
    ram_info_full.physical_memory_array_handle = SMBIOS_GET_FIELD_WITH_UNKNOWN(ram_info_raw, SMBIOS_Struct_MemoryDeviceRaw, physical_memory_array_handle, int32_t, 0xFFFF);
    ram_info_full.memory_error_information_handle = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(ram_info_raw, SMBIOS_Struct_MemoryDeviceRaw, memory_error_information_handle, int32_t, -2);


    // Device Set
    ram_info_full.device_set = SMBIOS_GET_FIELD_WITH_UNKNOWN(ram_info_raw, SMBIOS_Struct_MemoryDeviceRaw, device_set, int16_t, 0xFF);


    // Memory Type Detail and Technology
    ram_info_full.type_detail = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(ram_info_raw, SMBIOS_Struct_MemoryDeviceRaw, type_detail, int32_t, -2);
    
    ram_info_full.memory_technology = _Get_full_memory_technology(ram_info_raw);

    ram_info_full.memory_operating_mode_capability = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(ram_info_raw, SMBIOS_Struct_MemoryDeviceRaw, memory_operating_mode_capability, int32_t, -2);


    // Memory Sizes
    // TODO: Implement _Get_full_size_bytes()
    ram_info_full.non_volatile_size_bytes = _Get_full_size_bytes(ram_info_raw, offsetof(SMBIOS_Struct_MemoryDeviceRaw, non_volatile_size));
    ram_info_full.volatile_size_bytes = _Get_full_size_bytes(ram_info_raw, offsetof(SMBIOS_Struct_MemoryDeviceRaw, volatile_size));
    ram_info_full.cache_size_bytes = _Get_full_size_bytes(ram_info_raw, offsetof(SMBIOS_Struct_MemoryDeviceRaw, cache_size));
    ram_info_full.logical_size_bytes = _Get_full_size_bytes(ram_info_raw, offsetof(SMBIOS_Struct_MemoryDeviceRaw, logical_size));


    // Module IDs
    ram_info_full.module_manufacturer_id = SMBIOS_GET_FIELD_WITH_UNKNOWN(ram_info_raw, SMBIOS_Struct_MemoryDeviceRaw, module_manufacturer_id, int32_t, 0x0000);
    ram_info_full.module_product_id = SMBIOS_GET_FIELD_WITH_UNKNOWN(ram_info_raw, SMBIOS_Struct_MemoryDeviceRaw, module_product_id, int32_t, 0x0000);


    // Memory Subsystem Controller IDs
    ram_info_full.memory_subsystem_controller_manufacturer_id = SMBIOS_GET_FIELD_WITH_UNKNOWN(ram_info_raw, SMBIOS_Struct_MemoryDeviceRaw, memory_subsystem_controller_manufacturer_id, int32_t, 0x0000);
    ram_info_full.memory_subsystem_controller_product_id = SMBIOS_GET_FIELD_WITH_UNKNOWN(ram_info_raw, SMBIOS_Struct_MemoryDeviceRaw, memory_subsystem_controller_product_id, int32_t, 0x0000);


    // PMIC0
    ram_info_full.pmic0_manufacturer_id = SMBIOS_GET_FIELD_WITH_UNKNOWN(ram_info_raw, SMBIOS_Struct_MemoryDeviceRaw, pmic0_manufacturer_id, int32_t, 0x0000);
    ram_info_full.pmic0_revision_number = SMBIOS_GET_FIELD_WITH_UNKNOWN(ram_info_raw, SMBIOS_Struct_MemoryDeviceRaw, pmic0_revision_number, int32_t, 0xFF00);


    // RCD
    ram_info_full.rcd_manufacturer_id = SMBIOS_GET_FIELD_WITH_UNKNOWN(ram_info_raw, SMBIOS_Struct_MemoryDeviceRaw, rcd_manufacturer_id, int32_t, 0x0000);
    ram_info_full.rcd_revision_number = SMBIOS_GET_FIELD_WITH_UNKNOWN(ram_info_raw, SMBIOS_Struct_MemoryDeviceRaw, rcd_revision_number, int32_t, 0xFF00);


    

    return ram_info_full;
}




RAMInfo SMBIOS_get_ram_info(
    SMBiosData* bios_data,
    SMBIOS_Struct_MemoryDeviceRaw* ram_info_raw,
    SMBiosStringArea* string_area,
    SMBiosDataDetailLevel detail_level
)
{
    RAMInfo ram_info = {
        .basic = SMBIOS_PARSE_TYPE_17_DEFAULT(bios_data, ram_info_raw, string_area),
        
    };
    if (detail_level >= SMBIOS_DATA_DETAIL_DETAILED)
    {
        ram_info.has_detailed_info = 1;
        ram_info.detailed = SMBIOS_PARSE_TYPE_17_DETAILED(bios_data, ram_info_raw, string_area);
    }
   
    if (detail_level >= SMBIOS_DATA_DETAIL_FULL)
    {
        ram_info.has_full_info = 1;
        ram_info.full = SMBIOS_PARSE_TYPE_17_FULL(bios_data, ram_info_raw, string_area);
    }

    return ram_info;
}