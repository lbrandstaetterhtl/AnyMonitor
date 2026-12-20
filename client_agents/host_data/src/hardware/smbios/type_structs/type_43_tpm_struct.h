#ifndef TYPE_43_TPM_STRUCT_H
#define TYPE_43_TPM_STRUCT_H

#include "../smbios.h"
#include <stdint.h>
#include <stddef.h>

#define SMBIOS_3_10_TPM_RAW_SIZE 31

#pragma pack(push, 1)

typedef struct
{
    SMBiosHeader header; // 0x00
    uint8_t vendor_id[4]; // 0x04
    uint8_t major_spec_version; // 0x08
    uint8_t minor_spec_version; // 0x09
    uint32_t firmware_version_1; // 0x0A
    uint32_t firmware_version_2; // 0x0E
    uint8_t description; // 0x12
    uint64_t characteristics; // 0x13
    uint32_t oem_defined; // 0x1B
} SMBIOS_Struct_TPMRaw;

#pragma pack(pop)

_Static_assert(sizeof(SMBIOS_Struct_TPMRaw) == SMBIOS_3_10_TPM_RAW_SIZE, "Invalid SMBIOS Type 43 size");


typedef struct
{
    char vendor_id[5];
    int32_t major_spec_version;
    int32_t minor_spec_version;
    const char* description;
} TPMInfoDefault;


typedef struct
{
    int64_t firmware_version_1;
    int64_t firmware_version_2;
    int32_t configurable_via_firmware_update;
    int32_t configurable_via_platform_software;
    int32_t configurable_via_oem;
} TPMInfoDetailed;


typedef struct
{
    int32_t handle;
    char characteristics[19];
    int64_t oem_defined;
} TPMInfoFull;


typedef struct
{
    TPMInfoDefault basic;

    int has_detailed_info;
    TPMInfoDetailed detailed;

    int has_full_info;
    TPMInfoFull full;

} TPMInfo;

#endif
