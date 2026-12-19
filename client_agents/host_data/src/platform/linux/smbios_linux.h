#ifndef SMBIOS_LINUX_H
#define SMBIOS_LINUX_H

#include "../../hardware/smbios/smbios.h"


#define SMBIOS_ENTRY_POINT_PATH \
    "/sys/firmware/dmi/tables/smbios_entry_point"

#define SMBIOS_TABLE_PATH \
    "/sys/firmware/dmi/tables/DMI"


SMBiosData* SMBIOS_get_tables(void);

#endif