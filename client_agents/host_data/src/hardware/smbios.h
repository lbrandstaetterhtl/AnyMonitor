#ifndef SMBIOS_H
#define SMBIOS_H

#include <stdint.h>

struct _SMBIOSData{
    uint8_t major_version;
    uint8_t minor_version;

    size_t read_pos;
    size_t length;
    uint8_t table_data[];

};

typedef struct _SMBIOSData SMBBiosData;

#endif