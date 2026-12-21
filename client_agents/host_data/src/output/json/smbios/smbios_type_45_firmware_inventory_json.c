#include "smbios_json_convert_functions.h"
#include "../../../shared/read.h"


static void JSON_add_FirmwareInventoryInfo_default(JSONWriter* json_writer, const FirmwareInventoryInfo* info)
{
    const FirmwareInventoryInfoDefault* ptr = &info->basic;

    JSON_ADD_KEYWORD_STRING(json_writer, "component_name", ptr->component_name);
    JSON_ADD_KEYWORD_STRING(json_writer, "firmware_version", ptr->firmware_version);
    JSON_ADD_KEYWORD_STRING(json_writer, "manufacturer", ptr->manufacturer);
    JSON_ADD_KEYWORD_INT(json_writer, "state", ptr->state);
}


static void JSON_add_FirmwareInventoryInfo_detailed(JSONWriter* json_writer, const FirmwareInventoryInfo* info)
{
    const FirmwareInventoryInfoDetailed* ptr = &info->detailed;

    JSON_ADD_KEYWORD_INT(json_writer, "version_format", ptr->version_format);
    JSON_ADD_KEYWORD_STRING(json_writer, "firmware_id", ptr->firmware_id);
    JSON_ADD_KEYWORD_INT(json_writer, "firmware_id_format", ptr->firmware_id_format);
    JSON_ADD_KEYWORD_STRING(json_writer, "release_date", ptr->release_date);
    JSON_ADD_KEYWORD_STRING(json_writer, "lowest_supported_version", ptr->lowest_supported_version);
    JSON_ADD_KEYWORD_INT(json_writer, "image_size_bytes", ptr->image_size_bytes);
}


static void JSON_add_FirmwareInventoryInfo_full(JSONWriter* json_writer, const FirmwareInventoryInfo* info)
{
    const FirmwareInventoryInfoFull* ptr = &info->full;

    JSON_ADD_KEYWORD_INT(json_writer, "handle", ptr->handle);
    JSON_ADD_KEYWORD_INT(json_writer, "characteristics", ptr->characteristics);
    JSON_ADD_KEYWORD_INT(json_writer, "associated_component_count", ptr->associated_component_count);
    if (ptr->associated_component_count < 0 || (ptr->associated_component_count > 0 && ptr->associated_component_handles == NULL))
    {
        JSON_ADD_KEYWORD_NULL(json_writer, "associated_component_handles");
    }
    else
    {
        JSON_ADD_KEYWORD_LIST(json_writer, "associated_component_handles",
            for (int32_t i = 0; i < ptr->associated_component_count; i++)
            {
                JSON_ADD_INT(json_writer, read_u16(ptr->associated_component_handles + i * 2));
            }
        );
    }
}


static void JSON_add_FirmwareInventoryInfo_entry(JSONWriter* json_writer, const FirmwareInventoryInfo* info)
{
    JSON_ADD_DICTIONARY(json_writer,
        JSON_ADD_KEYWORD_DICTIONARY(json_writer, "default",
            JSON_add_FirmwareInventoryInfo_default(json_writer, info);
        );

        if (info->has_detailed_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "detailed",
                JSON_add_FirmwareInventoryInfo_detailed(json_writer, info);
            );
        }

        if (info->has_full_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "full",
                JSON_add_FirmwareInventoryInfo_full(json_writer, info);
            );
        }
    );
}


void SMBIOS_JSON_add_FirmwareInventoryInfo(JSONWriter* json_writer, const FirmwareInventoryInfo* infos, size_t count)
{
    if (json_writer == NULL || (infos == NULL && count > 0))
        return;

    JSON_ADD_KEYWORD_LIST(json_writer, "firmware_inventory",
        for (size_t i = 0; i < count; i++)
        {
            JSON_add_FirmwareInventoryInfo_entry(json_writer, &infos[i]);
        }
    );
}
