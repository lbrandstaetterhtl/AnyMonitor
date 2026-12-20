#ifndef SMBIOS_API_H
#define SMBIOS_API_H

#include <stddef.h>
#include "type_structs/type_all_structs.h"

typedef enum 
{
    SMBIOS_DATA_DETAIL_DEFAULT = 0,
    SMBIOS_DATA_DETAIL_DETAILED = 1,
    SMBIOS_DATA_DETAIL_FULL = 2

} SMBiosDataDetailLevel;

typedef enum 
{
    SMBIOS_API_SUCCESS = 0,
    SMBIOS_API_INVALID_ARGUMENT,
    SMBIOS_API_PARSED_DATA_CREATION_ERROR,
    SMBIOS_API_GET_TABLE_ERROR,
    SMBIOS_API_INVALID_TABLE_HEADER,
    SMBIOS_API_INVALID_TABLE,
    SMBIOS_API_INVALID_STRING_END,
    SMBIOS_API_STRING_AREA_ERROR,
    SMBIOS_API_UNEXPECTED_BUFFER_END,
    SMBIOS_API_DID_NOT_FIND_END_TABLE,
    SMBIOS_API_JSON_WRITER_CREATION_ERROR,
    SMBIOS_API_UNKNOWN_ERROR
} SMBiosApiResult;


struct _SMBiosParsedData 
{
    size_t ram_count;
    RAMInfo* ram_infos;

//Only 1 must exist
    BIOSInfo* bios_info;

//Used to keep alive all strings, gets destroyed with this struct
    SMBiosData* raw_data;

    SMBiosDataDetailLevel detail_level;

    // Only 1 must exist, allocated and freed like bios_info.
    SystemInfo* system_info;

    size_t baseboard_count;
    BaseboardInfo* baseboard_infos;

    size_t chassis_count;
    ChassisInfo* chassis_infos;

    size_t cpu_count;
    CPUInfo* cpu_infos;

    size_t cache_count;
    CacheInfo* cache_infos;

    size_t tpm_count;
    TPMInfo* tpm_infos;

};

typedef struct _SMBiosParsedData SMBiosParsedData;




void SMBIOS_destroy_parsed_data(SMBiosParsedData* parsed_data);

SMBiosApiResult SMBIOS_get_parsed_data(SMBiosParsedData** dest_data, SMBiosDataDetailLevel detail_level);

#endif
