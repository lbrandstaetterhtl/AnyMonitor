#include "../type_structs/type_17_ram_struct.h"
#include "../../shared/makros.h"

#include "../smbios_string.h"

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
        if (IS_BIT_SET(configured_speed, 31))
            return -1;
        
    }
    return configured_speed;
}

// Mapping for memory_type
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


RAMInfoDefault SMBIOS_PARSE_TYPE_RAM(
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