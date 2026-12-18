#ifndef SMBIOS_STRING_H
#define SMBIOS_STRING_H

#include "smbios.h"
#include "../../shared/makros.h"

#include <stdint.h>
#include <stddef.h>

typedef struct
{
    const uint8_t* data;
    size_t length;

} SMBiosStringArea;



//Compatibility/Insights Function start
int64_t SMBIOS_bytes_till_target_string(
    const SMBiosStringArea* string_area, 
    size_t target_index
);

const char* SMBIOS_read_next_string(
    const SMBiosStringArea* string_area,
    const size_t skip_bytes
);


const char* SMBIOS_get_string_by_index(
    const SMBiosStringArea* string_area,
    int64_t index
);


//Compatibility/Insights Function end


int SMBIOS_get_string_area(
    const SMBiosData* bios_data,
    size_t string_start,
    SMBiosStringArea* string_area
);


//This makro is basically enough to read strings after creating the string area. But if someone doesn't like it or something, all the individual componentns are also here
#define SMBIOS_GET_STRING(string_area, obj, struct_type, field) \
    SMBIOS_get_string_by_index(                                      \
        (string_area),                                               \
        SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(                    \
            (obj), struct_type, field, int64_t, -2                   \
        )                                                            \
    )


void SMBIOS_skip_strings(
    SMBiosData *bios_data,
    const SMBiosStringArea* string_area
);


#endif