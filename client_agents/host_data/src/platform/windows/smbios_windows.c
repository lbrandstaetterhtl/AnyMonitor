
#include "smbios_windows.h"


#include <malloc.h>
#include <string.h>


static DWORD _SMBIOS_get_buffer_size(void)
{
    DWORD bios_data_size = 0;

    //Get size of bios buffer
    bios_data_size = GetSystemFirmwareTable('RSMB', 0, NULL, bios_data_size);

    return bios_data_size;

}


SMBiosData* SMBIOS_get_tables(void)
{
    
    DWORD buffer_size = _SMBIOS_get_buffer_size();

    const size_t header_size =
        offsetof(RawSMBIOSDataWindows, SMBIOSTableData);

    if (buffer_size < header_size)
        return NULL;

    SMBiosData* bios_data = NULL;

    RawSMBIOSDataWindows* windows_tables = malloc((size_t)buffer_size);

    if (windows_tables == NULL)
        return NULL;

    DWORD bytes_written = GetSystemFirmwareTable('RSMB', 0, windows_tables, buffer_size);

    if (bytes_written != buffer_size)
        goto error;

    if (windows_tables->Length > buffer_size - header_size)
        goto error;

    size_t table_length = (size_t)windows_tables->Length;
    if (table_length > SIZE_MAX - sizeof(SMBiosData))
        goto error;

    bios_data = malloc(sizeof(SMBiosData) + table_length);

    if (bios_data == NULL)
        goto error;

    
    bios_data->major_version = (uint8_t)windows_tables->SMBIOSMajorVersion;
    bios_data->minor_version = (uint8_t)windows_tables->SMBIOSMinorVersion;
    bios_data->length = table_length;
    bios_data->read_pos = 0;

    memcpy(
        bios_data->table_data,
        windows_tables->SMBIOSTableData,
        table_length
    );

    free(windows_tables);
    return bios_data;

    error:
        free(windows_tables);
        free(bios_data);
        return NULL;

}