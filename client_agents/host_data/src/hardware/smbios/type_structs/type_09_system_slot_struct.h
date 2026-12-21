#ifndef TYPE_09_SYSTEM_SLOT_STRUCT_H
#define TYPE_09_SYSTEM_SLOT_STRUCT_H

#include "../smbios.h"
#include <stdint.h>
#include <stddef.h>

#define SMBIOS_3_10_SYSTEM_SLOT_RAW_SIZE 19

#pragma pack(push, 1)

typedef struct
{
    SMBiosHeader header; // 0x00
    uint8_t slot_designation; // 0x04
    uint8_t slot_type; // 0x05
    uint8_t slot_data_bus_width; // 0x06
    uint8_t current_usage; // 0x07
    uint8_t slot_length; // 0x08
    uint16_t slot_id; // 0x09
    uint8_t slot_characteristics_1; // 0x0B
    uint8_t slot_characteristics_2; // 0x0C
    uint16_t segment_group; // 0x0D
    uint8_t bus_number; // 0x0F
    uint8_t device_function_raw; // 0x10
    uint8_t data_bus_width; // 0x11
    uint8_t peer_group_count; // 0x12
} SMBIOS_Struct_SystemSlotRaw;

#pragma pack(pop)

_Static_assert(sizeof(SMBIOS_Struct_SystemSlotRaw) == SMBIOS_3_10_SYSTEM_SLOT_RAW_SIZE, "Invalid SMBIOS Type 9 size");


typedef struct
{
    const char* slot_designation;
    int32_t slot_type;
    int32_t slot_data_bus_width;
    int32_t current_usage;
} SystemSlotInfoDefault;


typedef struct
{
    int32_t slot_length;
    int32_t slot_id;
    int32_t segment_group;
    int32_t bus_number;
    int32_t data_bus_width;
} SystemSlotInfoDetailed;


typedef struct
{
    int32_t handle;
    int32_t slot_characteristics_1;
    int32_t slot_characteristics_2;
    int32_t device_function_raw;
    int32_t peer_group_count;
    const uint8_t* peer_groups;
    int32_t slot_information;
    int32_t slot_physical_width;
    int32_t slot_pitch_hundredth_mm;
    int32_t slot_height;
} SystemSlotInfoFull;


typedef struct
{
    SystemSlotInfoDefault basic;

    int has_detailed_info;
    SystemSlotInfoDetailed detailed;

    int has_full_info;
    SystemSlotInfoFull full;

} SystemSlotInfo;

#endif
