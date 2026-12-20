/* Test backend only. Replaces the platform backend when building fixture tests. */
#include "../src/hardware/smbios/smbios.h"
#include <stdio.h>
#include <stdlib.h>

SMBiosData* SMBIOS_get_tables(void)
{
    const char* path = getenv("HOST_DATA_FIXTURE");
    if (!path)
        return NULL;
    FILE* f = fopen(path, "rb");
    if (!f)
        return NULL;
    if (fseek(f, 0, SEEK_END) != 0)
    {
        fclose(f);
        return NULL;
    }
    long size = ftell(f);
    if (size < 2 || fseek(f, 0, SEEK_SET) != 0)
    {
        fclose(f);
        return NULL;
    }
    SMBiosData* data = calloc(1, sizeof(*data) + (size_t)size - 2);
    if (!data)
    {
        fclose(f);
        return NULL;
    }
    data->major_version = (uint8_t)fgetc(f);
    data->minor_version = (uint8_t)fgetc(f);
    data->length = (size_t)size - 2;
    if (fread(data->table_data, 1, data->length, f) != data->length)
    {
        free(data);
        data = NULL;
    }
    fclose(f);
    return data;
}
