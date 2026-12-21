#include "smbios_json_convert_functions.h"


static void JSON_add_TemperatureProbeInfo_default(JSONWriter* json_writer, const TemperatureProbeInfo* info)
{
    const TemperatureProbeInfoDefault* ptr = &info->basic;

    JSON_ADD_KEYWORD_STRING(json_writer, "description", ptr->description);
    JSON_ADD_KEYWORD_INT(json_writer, "nominal_value_tenth_c_raw", ptr->nominal_value_tenth_c_raw);
    JSON_ADD_KEYWORD_INT(json_writer, "location", ptr->location);
    JSON_ADD_KEYWORD_INT(json_writer, "status", ptr->status);
}


static void JSON_add_TemperatureProbeInfo_detailed(JSONWriter* json_writer, const TemperatureProbeInfo* info)
{
    const TemperatureProbeInfoDetailed* ptr = &info->detailed;

    JSON_ADD_KEYWORD_INT(json_writer, "maximum_value_tenth_c_raw", ptr->maximum_value_tenth_c_raw);
    JSON_ADD_KEYWORD_INT(json_writer, "minimum_value_tenth_c_raw", ptr->minimum_value_tenth_c_raw);
    JSON_ADD_KEYWORD_INT(json_writer, "resolution_millidegree_c", ptr->resolution_millidegree_c);
    JSON_ADD_KEYWORD_INT(json_writer, "tolerance_tenth_c_raw", ptr->tolerance_tenth_c_raw);
}


static void JSON_add_TemperatureProbeInfo_full(JSONWriter* json_writer, const TemperatureProbeInfo* info)
{
    const TemperatureProbeInfoFull* ptr = &info->full;

    JSON_ADD_KEYWORD_INT(json_writer, "handle", ptr->handle);
    JSON_ADD_KEYWORD_INT(json_writer, "location_and_status", ptr->location_and_status);
    JSON_ADD_KEYWORD_INT(json_writer, "accuracy_hundredth_percent", ptr->accuracy_hundredth_percent);
    JSON_ADD_KEYWORD_INT(json_writer, "oem_defined", ptr->oem_defined);
}


static void JSON_add_TemperatureProbeInfo_entry(JSONWriter* json_writer, const TemperatureProbeInfo* info)
{
    JSON_ADD_DICTIONARY(json_writer,
        JSON_ADD_KEYWORD_DICTIONARY(json_writer, "default",
            JSON_add_TemperatureProbeInfo_default(json_writer, info);
        );

        if (info->has_detailed_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "detailed",
                JSON_add_TemperatureProbeInfo_detailed(json_writer, info);
            );
        }

        if (info->has_full_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "full",
                JSON_add_TemperatureProbeInfo_full(json_writer, info);
            );
        }
    );
}


void SMBIOS_JSON_add_TemperatureProbeInfo(JSONWriter* json_writer, const TemperatureProbeInfo* infos, size_t count)
{
    if (json_writer == NULL || (infos == NULL && count > 0))
        return;

    JSON_ADD_KEYWORD_LIST(json_writer, "temperature_probes",
        for (size_t i = 0; i < count; i++)
        {
            JSON_add_TemperatureProbeInfo_entry(json_writer, &infos[i]);
        }
    );
}
