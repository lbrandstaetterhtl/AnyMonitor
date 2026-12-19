#include "smbios_linux.h"

#include <string.h>
#include <sys/stat.h>

#include <stdint.h>
#include <stdio.h>
#include <malloc.h>

static size_t _SMBIOS_get_buffer_size(void)
{
    struct stat info;
    if (stat(SMBIOS_TABLE_PATH, &info) != 0)
        return 0;

    if (
        info.st_size <= 0 || 
        (uintmax_t)info.st_size > SIZE_MAX
    )
        return 0;
    
    return (size_t)info.st_size;
}


static int _SMBIOS_get_version(
    uint8_t* major_version,
    uint8_t* minor_version
)
{
    FILE* entry_pointfile = fopen(SMBIOS_ENTRY_POINT_PATH, "rb");
    if (entry_pointfile == NULL)
        return -1;

    uint8_t buffer[32];

    size_t bytes_read = fread(buffer, 1, sizeof(buffer), entry_pointfile);

    int error = ferror(entry_pointfile);
    fclose(entry_pointfile);

    if (error)
        return -1;

//64 bit entry
    if (bytes_read >= 24 && memcmp(buffer, "_SM3_", 5) == 0)
    {
        *major_version = buffer[0x07];
        *minor_version = buffer[0x08];
        return 0;
    }

//32 bit entry
    if (bytes_read >= 31 && memcmp(buffer, "_SM_", 4) == 0)
    {
        *major_version = buffer[0x06];
        *minor_version = buffer[0x07];
        return 0;
    }
    return -1;

}

SMBiosData* SMBIOS_get_tables(void)
{
    uint8_t major_version;
    uint8_t minor_version;
    SMBiosData* bios_data = NULL;

    size_t table_size = _SMBIOS_get_buffer_size();
    if (table_size == 0 || table_size > SIZE_MAX - sizeof(SMBiosData))
        return NULL;

    if (_SMBIOS_get_version(
        &major_version,
        &minor_version) != 0)
        return NULL;

    bios_data = malloc(sizeof(SMBiosData) + table_size);
    if (bios_data == NULL)
        return NULL;

    FILE* table_file = fopen(SMBIOS_TABLE_PATH, "rb");
    if (table_file == NULL)
        goto error;

    size_t bytes_read = fread(
        bios_data->table_data,
        1,
        table_size,
        table_file
    );

    int error = ferror(table_file);
    fclose(table_file);

    if (error || bytes_read != table_size)
        goto error;
    
    bios_data->major_version = major_version;
    bios_data->minor_version = minor_version;
    bios_data->length = table_size;
    bios_data->read_pos = 0;

    return bios_data;


    error:
        free(bios_data);
        return NULL;
    
}