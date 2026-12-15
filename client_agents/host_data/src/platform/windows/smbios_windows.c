
#include "smbios_windows.h"
#include "../../hardware/smbios.h"

#include <malloc.h>
#include <string.h>


static DWORD SMBIOS_get_buffer_size(void)
{
    DWORD bios_data_size = 0;

    //Get size of bios buffer
    bios_data_size = GetSystemFirmwareTable('RSMB', 0, NULL, bios_data_size);

    return bios_data_size;

}


SMBBiosData* SMBIOS_get_tables(void)
{
    
    DWORD buffer_size = SMBIOS_get_buffer_size();

    SMBBiosData* bios_data = NULL;
    RawSMBIOSDataWindows* windows_tables = malloc((size_t)buffer_size);

    if (windows_tables == NULL)
        return NULL;

    DWORD bytes_written = GetSystemFirmwareTable('RSMB', 0, windows_tables, buffer_size);

    if (bytes_written != buffer_size)
        goto error;


    size_t table_length = (size_t)windows_tables->Length;

    bios_data = malloc(sizeof(SMBBiosData) + table_length);

    if (bios_data == NULL)
        goto error;

    
    bios_data->major_version = (uint8_t)windows_tables->SMBIOSMajorVersion;
    bios_data->minor_version = (uint8_t)windows_tables->SMBIOSMinorVersion;
    bios_data->length = table_length;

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