#ifndef TYPE_38_IPMI_DEVICE_STRUCT_H
#define TYPE_38_IPMI_DEVICE_STRUCT_H

#include "../smbios.h"
#include <stdint.h>
#include <stddef.h>

#define SMBIOS_3_10_IPMI_DEVICE_RAW_SIZE 18

#pragma pack(push, 1)

typedef struct
{
    SMBiosHeader header; // 0x00
    uint8_t interface_type; // 0x04
    uint8_t ipmi_spec_revision_raw; // 0x05
    uint8_t i2c_slave_address_raw; // 0x06
    uint8_t nv_storage_device_address; // 0x07
    uint64_t base_address_raw; // 0x08
    uint8_t base_address_modifier_interrupt_info; // 0x10
    uint8_t interrupt_number; // 0x11
} SMBIOS_Struct_IPMIDeviceRaw;

#pragma pack(pop)

_Static_assert(sizeof(SMBIOS_Struct_IPMIDeviceRaw) == SMBIOS_3_10_IPMI_DEVICE_RAW_SIZE, "Invalid SMBIOS Type 38 size");


typedef struct
{
    int32_t interface_type;
    int32_t ipmi_spec_revision_raw;
    int32_t ipmi_spec_major;
} IPMIDeviceInfoDefault;


typedef struct
{
    int32_t i2c_slave_address_raw;
    int32_t nv_storage_device_address;
    int32_t interrupt_number;
    int32_t ipmi_spec_minor;
} IPMIDeviceInfoDetailed;


typedef struct
{
    int32_t handle;
    char base_address_raw[19];
    int32_t base_address_modifier_interrupt_info;
} IPMIDeviceInfoFull;


typedef struct
{
    IPMIDeviceInfoDefault basic;

    int has_detailed_info;
    IPMIDeviceInfoDetailed detailed;

    int has_full_info;
    IPMIDeviceInfoFull full;

} IPMIDeviceInfo;

#endif
