#include "smbios_json_convert_functions.h"


static void JSON_add_VoltageProbeInfo_default(JSONWriter* json_writer, const VoltageProbeInfo* info)
{
    const VoltageProbeInfoDefault* ptr = &info->basic;

    JSON_ADD_KEYWORD_STRING(json_writer, "description", ptr->description);
    JSON_ADD_KEYWORD_INT(json_writer, "nominal_value_mv", ptr->nominal_value_mv);
    JSON_ADD_KEYWORD_INT(json_writer, "location", ptr->location);
    JSON_ADD_KEYWORD_INT(json_writer, "status", ptr->status);
}


static void JSON_add_VoltageProbeInfo_detailed(JSONWriter* json_writer, const VoltageProbeInfo* info)
{
    const VoltageProbeInfoDetailed* ptr = &info->detailed;

    JSON_ADD_KEYWORD_INT(json_writer, "maximum_value_mv", ptr->maximum_value_mv);
    JSON_ADD_KEYWORD_INT(json_writer, "minimum_value_mv", ptr->minimum_value_mv);
    JSON_ADD_KEYWORD_INT(json_writer, "resolution_tenth_mv", ptr->resolution_tenth_mv);
    JSON_ADD_KEYWORD_INT(json_writer, "tolerance_mv", ptr->tolerance_mv);
}


static void JSON_add_VoltageProbeInfo_full(JSONWriter* json_writer, const VoltageProbeInfo* info)
{
    const VoltageProbeInfoFull* ptr = &info->full;

    JSON_ADD_KEYWORD_INT(json_writer, "handle", ptr->handle);
    JSON_ADD_KEYWORD_INT(json_writer, "location_and_status", ptr->location_and_status);
    JSON_ADD_KEYWORD_INT(json_writer, "accuracy_hundredth_percent", ptr->accuracy_hundredth_percent);
    JSON_ADD_KEYWORD_INT(json_writer, "oem_defined", ptr->oem_defined);
}


static void JSON_add_VoltageProbeInfo_entry(JSONWriter* json_writer, const VoltageProbeInfo* info)
{
    JSON_ADD_DICTIONARY(json_writer,
        JSON_ADD_KEYWORD_DICTIONARY(json_writer, "default",
            JSON_add_VoltageProbeInfo_default(json_writer, info);
        );

        if (info->has_detailed_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "detailed",
                JSON_add_VoltageProbeInfo_detailed(json_writer, info);
            );
        }

        if (info->has_full_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "full",
                JSON_add_VoltageProbeInfo_full(json_writer, info);
            );
        }
    );
}


void SMBIOS_JSON_add_VoltageProbeInfo(JSONWriter* json_writer, const VoltageProbeInfo* infos, size_t count)
{
    if (json_writer == NULL || (infos == NULL && count > 0))
        return;

    JSON_ADD_KEYWORD_LIST(json_writer, "voltage_probes",
        for (size_t i = 0; i < count; i++)
        {
            JSON_add_VoltageProbeInfo_entry(json_writer, &infos[i]);
        }
    );
}
