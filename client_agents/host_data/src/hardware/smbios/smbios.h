#ifndef SMBIOS_H
#define SMBIOS_H

#include <stdint.h>
#include <stddef.h>

#define SMBIOS_SUPPORTED_MAJOR_VERSION 3
#define SMBIOS_SUPPORTED_MINOR_VERSION 10
#define SMBIOS_SUPPORTED_VERSION_STRING "3.10"

struct _SMBiosData{
    uint8_t major_version;
    uint8_t minor_version;

    size_t read_pos; //Used to know the position byte where we are at in table_data
    size_t length; //How many valid bytes table_data has - Dynamic size
    uint8_t table_data[];

};



#define SMBIOS_HEADER_SIZE 4

//Remove padding of struct
#pragma pack(push, 1)

struct _SMBiosHeader
{
    uint8_t type;
    uint8_t length;

    uint16_t handle;

};

#pragma pack(pop)



typedef struct _SMBiosHeader SMBiosHeader;

typedef struct _SMBiosData SMBiosData;





_Static_assert(
    sizeof(SMBiosHeader) == SMBIOS_HEADER_SIZE,
    "Invalid SMBIOS header size"
);




#endif