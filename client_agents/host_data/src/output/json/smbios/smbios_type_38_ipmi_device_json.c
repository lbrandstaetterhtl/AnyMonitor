#include "smbios_json_convert_functions.h"


static void JSON_add_IPMIDeviceInfo_default(JSONWriter* json_writer, const IPMIDeviceInfo* info)
{
    const IPMIDeviceInfoDefault* ptr = &info->basic;

    JSON_ADD_KEYWORD_INT(json_writer, "interface_type", ptr->interface_type);
    JSON_ADD_KEYWORD_INT(json_writer, "ipmi_spec_revision_raw", ptr->ipmi_spec_revision_raw);
    JSON_ADD_KEYWORD_INT(json_writer, "ipmi_spec_major", ptr->ipmi_spec_major);
}


static void JSON_add_IPMIDeviceInfo_detailed(JSONWriter* json_writer, const IPMIDeviceInfo* info)
{
    const IPMIDeviceInfoDetailed* ptr = &info->detailed;

    JSON_ADD_KEYWORD_INT(json_writer, "i2c_slave_address_raw", ptr->i2c_slave_address_raw);
    JSON_ADD_KEYWORD_INT(json_writer, "nv_storage_device_address", ptr->nv_storage_device_address);
    JSON_ADD_KEYWORD_INT(json_writer, "interrupt_number", ptr->interrupt_number);
    JSON_ADD_KEYWORD_INT(json_writer, "ipmi_spec_minor", ptr->ipmi_spec_minor);
}


static void JSON_add_IPMIDeviceInfo_full(JSONWriter* json_writer, const IPMIDeviceInfo* info)
{
    const IPMIDeviceInfoFull* ptr = &info->full;

    JSON_ADD_KEYWORD_INT(json_writer, "handle", ptr->handle);
    JSON_ADD_KEYWORD_STRING(json_writer, "base_address_raw", ptr->base_address_raw[0] ? ptr->base_address_raw : NULL);
    JSON_ADD_KEYWORD_INT(json_writer, "base_address_modifier_interrupt_info", ptr->base_address_modifier_interrupt_info);
}


static void JSON_add_IPMIDeviceInfo_entry(JSONWriter* json_writer, const IPMIDeviceInfo* info)
{
    JSON_ADD_DICTIONARY(json_writer,
        JSON_ADD_KEYWORD_DICTIONARY(json_writer, "default",
            JSON_add_IPMIDeviceInfo_default(json_writer, info);
        );

        if (info->has_detailed_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "detailed",
                JSON_add_IPMIDeviceInfo_detailed(json_writer, info);
            );
        }

        if (info->has_full_info)
        {
            JSON_ADD_KEYWORD_DICTIONARY(json_writer, "full",
                JSON_add_IPMIDeviceInfo_full(json_writer, info);
            );
        }
    );
}


void SMBIOS_JSON_add_IPMIDeviceInfo(JSONWriter* json_writer, const IPMIDeviceInfo* infos, size_t count)
{
    if (json_writer == NULL || (infos == NULL && count > 0))
        return;

    JSON_ADD_KEYWORD_LIST(json_writer, "ipmi_devices",
        for (size_t i = 0; i < count; i++)
        {
            JSON_add_IPMIDeviceInfo_entry(json_writer, &infos[i]);
        }
    );
}
