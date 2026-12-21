#include "smbios_json_convert_functions.h"
#include "../../../hardware/smbios/smbios_string.h"
#include "../../../shared/read.h"


static void JSON_add_AdditionalInformationInfo_default(JSONWriter* json_writer, const AdditionalInformationInfo* info)
{
    const AdditionalInformationInfoDefault* ptr = &info->basic;

    JSON_ADD_KEYWORD_INT(json_writer, "entry_count", ptr->entry_count);
}


static void JSON_add_AdditionalInformationInfo_detailed(JSONWriter* json_writer, const AdditionalInformationInfo* info)
{
    const AdditionalInformationInfoDetailed* ptr = &info->detailed;





    SMBiosStringArea area = {ptr->string_data, ptr->string_length};
    size_t offset = 0;
    JSON_ADD_KEYWORD_LIST(json_writer, "entries",
        for (int32_t i = 0; i < ptr->entry_count && ptr->entries != NULL; i++)
        {
            if (offset >= ptr->entries_length)
                break;
            const uint8_t* entry = ptr->entries + offset;
            size_t length = entry[0];
            if (length < 6 || length > ptr->entries_length - offset)
                break;
            JSON_ADD_DICTIONARY(json_writer,
                JSON_ADD_KEYWORD_INT(json_writer, "entry_length", length);
                JSON_ADD_KEYWORD_INT(json_writer, "referenced_handle", read_u16(entry + 1));
                JSON_ADD_KEYWORD_INT(json_writer, "referenced_offset", entry[3]);
                JSON_ADD_KEYWORD_STRING(json_writer, "description", SMBIOS_get_string_by_index(&area, entry[4]));
                JSON_ADD_KEYWORD_LIST(json_writer, "value_bytes",
                    for (size_t j = 5; j < length; j++)
                        JSON_ADD_INT(json_writer, entry[j]);
                );
            );
            offset += length;
        }
    );
}


static void JSON_add_AdditionalInformationInfo_full(JSONWriter* json_writer, const AdditionalInformationInfo* info)
{
    const AdditionalInformationInfoFull* ptr = &info->full;

    JSON_ADD_KEYWORD_INT(json_writer, "handle", ptr->handle);
}


static void JSON_add_AdditionalInformationInfo_entry(JSONWriter* json_writer, const AdditionalInformationInfo* info)
{
    JSON_ADD_DICTIONARY(json_writer,
        JSON_ADD_KEYWORD_DICTIONARY(json_writer, "default",
            JSON_add_AdditionalInformationInfo_default(json_writer, info);
        );

        if (info->has_detailed_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "detailed",
                JSON_add_AdditionalInformationInfo_detailed(json_writer, info);
            );
        }

        if (info->has_full_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "full",
                JSON_add_AdditionalInformationInfo_full(json_writer, info);
            );
        }
    );
}


void SMBIOS_JSON_add_AdditionalInformationInfo(JSONWriter* json_writer, const AdditionalInformationInfo* infos, size_t count)
{
    if (json_writer == NULL || (infos == NULL && count > 0))
        return;

    JSON_ADD_KEYWORD_LIST(json_writer, "additional_information",
        for (size_t i = 0; i < count; i++)
        {
            JSON_add_AdditionalInformationInfo_entry(json_writer, &infos[i]);
        }
    );
}
