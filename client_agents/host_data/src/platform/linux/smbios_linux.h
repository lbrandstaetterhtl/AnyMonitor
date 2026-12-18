#ifndef SMBIOS_LINUX_H
#define SMBIOS_LINUX_H

#include "../../hardware/smbios/smbios.h"



typedef struct _RawSMBIOSDataLinux RawSMBIOSDataLinux;

SMBiosData* SMBIOS_get_tables(void);

#endif