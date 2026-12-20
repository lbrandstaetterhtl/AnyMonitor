#include "smbios_api.h"
#include "smbios_types.h"
#include "smbios_string.h"
#include "smbios.h"

#include "../../shared/read.h"


#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include "../../platform/windows/smbios_windows.h"
#elif defined(__linux__)
#include "../../platform/linux/smbios_linux.h"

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
    size_t bios_info_amount;
    size_t system_info_amount;
    size_t baseboard_info_amount;
    size_t chassis_info_amount;
    size_t cpu_info_amount;
    size_t cache_info_amount;
    size_t tpm_info_amount;


} SMBiosFieldAmount;



//Count supported tables and validate singleton and variable-length structures.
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

            if (field_stats->bios_info_amount != 1 || field_stats->system_info_amount != 1)
                return SMBIOS_API_INVALID_TABLE;

            return SMBIOS_API_SUCCESS;
               
        }
        

        switch (header.type)
        {
        case SMBIOS_TYPE_RAM:
            field_stats->ram_info_amount += 1;
            break;
        
        case SMBIOS_TYPE_FIRMWARE:
            if (header.length < 0x12)
                return SMBIOS_API_INVALID_TABLE;
            if (++field_stats->bios_info_amount > 1)
                return SMBIOS_API_INVALID_TABLE;
            break;

        case SMBIOS_TYPE_SYSTEM:
            if (header.length < 0x08)
                return SMBIOS_API_INVALID_TABLE;
            if (++field_stats->system_info_amount > 1)
                return SMBIOS_API_INVALID_TABLE;
            break;

        case SMBIOS_TYPE_BASEBOARD:
            if (header.length < 0x08)
                return SMBIOS_API_INVALID_TABLE;
            if (header.length >= 0x0F &&
                (size_t)bios_data->table_data[bios_data->read_pos + 0x0E] * 2 > (size_t)header.length - 0x0F)
                return SMBIOS_API_INVALID_TABLE;
            field_stats->baseboard_info_amount++;
            break;

        case SMBIOS_TYPE_CHASSIS:
            if (header.length < 0x09)
                return SMBIOS_API_INVALID_TABLE;
            if (header.length == 0x14 && bios_data->table_data[bios_data->read_pos + 0x13] != 0)
                return SMBIOS_API_INVALID_TABLE;
            if (header.length >= 0x15)
            {
                size_t count = bios_data->table_data[bios_data->read_pos + 0x13];
                size_t record_length = bios_data->table_data[bios_data->read_pos + 0x14];
                if ((count > 0 && record_length == 0) || count * record_length > (size_t)header.length - 0x15)
                    return SMBIOS_API_INVALID_TABLE;
                if (count > 0 && record_length < 3 &&
                    (bios_data->major_version > 2 || (bios_data->major_version == 2 && bios_data->minor_version >= 4)))
                    return SMBIOS_API_INVALID_TABLE;
            }
            field_stats->chassis_info_amount++;
            break;

        case SMBIOS_TYPE_CPU:
            if (header.length < 0x1A)
                return SMBIOS_API_INVALID_TABLE;
            field_stats->cpu_info_amount++;
            break;

        case SMBIOS_TYPE_CACHE:
            if (header.length < 0x0F)
                return SMBIOS_API_INVALID_TABLE;
            field_stats->cache_info_amount++;
            break;

        case SMBIOS_TYPE_TPM_DEVICE:
            if (header.length < 0x1F)
                return SMBIOS_API_INVALID_TABLE;
            field_stats->tpm_info_amount++;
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

    parsed_data->bios_info = calloc(1, sizeof(BIOSInfo));
    if (parsed_data->bios_info == NULL)
        goto cleanup;

    parsed_data->system_info = calloc(1, sizeof(SystemInfo));
    if (parsed_data->system_info == NULL)
        goto cleanup;

    if (field_stats.baseboard_info_amount > 0)
    {
        parsed_data->baseboard_infos = calloc(field_stats.baseboard_info_amount, sizeof(BaseboardInfo));
        if (parsed_data->baseboard_infos == NULL)
            goto cleanup;
    }

    if (field_stats.chassis_info_amount > 0)
    {
        parsed_data->chassis_infos = calloc(field_stats.chassis_info_amount, sizeof(ChassisInfo));
        if (parsed_data->chassis_infos == NULL)
            goto cleanup;
    }

    if (field_stats.cpu_info_amount > 0)
    {
        parsed_data->cpu_infos = calloc(field_stats.cpu_info_amount, sizeof(CPUInfo));
        if (parsed_data->cpu_infos == NULL)
            goto cleanup;
    }

    if (field_stats.cache_info_amount > 0)
    {
        parsed_data->cache_infos = calloc(field_stats.cache_info_amount, sizeof(CacheInfo));
        if (parsed_data->cache_infos == NULL)
            goto cleanup;
    }

    if (field_stats.tpm_info_amount > 0)
    {
        parsed_data->tpm_infos = calloc(field_stats.tpm_info_amount, sizeof(TPMInfo));
        if (parsed_data->tpm_infos == NULL)
            goto cleanup;
    }

    

    
    return parsed_data;

    cleanup:
        SMBIOS_destroy_parsed_data(parsed_data);
        return NULL;
}







void SMBIOS_destroy_parsed_data(SMBiosParsedData* parsed_data)
{
    if (parsed_data == NULL)
        return;
    free(parsed_data->ram_infos);
    free(parsed_data->bios_info);
    free(parsed_data->system_info);
    free(parsed_data->baseboard_infos);
    free(parsed_data->chassis_infos);
    free(parsed_data->cpu_infos);
    free(parsed_data->cache_infos);
    free(parsed_data->tpm_infos);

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
//Type 0 and Type 1 were already verified by _SMBIOS_get_field_stats.

    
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
          

        // Get a copy of the header; read_pos remains at the start of the table.
        SMBiosHeader header = _SMBIOS_get_header(bios_data);
        if (header.length < SMBIOS_HEADER_SIZE)
        {
            last_return_code = SMBIOS_API_INVALID_TABLE_HEADER;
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
            goto cleanup;
        }

        // MAIN Switch to map all header types
        switch (header.type)
        {

        case SMBIOS_TYPE_FIRMWARE:
        {
            SMBIOS_Struct_BIOSRaw bios_info_raw;
            _SMBIOS_COPY_RAW(bios_info_raw, bios_data, header);

            *parsed_data->bios_info =
                SMBIOS_get_bios_info(bios_data, &bios_info_raw, &string_area, detail_level);
            break;
        }

        case SMBIOS_TYPE_SYSTEM:
        {
            SMBIOS_Struct_SystemRaw system_info_raw;
            _SMBIOS_COPY_RAW(system_info_raw, bios_data, header);

            *parsed_data->system_info =
                SMBIOS_get_system_info(bios_data, &system_info_raw, &string_area, detail_level);
            break;
        }

        case SMBIOS_TYPE_BASEBOARD:
        {
            if (parsed_data->baseboard_count >= field_stats.baseboard_info_amount)
            {
                last_return_code = SMBIOS_API_INVALID_TABLE;
                goto cleanup;
            }

            SMBIOS_Struct_BaseboardRaw baseboard_info_raw;
            _SMBIOS_COPY_RAW(baseboard_info_raw, bios_data, header);

            parsed_data->baseboard_infos[parsed_data->baseboard_count] =
                SMBIOS_get_baseboard_info(bios_data, &baseboard_info_raw, &string_area, detail_level);
            parsed_data->baseboard_count++;
            break;
        }

        case SMBIOS_TYPE_CHASSIS:
        {
            if (parsed_data->chassis_count >= field_stats.chassis_info_amount)
            {
                last_return_code = SMBIOS_API_INVALID_TABLE;
                goto cleanup;
            }

            SMBIOS_Struct_ChassisRaw chassis_info_raw;
            _SMBIOS_COPY_RAW(chassis_info_raw, bios_data, header);

            parsed_data->chassis_infos[parsed_data->chassis_count] =
                SMBIOS_get_chassis_info(bios_data, &chassis_info_raw, &string_area, detail_level);
            parsed_data->chassis_count++;
            break;
        }

        case SMBIOS_TYPE_CPU:
        {
            if (parsed_data->cpu_count >= field_stats.cpu_info_amount)
            {
                last_return_code = SMBIOS_API_INVALID_TABLE;
                goto cleanup;
            }

            SMBIOS_Struct_ProcessorRaw cpu_info_raw;
            _SMBIOS_COPY_RAW(cpu_info_raw, bios_data, header);

            parsed_data->cpu_infos[parsed_data->cpu_count] =
                SMBIOS_get_cpu_info(bios_data, &cpu_info_raw, &string_area, detail_level);
            parsed_data->cpu_count++;
            break;
        }

        case SMBIOS_TYPE_CACHE:
        {
            if (parsed_data->cache_count >= field_stats.cache_info_amount)
            {
                last_return_code = SMBIOS_API_INVALID_TABLE;
                goto cleanup;
            }

            SMBIOS_Struct_CacheRaw cache_info_raw;
            _SMBIOS_COPY_RAW(cache_info_raw, bios_data, header);

            parsed_data->cache_infos[parsed_data->cache_count] =
                SMBIOS_get_cache_info(bios_data, &cache_info_raw, &string_area, detail_level);
            parsed_data->cache_count++;
            break;
        }

        case SMBIOS_TYPE_TPM_DEVICE:
        {
            if (parsed_data->tpm_count >= field_stats.tpm_info_amount)
            {
                last_return_code = SMBIOS_API_INVALID_TABLE;
                goto cleanup;
            }

            SMBIOS_Struct_TPMRaw tpm_info_raw;
            _SMBIOS_COPY_RAW(tpm_info_raw, bios_data, header);

            parsed_data->tpm_infos[parsed_data->tpm_count] =
                SMBIOS_get_tpm_info(bios_data, &tpm_info_raw, &string_area, detail_level);
            parsed_data->tpm_count++;
            break;
        }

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
        parsed_data->detail_level = detail_level >= SMBIOS_DATA_DETAIL_FULL ? SMBIOS_DATA_DETAIL_FULL :
            detail_level >= SMBIOS_DATA_DETAIL_DETAILED ? SMBIOS_DATA_DETAIL_DETAILED : SMBIOS_DATA_DETAIL_DEFAULT;


        *dest_data = parsed_data;
    }
    else
    {
        SMBIOS_destroy_parsed_data(parsed_data);
        free(bios_data);
    }

    return last_return_code;

}
