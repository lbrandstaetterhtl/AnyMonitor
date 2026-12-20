#ifndef TYPE_ALL_STRUCTS_H
#define TYPE_ALL_STRUCTS_H

#include <assert.h>

/*
------- ALL SUPPORTED SMBIOS FIELDS ---------
In this file all supported fields as structs get included.
Used for lazinnes and clean import on other files

All structs have all fields available of the SMBIOS 3.10 standard
Also checks if the structs are the defined size (padding is bad). Stops compiler if something isn't right
*/

#include "type_00_bios_struct.h"
#include "type_01_system_struct.h"
#include "type_02_baseboard_struct.h"
#include "type_03_chassis_struct.h"
#include "type_04_cpu_struct.h"
#include "type_07_cache_struct.h"
#include "type_43_tpm_struct.h"
#include "type_17_ram_struct.h"





#endif
