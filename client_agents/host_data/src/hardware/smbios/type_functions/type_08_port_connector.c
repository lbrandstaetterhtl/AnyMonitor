#include "../type_structs/type_08_port_connector_struct.h"

#include "../smbios_string.h"
#include "../smbios_types.h"

#include "../../../shared/makros.h"



PortConnectorInfoDefault SMBIOS_PARSE_TYPE_08_DEFAULT(
    SMBiosData* bios_data,
    SMBIOS_Struct_PortConnectorRaw* port_connector_info_raw,
    SMBiosStringArea* string_area
)
{
    PortConnectorInfoDefault port_connector_info_default = {0};

    (void)bios_data;

    port_connector_info_default.internal_reference_designator = SMBIOS_GET_STRING(string_area, port_connector_info_raw, SMBIOS_Struct_PortConnectorRaw, internal_reference_designator);
    port_connector_info_default.external_reference_designator = SMBIOS_GET_STRING(string_area, port_connector_info_raw, SMBIOS_Struct_PortConnectorRaw, external_reference_designator);
    port_connector_info_default.port_type = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(port_connector_info_raw, SMBIOS_Struct_PortConnectorRaw, port_type, int32_t, -2);

    return port_connector_info_default;
}


PortConnectorInfoDetailed SMBIOS_PARSE_TYPE_08_DETAILED(
    SMBiosData* bios_data,
    SMBIOS_Struct_PortConnectorRaw* port_connector_info_raw,
    SMBiosStringArea* string_area
)
{
    PortConnectorInfoDetailed port_connector_info_detailed = {0};

    (void)bios_data;
    (void)string_area;

    port_connector_info_detailed.internal_connector_type = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(port_connector_info_raw, SMBIOS_Struct_PortConnectorRaw, internal_connector_type, int32_t, -2);
    port_connector_info_detailed.external_connector_type = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(port_connector_info_raw, SMBIOS_Struct_PortConnectorRaw, external_connector_type, int32_t, -2);

    return port_connector_info_detailed;
}


PortConnectorInfoFull SMBIOS_PARSE_TYPE_08_FULL(
    SMBiosData* bios_data,
    SMBIOS_Struct_PortConnectorRaw* port_connector_info_raw,
    SMBiosStringArea* string_area
)
{
    PortConnectorInfoFull port_connector_info_full = {0};

    (void)bios_data;
    (void)string_area;

    port_connector_info_full.handle = port_connector_info_raw->header.handle;

    return port_connector_info_full;
}

SMBIOS_DEFINE_GET_INFO(SMBIOS_get_port_connector_info, PortConnectorInfo, SMBIOS_Struct_PortConnectorRaw, 08)
