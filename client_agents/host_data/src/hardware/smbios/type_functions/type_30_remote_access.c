#include "../type_structs/type_30_remote_access_struct.h"

#include "../smbios_string.h"
#include "../smbios_types.h"

#include "../../../shared/makros.h"



RemoteAccessInfoDefault SMBIOS_PARSE_TYPE_30_DEFAULT(
    SMBiosData* bios_data,
    SMBIOS_Struct_RemoteAccessRaw* remote_access_info_raw,
    SMBiosStringArea* string_area
)
{
    RemoteAccessInfoDefault remote_access_info_default = {0};

    (void)bios_data;

    remote_access_info_default.manufacturer = SMBIOS_GET_STRING(string_area, remote_access_info_raw, SMBIOS_Struct_RemoteAccessRaw, manufacturer);
    remote_access_info_default.inbound_enabled = (remote_access_info_raw->header.length < offsetof(SMBIOS_Struct_RemoteAccessRaw, connections) + sizeof(remote_access_info_raw->connections)) ? -2 : (int32_t)((remote_access_info_raw->connections >> 0) & 1);

    return remote_access_info_default;
}


RemoteAccessInfoDetailed SMBIOS_PARSE_TYPE_30_DETAILED(
    SMBiosData* bios_data,
    SMBIOS_Struct_RemoteAccessRaw* remote_access_info_raw,
    SMBiosStringArea* string_area
)
{
    RemoteAccessInfoDetailed remote_access_info_detailed = {0};

    (void)bios_data;
    (void)string_area;

    remote_access_info_detailed.outbound_enabled = (remote_access_info_raw->header.length < offsetof(SMBIOS_Struct_RemoteAccessRaw, connections) + sizeof(remote_access_info_raw->connections)) ? -2 : (int32_t)((remote_access_info_raw->connections >> 1) & 1);

    return remote_access_info_detailed;
}


RemoteAccessInfoFull SMBIOS_PARSE_TYPE_30_FULL(
    SMBiosData* bios_data,
    SMBIOS_Struct_RemoteAccessRaw* remote_access_info_raw,
    SMBiosStringArea* string_area
)
{
    RemoteAccessInfoFull remote_access_info_full = {0};

    (void)bios_data;
    (void)string_area;

    remote_access_info_full.handle = remote_access_info_raw->header.handle;
    remote_access_info_full.connections = SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(remote_access_info_raw, SMBIOS_Struct_RemoteAccessRaw, connections, int32_t, -2);

    return remote_access_info_full;
}

SMBIOS_DEFINE_GET_INFO(SMBIOS_get_remote_access_info, RemoteAccessInfo, SMBIOS_Struct_RemoteAccessRaw, 30)
