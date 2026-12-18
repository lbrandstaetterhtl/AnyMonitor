#ifndef SMBIOS_JSON_API_H
#define SMBIOS_JSON_API_H

#include "../../../hardware/smbios/smbios_api.h"
#include "../json.h"

#define SMBIOS_JSON_SCHEMA_VERSION 1
#define JSON_DEFAULT_INDEX_DEPTH 4

SMBiosApiResult SMBIOS_JSON_get_parsed_data_and_convert_export_to_json(const char* json_file, SMBiosDataDetailLevel detail_level);

SMBiosApiResult SMBIOS_JSON_convert_and_add_parsed_data_to_json(JSONWriter* json_writer, const SMBiosParsedData* parsed_data);

SMBiosApiResult SMBIOS_JSON_get_parsed_data_and_convert_export_to_json(const char* json_file, SMBiosDataDetailLevel detail_level);

#endif