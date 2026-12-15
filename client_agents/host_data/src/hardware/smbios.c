#include "smbios.h"
#include "smbios_types.h"

#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include "../platform/windows/smbios_windows.h"
#elif __linux__
#include "../platform/linux/smbios_linux.h"

#endif

static uint16_t SMBBIOS_read_u16(const uint8_t *data)
{
    return (uint16_t)data[0] | ((uint16_t)data[1] << 8);
}

static uint32_t SMBBIOS_read_u32(const uint8_t *data)
{
    return (uint32_t)data[0] |
           ((uint32_t)data[1] << 8) |
           ((uint32_t)data[2] << 16) |
           ((uint32_t)data[3] << 24);
}

static uint64_t SMBIOS_read_u64(const uint8_t *data)
{
    return (uint64_t)data[0] |
           ((uint64_t)data[1] << 8) |
           ((uint64_t)data[2] << 16) |
           ((uint64_t)data[3] << 24) |
           ((uint64_t)data[4] << 32) |
           ((uint64_t)data[5] << 40) |
           ((uint64_t)data[6] << 48) |
           ((uint64_t)data[7] << 56);
}

static SMBiosHeader _SMBIOS_get_header(SMBiosData *data)
{
    size_t read_pos = data->read_pos;

    uint8_t type = data->table_data[read_pos];
    uint8_t length = data->table_data[read_pos + 1];
    uint16_t handle = SMBBIOS_read_u16(data->table_data + (read_pos + 2));

    SMBiosHeader header = {
        .type = type,
        .length = length,
        .handle = handle};

    data->read_pos += 4;

    return header;
}

/*
This function is used to skip strings which are saved after bios data raw table
Mainly used to skip strings when table type is unsupported
Every string end with a 0 (Like in C :O). Strings end is marked with a second 0 after a string
*/
static int _SMBIOS_find_next_table(SMBiosData *bios_data)
{
    const size_t cur_read_pos = bios_data->read_pos;
    const size_t max_read_pos = bios_data->length;
    size_t pos = 0;

    while (cur_read_pos + pos < max_read_pos)
    {

        if (cur_read_pos + pos + 1 >= max_read_pos)
            break;

        if (
            bios_data->table_data[cur_read_pos + pos] == 0 &&
            bios_data->table_data[cur_read_pos + pos + 1] == 0
        )
        {
            pos += 2;
            bios_data->read_pos += pos;
            return 0;
        }
            
        pos++;
    }

    return 1;
}


static void _SMBIOS_copy_raw_struct_from_tables(
    void* dest,
    size_t dest_size,
    const SMBiosData* bios_data,
    SMBiosHeader header
)
{
    size_t copy_length = header.length;

    if (copy_length > dest_size)
        copy_length = dest_size;
        
    memset(dest, 0, dest_size);

    memcpy(
        dest,
        bios_data->table_data + bios_data->read_pos - SMBIOS_HEADER_SIZE,
        copy_length
    );

}

//For laziness so I don't have to always write sizeof
#define _SMBIOS_COPY_RAW(obj, data, header) \
    _SMBIOS_copy_raw_struct_from_tables(    \
        &(obj),                             \
        sizeof(obj),                        \
        (data),                              \
        (header)                            \
    )





SMBiosApiResult SMBIOS_create_json(void)
{
    // bios_data struct got malloced on heap -> don't forget to free!!
    SMBiosData *bios_data = SMBIOS_get_tables();

    SMBiosApiResult last_return_code = SMBIOS_API_SUCCESS;
    const char* last_error_message = NULL;

    if (bios_data == NULL)
        return SMBIOS_API_GET_TABLE_ERROR;

    // Make sure we start at the beginning. Also malloc doesn't initialize it
    bios_data->read_pos = 0;

    

    while (bios_data->read_pos < bios_data->length)
    {
        size_t available_data_bytes = bios_data->length - bios_data->read_pos;

        // Casting error later ig
        if (available_data_bytes < SMBIOS_HEADER_SIZE)
        {
            last_return_code = SMBIOS_API_UNEXPECTED_BUFFER_END;
            goto cleanup;
        }
          

        // Get copy of the header from get_header functions. Already updates read_pos
        SMBiosHeader header = _SMBIOS_get_header(bios_data);
        if (header.length < SMBIOS_HEADER_SIZE)
        {
            last_return_code = SMBIOS_API_INVALID_TABLE_HEADER;
            last_error_message = "Invalid header length detected";
            goto cleanup;
        }


        available_data_bytes -= SMBIOS_HEADER_SIZE;

        size_t payload_length = header.length - SMBIOS_HEADER_SIZE;

        // Casting error later ig
        if (payload_length > available_data_bytes)
        {
            last_return_code = SMBIOS_API_UNEXPECTED_BUFFER_END;
            goto cleanup;
        }

//TODO: Read extra 4 bytes and also read 2 null bytes. Does it really matter? It is the last table!
        if (header.type == SMBIOS_TYPE_END_OF_TABLE)
        {
            last_return_code = SMBIOS_API_SUCCESS;
            last_error_message = "Successfully reached end of table!";
            goto cleanup;
        }

        // MAIN Switch to map all header types
        switch (header.type)
        {

        case SMBIOS_TYPE_RAM:
        {
            SMBIOS_Struct_MemoryDeviceRaw memory_device;
            _SMBIOS_COPY_RAW(memory_device, bios_data, header);

            // Now do something else but defined in type_functions ig?
            // update read pos because after the whole length there comes strings

            break;
        }


// Every unsupported field gets skipped as default so I don't have to include everything
        default: 
            break;
        
    }
// MAIN Switch statement end


    bios_data->read_pos += payload_length;
    if (_SMBIOS_find_next_table(bios_data)!= 0)
        {
            last_return_code = SMBIOS_API_INVALID_STRING_END;
            last_error_message = "String section after raw table data didn't end with two zeros. Invalid BIOS Table";
            goto cleanup;
        }


    }
   


    // Uses the enum value of last_return_code (type of SMBIOSApiResult) to tell the user what happened
cleanup:
    free(bios_data);
    return last_return_code;



}
