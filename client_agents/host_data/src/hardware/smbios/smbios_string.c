#include "smbios_string.h"


const char* SMBIOS_read_next_string(
    const SMBiosStringArea* string_area,
    const size_t skip_bytes
)
{
    if (string_area == NULL || string_area->data == NULL)
        return NULL;
        
    const size_t max_read_pos = string_area->length;
    
//Just checking if the string is really 0 terminated
    for (size_t pos = skip_bytes; pos < max_read_pos; pos++)
    {
        if (string_area->data[pos] == 0)
            return (const char*)(string_area->data + skip_bytes); 
    }
    
    return NULL;
    
}



int64_t SMBIOS_bytes_till_target_string(const SMBiosStringArea* string_area, size_t target_index)
{
    

    if (!string_area || !string_area->data ||
        target_index == 0)
        return -1;
    
    const size_t max_read_pos = string_area->length;

    size_t pos = 0;
    size_t cur_index = 1;

    while (pos < max_read_pos)
    {
        if (cur_index == target_index)
        {
            if (string_area->data[pos] == 0)
                return -1;
            return pos <= INT64_MAX ? (int64_t)pos : -1;
        }
            
        
        if (pos < string_area->length && string_area->data[pos] == 0)
            cur_index++;
          
        pos++;
    }

    return -1;
}


const char* SMBIOS_get_string_by_index(
    const SMBiosStringArea* string_area,
    int64_t index
)
{
    if (index <= 0 || string_area == NULL || string_area->data == NULL)
        return NULL;

    int64_t skip_bytes = SMBIOS_bytes_till_target_string(
        string_area, (size_t)index
    );

    if (skip_bytes < 0)
        return NULL;

    return SMBIOS_read_next_string(
        string_area, (size_t)skip_bytes
    );
}



/*
This function
Every string end with a 0 (Like in C :O). Strings end is marked with a second 0 after a string
*/
int SMBIOS_get_string_area(
    const SMBiosData* bios_data,
    size_t string_start,
    SMBiosStringArea* string_area
)
{
    *string_area = (SMBiosStringArea){0};

    if (string_start > bios_data->length)
        return 1;

    const size_t remaining = bios_data->length - string_start;

    const uint8_t* data = bios_data->table_data + string_start;

    for (size_t pos = 0; remaining - pos >= 2; pos++)
    {
        if (data[pos] == 0 && data[pos + 1] == 0)
        {
            string_area->data = data;
            string_area->length = pos + 2;

            return 0;
        }
    }

    return 1;
    
}

/*
This function is used to skip strings which are saved after bios data raw table
Mainly used to skip strings when table type is unsupported
*/



void SMBIOS_skip_strings(
    SMBiosData *bios_data,
    const SMBiosStringArea* string_area
)
{
    bios_data->read_pos += string_area->length;

}