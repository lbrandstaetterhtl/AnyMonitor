#include "../type_structs/type_38_ipmi_device_struct.h"

#include "../smbios_string.h"
#include "../smbios_types.h"

#include "../../../shared/makros.h"
#include <inttypes.h>
#include <stdio.h>



IPMIDeviceInfoDefault SMBIOS_PARSE_TYPE_38_DEFAULT(
    SMBiosData* bios_data,
    SMBIOS_Struct_IPMIDeviceRaw* ipmi_device_info_raw,
    SMBiosStringArea* string_area
)
{
    IPMIDeviceInfoDefault ipmi_device_info_default = {0};

    (void)bios_data;
    (void)string_area;

    ipmi_device_info_default.interface_type = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(ipmi_device_info_raw, SMBIOS_Struct_IPMIDeviceRaw, interface_type, int32_t, -2);
    ipmi_device_info_default.ipmi_spec_revision_raw = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(ipmi_device_info_raw, SMBIOS_Struct_IPMIDeviceRaw, ipmi_spec_revision_raw, int32_t, -2);
    ipmi_device_info_default.ipmi_spec_major = (ipmi_device_info_raw->header.length < offsetof(SMBIOS_Struct_IPMIDeviceRaw, ipmi_spec_revision_raw) + sizeof(ipmi_device_info_raw->ipmi_spec_revision_raw)) ? -2 : (int32_t)((ipmi_device_info_raw->ipmi_spec_revision_raw >> 4) & 15);

    return ipmi_device_info_default;
}


IPMIDeviceInfoDetailed SMBIOS_PARSE_TYPE_38_DETAILED(
    SMBiosData* bios_data,
    SMBIOS_Struct_IPMIDeviceRaw* ipmi_device_info_raw,
    SMBiosStringArea* string_area
)
{
    IPMIDeviceInfoDetailed ipmi_device_info_detailed = {0};

    (void)bios_data;
    (void)string_area;

    ipmi_device_info_detailed.i2c_slave_address_raw = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(ipmi_device_info_raw, SMBIOS_Struct_IPMIDeviceRaw, i2c_slave_address_raw, int32_t, -2);
    ipmi_device_info_detailed.nv_storage_device_address = SMBIOS_GET_FIELD_WITH_UNKNOWN(ipmi_device_info_raw, SMBIOS_Struct_IPMIDeviceRaw, nv_storage_device_address, int32_t, 255);
    ipmi_device_info_detailed.interrupt_number = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(ipmi_device_info_raw, SMBIOS_Struct_IPMIDeviceRaw, interrupt_number, int32_t, -2);
    ipmi_device_info_detailed.ipmi_spec_minor = (ipmi_device_info_raw->header.length < offsetof(SMBIOS_Struct_IPMIDeviceRaw, ipmi_spec_revision_raw) + sizeof(ipmi_device_info_raw->ipmi_spec_revision_raw)) ? -2 : (int32_t)((ipmi_device_info_raw->ipmi_spec_revision_raw >> 0) & 15);

    return ipmi_device_info_detailed;
}


IPMIDeviceInfoFull SMBIOS_PARSE_TYPE_38_FULL(
    SMBiosData* bios_data,
    SMBIOS_Struct_IPMIDeviceRaw* ipmi_device_info_raw,
    SMBiosStringArea* string_area
)
{
    IPMIDeviceInfoFull ipmi_device_info_full = {0};

    (void)bios_data;
    (void)string_area;

    ipmi_device_info_full.handle = ipmi_device_info_raw->header.handle;
    if (ipmi_device_info_raw->header.length >= offsetof(SMBIOS_Struct_IPMIDeviceRaw, base_address_raw) + sizeof(ipmi_device_info_raw->base_address_raw))
        snprintf(ipmi_device_info_full.base_address_raw, sizeof(ipmi_device_info_full.base_address_raw), "0x%016" PRIx64, ipmi_device_info_raw->base_address_raw);
    ipmi_device_info_full.base_address_modifier_interrupt_info = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(ipmi_device_info_raw, SMBIOS_Struct_IPMIDeviceRaw, base_address_modifier_interrupt_info, int32_t, -2);

    return ipmi_device_info_full;
}

SMBIOS_DEFINE_GET_INFO(SMBIOS_get_ipmi_device_info, IPMIDeviceInfo, SMBIOS_Struct_IPMIDeviceRaw, 38)
