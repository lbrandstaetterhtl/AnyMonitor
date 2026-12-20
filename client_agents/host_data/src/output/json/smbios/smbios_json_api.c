#include "smbios_json_convert_functions.h"
#include "smbios_json_api.h"


static const char* SMBIOS_JSON_get_detail_string(
    SMBiosDataDetailLevel detail_level)
{
    switch (detail_level)
    {
        case SMBIOS_DATA_DETAIL_DEFAULT:
            return "default";

        case SMBIOS_DATA_DETAIL_DETAILED:
            return "detailed";

        case SMBIOS_DATA_DETAIL_FULL:
            return "full";

        default:
            return "unknown";
    }
}

static void SMBIOS_JSON_add_metadata(
    JSONWriter* json_writer,
    const SMBiosParsedData* parsed_data)
{
    const SMBiosData* raw_data = parsed_data->raw_data;

    JSON_ADD_KEYWORD_DICTIONARY(
        json_writer,
        "metadata",

        JSON_ADD_KEYWORD_STRING(json_writer,
            "title", "Hardware Inventory");

        JSON_ADD_KEYWORD_STRING(json_writer,
            "source", "SMBIOS");

        JSON_ADD_KEYWORD_INT(json_writer,
            "schema_version", SMBIOS_JSON_SCHEMA_VERSION);

        JSON_ADD_KEYWORD_STRING(json_writer,
            "detail_level",
            SMBIOS_JSON_get_detail_string(parsed_data->detail_level));


        JSON_ADD_KEYWORD_DICTIONARY(
            json_writer,
            "smbios",

            if (raw_data != NULL)
            {
                JSON_ADD_KEYWORD_INT(json_writer,
                    "major_version", raw_data->major_version);

                JSON_ADD_KEYWORD_INT(json_writer,
                    "minor_version", raw_data->minor_version);
            }
            else
            {
                JSON_ADD_KEYWORD_NULL(json_writer, "major_version");
                JSON_ADD_KEYWORD_NULL(json_writer, "minor_version");
            }

            JSON_ADD_KEYWORD_STRING(json_writer,
                "parser_specification", SMBIOS_SUPPORTED_VERSION_STRING);

            JSON_ADD_KEYWORD_LIST(
                json_writer,
                "supported_types",

                JSON_ADD_INT(json_writer, 0);
                JSON_ADD_INT(json_writer, 1);
                JSON_ADD_INT(json_writer, 2);
                JSON_ADD_INT(json_writer, 3);
                JSON_ADD_INT(json_writer, 4);
                JSON_ADD_INT(json_writer, 7);
                JSON_ADD_INT(json_writer, 17);
                JSON_ADD_INT(json_writer, 43);
            );
        );


        JSON_ADD_KEYWORD_DICTIONARY(
            json_writer,
            "value_definitions",

            JSON_ADD_KEYWORD_STRING(json_writer,
                "-1", "Unknown or invalid value. BIOS might not know what it is");

            JSON_ADD_KEYWORD_STRING(json_writer,
                "-2", "Field not present in SMBIOS structure. Major/Minor Version might not have this field");

            JSON_ADD_KEYWORD_STRING(json_writer,
                "-3", "Value exceeds supported integer range.");

            JSON_ADD_KEYWORD_STRING(json_writer,
                "null", "String unavailable");
        );
    );
}



SMBiosApiResult SMBIOS_JSON_convert_and_add_parsed_data_to_json(JSONWriter* json_writer, const SMBiosParsedData* parsed_data)
{
    if (json_writer == NULL || parsed_data == NULL)
        return SMBIOS_API_INVALID_ARGUMENT;

    if ((parsed_data->ram_count > 0 && parsed_data->ram_infos == NULL) ||
        (parsed_data->baseboard_count > 0 && parsed_data->baseboard_infos == NULL) ||
        (parsed_data->chassis_count > 0 && parsed_data->chassis_infos == NULL) ||
        (parsed_data->cpu_count > 0 && parsed_data->cpu_infos == NULL) ||
        (parsed_data->cache_count > 0 && parsed_data->cache_infos == NULL) ||
        (parsed_data->tpm_count > 0 && parsed_data->tpm_infos == NULL))
        return SMBIOS_API_INVALID_ARGUMENT;

    SMBIOS_JSON_add_BIOSInfo(json_writer, parsed_data->bios_info);
    SMBIOS_JSON_add_SystemInfo(json_writer, parsed_data->system_info);
    SMBIOS_JSON_add_BaseboardInfo(json_writer, parsed_data->baseboard_infos, parsed_data->baseboard_count);
    SMBIOS_JSON_add_ChassisInfo(json_writer, parsed_data->chassis_infos, parsed_data->chassis_count);
    SMBIOS_JSON_add_CPUInfo(json_writer, parsed_data->cpu_infos, parsed_data->cpu_count);
    SMBIOS_JSON_add_CacheInfo(json_writer, parsed_data->cache_infos, parsed_data->cache_count);
    SMBIOS_JSON_add_TPMInfo(json_writer, parsed_data->tpm_infos, parsed_data->tpm_count);

    SMBIOS_JSON_add_RAMInfo(
        json_writer,
        parsed_data->ram_infos,
        parsed_data->ram_count
    );

    return SMBIOS_API_SUCCESS;
}


SMBiosApiResult SMBIOS_JSON_convert_and_export_parsed_data_to_json(const char* json_file, const SMBiosParsedData* parsed_data)
{
    if (json_file == NULL || parsed_data == NULL)
        return SMBIOS_API_INVALID_ARGUMENT;
    
    JSONWriter* json_writer = JSON_create(json_file, JSON_DEFAULT_INDEX_DEPTH);
    if (json_writer == NULL)
        return SMBIOS_API_JSON_WRITER_CREATION_ERROR;

    SMBIOS_JSON_add_metadata(json_writer, parsed_data);

    SMBiosApiResult result = SMBIOS_JSON_convert_and_add_parsed_data_to_json(
        json_writer,
        parsed_data
    );
    if (result != SMBIOS_API_SUCCESS)
    {
        JSON_finish_and_destroy(json_writer);
        return result;
    }
        

    JSON_finish_and_destroy(json_writer);
    return SMBIOS_API_SUCCESS;
}



SMBiosApiResult SMBIOS_JSON_get_parsed_data_and_convert_export_to_json(const char* json_file, SMBiosDataDetailLevel detail_level)
{
    if (json_file == NULL)
        return SMBIOS_API_INVALID_ARGUMENT;

 
    SMBiosParsedData* parsed_data = NULL;
    SMBiosApiResult result = SMBIOS_get_parsed_data(
        &parsed_data,
        detail_level
    );
    if (result != SMBIOS_API_SUCCESS)
        return result;
    
        
    
    result = SMBIOS_JSON_convert_and_export_parsed_data_to_json(json_file, parsed_data);
    SMBIOS_destroy_parsed_data(parsed_data);

    return result;

}
