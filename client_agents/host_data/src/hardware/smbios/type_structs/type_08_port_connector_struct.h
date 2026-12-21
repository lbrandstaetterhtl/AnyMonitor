#ifndef TYPE_08_PORT_CONNECTOR_STRUCT_H
#define TYPE_08_PORT_CONNECTOR_STRUCT_H

#include "../smbios.h"
#include <stdint.h>
#include <stddef.h>

#define SMBIOS_3_10_PORT_CONNECTOR_RAW_SIZE 9

#pragma pack(push, 1)

typedef struct
{
    SMBiosHeader header; // 0x00
    uint8_t internal_reference_designator; // 0x04
    uint8_t internal_connector_type; // 0x05
    uint8_t external_reference_designator; // 0x06
    uint8_t external_connector_type; // 0x07
    uint8_t port_type; // 0x08
} SMBIOS_Struct_PortConnectorRaw;

#pragma pack(pop)

_Static_assert(sizeof(SMBIOS_Struct_PortConnectorRaw) == SMBIOS_3_10_PORT_CONNECTOR_RAW_SIZE, "Invalid SMBIOS Type 8 size");


typedef struct
{
    const char* internal_reference_designator;
    const char* external_reference_designator;
    int32_t port_type;
} PortConnectorInfoDefault;


typedef struct
{
    int32_t internal_connector_type;
    int32_t external_connector_type;
} PortConnectorInfoDetailed;


typedef struct
{
    int32_t handle;
} PortConnectorInfoFull;


typedef struct
{
    PortConnectorInfoDefault basic;

    int has_detailed_info;
    PortConnectorInfoDetailed detailed;

    int has_full_info;
    PortConnectorInfoFull full;

} PortConnectorInfo;

#endif
