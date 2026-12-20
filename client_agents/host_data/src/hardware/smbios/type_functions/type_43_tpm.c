#include "../type_structs/type_43_tpm_struct.h"

#include "../smbios_string.h"
#include "../smbios_types.h"

#include "../../../shared/makros.h"

#include <stdio.h>
#include <inttypes.h>

static void _Get_vendor_id(SMBIOS_Struct_TPMRaw* tpm_info_raw, char dest[5])
{
    if (tpm_info_raw->header.length < 0x08)
        return;
    for (size_t i = 0; i < 4; i++)
    {
        uint8_t value = tpm_info_raw->vendor_id[i];
        if (value == 0)
            break;
        dest[i] = value >= 0x20 && value <= 0x7E ? (char)value : '?';
    }
    dest[4] = '\0';
}

static int32_t _Get_characteristic(SMBIOS_Struct_TPMRaw* tpm_info_raw, unsigned bit)
{
    if (tpm_info_raw->header.length < 0x1B)
        return -2;
    if (IS_BIT_SET(tpm_info_raw->characteristics, 2))
        return -1;
    return IS_BIT_SET(tpm_info_raw->characteristics, bit);
}

static void _Get_characteristics(SMBIOS_Struct_TPMRaw* tpm_info_raw, char dest[19])
{
    if (tpm_info_raw->header.length >= 0x1B)
        snprintf(dest, 19, "0x%016" PRIx64, tpm_info_raw->characteristics);
}


TPMInfoDefault SMBIOS_PARSE_TYPE_43_DEFAULT(
    SMBiosData* bios_data,
    SMBIOS_Struct_TPMRaw* tpm_info_raw,
    SMBiosStringArea* string_area
)
{
    TPMInfoDefault tpm_info_default = {0};

    (void)bios_data;

    _Get_vendor_id(tpm_info_raw, tpm_info_default.vendor_id);
    tpm_info_default.major_spec_version = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(tpm_info_raw, SMBIOS_Struct_TPMRaw, major_spec_version, int32_t, -2);
    tpm_info_default.minor_spec_version = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(tpm_info_raw, SMBIOS_Struct_TPMRaw, minor_spec_version, int32_t, -2);
    tpm_info_default.description = SMBIOS_GET_STRING(string_area, tpm_info_raw, SMBIOS_Struct_TPMRaw, description);

    return tpm_info_default;
}


TPMInfoDetailed SMBIOS_PARSE_TYPE_43_DETAILED(
    SMBiosData* bios_data,
    SMBIOS_Struct_TPMRaw* tpm_info_raw,
    SMBiosStringArea* string_area
)
{
    TPMInfoDetailed tpm_info_detailed = {0};

    (void)bios_data;
    (void)string_area;

    tpm_info_detailed.firmware_version_1 = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(tpm_info_raw, SMBIOS_Struct_TPMRaw, firmware_version_1, int64_t, -2);
    tpm_info_detailed.firmware_version_2 = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(tpm_info_raw, SMBIOS_Struct_TPMRaw, firmware_version_2, int64_t, -2);
    tpm_info_detailed.configurable_via_firmware_update = _Get_characteristic(tpm_info_raw, 3);
    tpm_info_detailed.configurable_via_platform_software = _Get_characteristic(tpm_info_raw, 4);
    tpm_info_detailed.configurable_via_oem = _Get_characteristic(tpm_info_raw, 5);

    return tpm_info_detailed;
}


TPMInfoFull SMBIOS_PARSE_TYPE_43_FULL(
    SMBiosData* bios_data,
    SMBIOS_Struct_TPMRaw* tpm_info_raw,
    SMBiosStringArea* string_area
)
{
    TPMInfoFull tpm_info_full = {0};

    (void)bios_data;
    (void)string_area;

    tpm_info_full.handle = tpm_info_raw->header.handle;
    _Get_characteristics(tpm_info_raw, tpm_info_full.characteristics);
    tpm_info_full.oem_defined = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(tpm_info_raw, SMBIOS_Struct_TPMRaw, oem_defined, int64_t, -2);

    return tpm_info_full;
}

SMBIOS_DEFINE_GET_INFO(SMBIOS_get_tpm_info, TPMInfo, SMBIOS_Struct_TPMRaw, 43)
