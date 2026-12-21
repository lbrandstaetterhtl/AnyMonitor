#ifndef TYPE_28_TEMPERATURE_PROBE_STRUCT_H
#define TYPE_28_TEMPERATURE_PROBE_STRUCT_H

#include "../smbios.h"
#include <stdint.h>
#include <stddef.h>

#define SMBIOS_3_10_TEMPERATURE_PROBE_RAW_SIZE 22

#pragma pack(push, 1)

typedef struct
{
    SMBiosHeader header; // 0x00
    uint8_t description; // 0x04
    uint8_t location_and_status; // 0x05
    uint16_t maximum_value_tenth_c_raw; // 0x06
    uint16_t minimum_value_tenth_c_raw; // 0x08
    uint16_t resolution_millidegree_c; // 0x0A
    uint16_t tolerance_tenth_c_raw; // 0x0C
    uint16_t accuracy_hundredth_percent; // 0x0E
    uint32_t oem_defined; // 0x10
    uint16_t nominal_value_tenth_c_raw; // 0x14
} SMBIOS_Struct_TemperatureProbeRaw;

#pragma pack(pop)

_Static_assert(sizeof(SMBIOS_Struct_TemperatureProbeRaw) == SMBIOS_3_10_TEMPERATURE_PROBE_RAW_SIZE, "Invalid SMBIOS Type 28 size");


typedef struct
{
    const char* description;
    int32_t nominal_value_tenth_c_raw;
    int32_t location;
    int32_t status;
} TemperatureProbeInfoDefault;


typedef struct
{
    int32_t maximum_value_tenth_c_raw;
    int32_t minimum_value_tenth_c_raw;
    int32_t resolution_millidegree_c;
    int32_t tolerance_tenth_c_raw;
} TemperatureProbeInfoDetailed;


typedef struct
{
    int32_t handle;
    int32_t location_and_status;
    int32_t accuracy_hundredth_percent;
    int64_t oem_defined;
} TemperatureProbeInfoFull;


typedef struct
{
    TemperatureProbeInfoDefault basic;

    int has_detailed_info;
    TemperatureProbeInfoDetailed detailed;

    int has_full_info;
    TemperatureProbeInfoFull full;

} TemperatureProbeInfo;

#endif
