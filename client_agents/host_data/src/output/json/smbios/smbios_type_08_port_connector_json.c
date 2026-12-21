#include "smbios_json_convert_functions.h"


static void JSON_add_PortConnectorInfo_default(JSONWriter* json_writer, const PortConnectorInfo* info)
{
    const PortConnectorInfoDefault* ptr = &info->basic;

    JSON_ADD_KEYWORD_STRING(json_writer, "internal_reference_designator", ptr->internal_reference_designator);
    JSON_ADD_KEYWORD_STRING(json_writer, "external_reference_designator", ptr->external_reference_designator);
    JSON_ADD_KEYWORD_INT(json_writer, "port_type", ptr->port_type);
}


static void JSON_add_PortConnectorInfo_detailed(JSONWriter* json_writer, const PortConnectorInfo* info)
{
    const PortConnectorInfoDetailed* ptr = &info->detailed;

    JSON_ADD_KEYWORD_INT(json_writer, "internal_connector_type", ptr->internal_connector_type);
    JSON_ADD_KEYWORD_INT(json_writer, "external_connector_type", ptr->external_connector_type);
}


static void JSON_add_PortConnectorInfo_full(JSONWriter* json_writer, const PortConnectorInfo* info)
{
    const PortConnectorInfoFull* ptr = &info->full;

    JSON_ADD_KEYWORD_INT(json_writer, "handle", ptr->handle);
}


static void JSON_add_PortConnectorInfo_entry(JSONWriter* json_writer, const PortConnectorInfo* info)
{
    JSON_ADD_DICTIONARY(json_writer,
        JSON_ADD_KEYWORD_DICTIONARY(json_writer, "default",
            JSON_add_PortConnectorInfo_default(json_writer, info);
        );

        if (info->has_detailed_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "detailed",
                JSON_add_PortConnectorInfo_detailed(json_writer, info);
            );
        }

        if (info->has_full_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "full",
                JSON_add_PortConnectorInfo_full(json_writer, info);
            );
        }
    );
}


void SMBIOS_JSON_add_PortConnectorInfo(JSONWriter* json_writer, const PortConnectorInfo* infos, size_t count)
{
    if (json_writer == NULL || (infos == NULL && count > 0))
        return;

    JSON_ADD_KEYWORD_LIST(json_writer, "port_connectors",
        for (size_t i = 0; i < count; i++)
        {
            JSON_add_PortConnectorInfo_entry(json_writer, &infos[i]);
        }
    );
}
