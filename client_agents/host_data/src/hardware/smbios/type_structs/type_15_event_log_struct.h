#ifndef TYPE_15_EVENT_LOG_STRUCT_H
#define TYPE_15_EVENT_LOG_STRUCT_H

#include "../smbios.h"
#include <stdint.h>
#include <stddef.h>

#define SMBIOS_3_10_EVENT_LOG_RAW_SIZE 23

#pragma pack(push, 1)

typedef struct
{
    SMBiosHeader header; // 0x00
    uint16_t log_area_length_bytes; // 0x04
    uint16_t log_header_start_offset; // 0x06
    uint16_t log_data_start_offset; // 0x08
    uint8_t access_method; // 0x0A
    uint8_t log_status_raw; // 0x0B
    uint32_t log_change_token; // 0x0C
    uint32_t access_method_address_raw; // 0x10
    uint8_t log_header_format; // 0x14
    uint8_t descriptor_count; // 0x15
    uint8_t descriptor_length; // 0x16
} SMBIOS_Struct_EventLogRaw;

#pragma pack(pop)

_Static_assert(sizeof(SMBIOS_Struct_EventLogRaw) == SMBIOS_3_10_EVENT_LOG_RAW_SIZE, "Invalid SMBIOS Type 15 size");


typedef struct
{
    int32_t log_area_length_bytes;
    int32_t log_status_raw;
} EventLogInfoDefault;


typedef struct
{
    int32_t log_header_start_offset;
    int32_t log_data_start_offset;
    int32_t access_method;
    int32_t log_header_format;
} EventLogInfoDetailed;


typedef struct
{
    int32_t handle;
    int64_t log_change_token;
    int64_t access_method_address_raw;
    int32_t descriptor_count;
    int32_t descriptor_length;
    const uint8_t* descriptors;
} EventLogInfoFull;


typedef struct
{
    EventLogInfoDefault basic;

    int has_detailed_info;
    EventLogInfoDetailed detailed;

    int has_full_info;
    EventLogInfoFull full;

} EventLogInfo;

#endif
