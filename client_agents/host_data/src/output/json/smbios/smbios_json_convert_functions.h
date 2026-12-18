#ifndef SMBIOS_JSON_CONVERT_FUNCTIONS_H
#define SMBIOS_JSON_CONVERT_FUNCTIONS_H

#include "../json.h"
#include "../../../hardware/smbios/type_structs/type_all_structs.h"

void SMBIOS_JSON_add_RAMInfo(
    JSONWriter* json_writer,
    const RAMInfo* ram_info,
    size_t ram_info_count
);

#endif