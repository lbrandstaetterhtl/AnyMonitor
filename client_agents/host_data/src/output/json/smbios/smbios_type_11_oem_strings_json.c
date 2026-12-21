#include "smbios_json_convert_functions.h"
#include "../../../hardware/smbios/smbios_string.h"


static void JSON_add_OEMStringsInfo_default(JSONWriter* json_writer, const OEMStringsInfo* info)
{
    const OEMStringsInfoDefault* ptr = &info->basic;

    JSON_ADD_KEYWORD_INT(json_writer, "string_count", ptr->string_count);
}


static void JSON_add_OEMStringsInfo_detailed(JSONWriter* json_writer, const OEMStringsInfo* info)
{
    const OEMStringsInfoDetailed* ptr = &info->detailed;


    SMBiosStringArea area = {ptr->string_data, ptr->string_length};
    JSON_ADD_KEYWORD_LIST(json_writer, "strings",
        for (int32_t i = 1; i <= ptr->string_count; i++)
        {
            JSON_ADD_STRING(json_writer, SMBIOS_get_string_by_index(&area, i));
        }
    );

}


static void JSON_add_OEMStringsInfo_full(JSONWriter* json_writer, const OEMStringsInfo* info)
{
    const OEMStringsInfoFull* ptr = &info->full;

    JSON_ADD_KEYWORD_INT(json_writer, "handle", ptr->handle);
}


static void JSON_add_OEMStringsInfo_entry(JSONWriter* json_writer, const OEMStringsInfo* info)
{
    JSON_ADD_DICTIONARY(json_writer,
        JSON_ADD_KEYWORD_DICTIONARY(json_writer, "default",
            JSON_add_OEMStringsInfo_default(json_writer, info);
        );

        if (info->has_detailed_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "detailed",
                JSON_add_OEMStringsInfo_detailed(json_writer, info);
            );
        }

        if (info->has_full_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "full",
                JSON_add_OEMStringsInfo_full(json_writer, info);
            );
        }
    );
}


void SMBIOS_JSON_add_OEMStringsInfo(JSONWriter* json_writer, const OEMStringsInfo* infos, size_t count)
{
    if (json_writer == NULL || (infos == NULL && count > 0))
        return;

    JSON_ADD_KEYWORD_LIST(json_writer, "oem_strings",
        for (size_t i = 0; i < count; i++)
        {
            JSON_add_OEMStringsInfo_entry(json_writer, &infos[i]);
        }
    );
}
