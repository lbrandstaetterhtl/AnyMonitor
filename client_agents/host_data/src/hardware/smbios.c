#include "smbios.h"

#include <stdint.h>



struct _SMBIOSHeader
{
    uint8_t type;
    uint8_t length;

    uint16_t handle;

};

typedef struct _SMBIOSHeader SMBIOSHeader;

static SMBBIOS_read_u16(const uint8_t* data)
{
    return (uint16_t)data[0] | ((uint16_t)data[1] << 8);
}

static SMBBIOS_read_u32(const uint8_t* data)
{
    return (uint32_t)data[0] |
            ((uint32_t)data[1] << 8) |
            ((uint32_t)data[2] << 16) |
            ((uint32_t)data[3] << 24);
}

static SMBIOS_read_u64(const uint8_t* data)
{
    return (uint64_t)data[0] |
            ((uint64_t)data[1] << 8) |
            ((uint64_t)data[2] << 16) |
            ((uint64_t)data[3] << 24) |
}

static SMBIOSHeader SMBIOS_parse_header(SMBBiosData* data)
{
    size_t read_pos = data->read_pos;


    uint8_t type = data->table_data[read_pos];
    uint8_t length = data->table_data[read_pos + 1];
    uint16_t handle =  SMBBIOS_read_u16(data->table_data + (read_pos + 2));


    SMBIOSHeader header = {
        .type = type,
        .length = length,
        .handle = handle
    };

    return header;

}