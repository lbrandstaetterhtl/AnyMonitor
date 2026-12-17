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







typedef struct 
{
    size_t ram_info_amount;

} SMBiosFieldAmount;



//On error returns 0 since this is completly invalid
static SMBiosApiResult _SMBIOS_get_field_stats(
    SMBiosData* bios_data,
    SMBiosFieldAmount* field_stats
)
{

    bios_data->read_pos = 0;

    while (bios_data->read_pos < bios_data->length)
    {
        size_t available_data_bytes =
        bios_data->length - bios_data->read_pos;

        if (available_data_bytes < SMBIOS_HEADER_SIZE)
            return SMBIOS_API_UNEXPECTED_BUFFER_END;

            

        SMBiosHeader header = _SMBIOS_get_header(bios_data);


        if (header.length < SMBIOS_HEADER_SIZE ||
            header.length > available_data_bytes)
                return SMBIOS_API_INVALID_TABLE_HEADER;
         
        

        SMBiosStringArea string_area;
        if (SMBIOS_get_string_area(bios_data, (bios_data->read_pos + header.length), &string_area) != 0)
            return SMBIOS_API_STRING_AREA_ERROR;
    
        
        if (header.type == SMBIOS_TYPE_END_OF_TABLE)
        {
            if (header.length != SMBIOS_HEADER_SIZE)
                return SMBIOS_API_INVALID_TABLE_HEADER;

            return SMBIOS_API_SUCCESS;
               
        }
        

        switch (header.type)
        {
        case SMBIOS_TYPE_RAM:
            field_stats->ram_info_amount += 1;
            break;
        
        default:
            break;
        }
        bios_data->read_pos += header.length;
        SMBIOS_skip_strings(bios_data, &string_area);


    }
    return SMBIOS_API_DID_NOT_FIND_END_TABLE;


    
}






static SMBiosParsedData* _SMBIOS_create_parsed_data(SMBiosFieldAmount field_stats)
{
    SMBiosParsedData* parsed_data = NULL;
    parsed_data = calloc(1, sizeof(SMBiosParsedData));
    if (parsed_data == NULL)
        return NULL;
    

    if (field_stats.ram_info_amount > 0)
    {
       parsed_data->ram_infos = calloc(
            field_stats.ram_info_amount,
            sizeof(RAMInfo)
       );
        if (parsed_data->ram_infos == NULL)
            goto cleanup;
    }

    

    
    return parsed_data;

    cleanup:
        free(parsed_data->ram_infos);
        free(parsed_data);
        return NULL;
}







void SMBIOS_destroy_parsed_data(SMBiosParsedData* parsed_data)
{
    if (parsed_data == NULL)
        return;
    free(parsed_data->ram_infos);

    free(parsed_data->raw_data);
    free(parsed_data);
}







SMBiosApiResult SMBIOS_get_parsed_data(SMBiosParsedData** dest_data, SMBiosDataDetailLevel detail_level)
{
//Don't care about detail level check since above the current max level of 2 (full) it is okay if full is read
    if (dest_data == NULL)
        return SMBIOS_API_INVALID_ARGUMENT;
    
    *dest_data = NULL;
        
    SMBiosParsedData* parsed_data = NULL;
    SMBiosApiResult last_return_code = SMBIOS_API_SUCCESS;
    const char* last_error_message = NULL;

    // bios_data struct got malloced on heap -> don't forget to free!!
    SMBiosData *bios_data = SMBIOS_get_tables();
    if (bios_data == NULL)
        return SMBIOS_API_GET_TABLE_ERROR;

    SMBiosFieldAmount field_stats = {0};
    last_return_code = _SMBIOS_get_field_stats(bios_data, &field_stats);
    if (last_return_code != SMBIOS_API_SUCCESS)
    {
        goto cleanup;
    }
//TODO: Check if at least one field isn't zero

    
    parsed_data = _SMBIOS_create_parsed_data(field_stats);
    if (parsed_data == NULL)
    {
        last_return_code = SMBIOS_API_PARSED_DATA_CREATION_ERROR;
        goto cleanup;
    }




// Make sure we start at the beginning. Also malloc doesn't initialize it
    bios_data->read_pos = 0;
    last_return_code = SMBIOS_API_DID_NOT_FIND_END_TABLE;
    
//LOOP
    while (bios_data->read_pos < bios_data->length)
    {
        size_t available_data_bytes = bios_data->length - bios_data->read_pos;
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

            if (parsed_data->ram_count >= field_stats.ram_info_amount)
            {
                last_return_code = SMBIOS_API_UNKNOWN_ERROR;
                goto cleanup;
            }
            
            SMBIOS_Struct_MemoryDeviceRaw ram_info_raw;
            _SMBIOS_COPY_RAW(ram_info_raw, bios_data, header);

            parsed_data->ram_infos[parsed_data->ram_count] = 
                SMBIOS_get_ram_info(bios_data, &ram_info_raw, &string_area, detail_level);

            parsed_data->ram_count++;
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

    if (last_return_code == SMBIOS_API_SUCCESS)
    {
        parsed_data->raw_data = bios_data;
        *dest_data = parsed_data;
    }
    else
    {
        SMBIOS_destroy_parsed_data(parsed_data);
        free(bios_data);
    }

    return last_return_code;

}
