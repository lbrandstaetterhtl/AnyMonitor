#include "smbios_api.h"
#include "smbios_types.h"
#include "smbios_string.h"
#include "smbios.h"

#include "../shared/read.h"


#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include "../platform/windows/smbios_windows.h"
#elif __linux__
#include "../platform/linux/smbios_linux.h"

#endif



static SMBiosHeader _SMBIOS_get_header(SMBiosData *data)
{
    size_t read_pos = data->read_pos;

    uint8_t type = data->table_data[read_pos];
    uint8_t length = data->table_data[read_pos + 1];
    uint16_t handle = read_u16(data->table_data + (read_pos + 2));

    SMBiosHeader header = {
        .type = type,
        .length = length,
        .handle = handle};


    return header;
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
        bios_data->table_data + bios_data->read_pos,
        copy_length
    );


}


//For laziness so I don't have to always write sizeof lmao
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

//Inclusive of header
        size_t formatted_length = header.length;

        if (formatted_length > available_data_bytes)
        {
            last_return_code = SMBIOS_API_UNEXPECTED_BUFFER_END;
            goto cleanup;
        }

        SMBiosStringArea string_area;
        if (SMBIOS_get_string_area(bios_data, (bios_data->read_pos + formatted_length), &string_area) != 0)
        {
            last_return_code = SMBIOS_API_STRING_AREA_ERROR;
            goto cleanup;
        }

//TODO: Read extra 4 bytes and also read 2 null bytes. Does it really matter? It is the last table!
        if (header.type == SMBIOS_TYPE_END_OF_TABLE)
        {
            if (header.length != SMBIOS_HEADER_SIZE || string_area.length != 2)
            {
                last_return_code = SMBIOS_API_INVALID_TABLE_HEADER;
                goto cleanup;
            }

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
 
    bios_data->read_pos += formatted_length;
    SMBIOS_skip_strings(bios_data, &string_area);
    }

// MAIN Switch statement end

    // Uses the enum value of last_return_code (type of SMBIOSApiResult) to tell the user what happened
cleanup:
    free(bios_data);
    return last_return_code;



}
