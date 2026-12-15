#ifndef SMBIOS_WINDOWS_H
#define SMBIOS_WINDOWS_H

#include <windows.h>

struct _RawSMBIOSDataWindows
{
    BYTE    Used20CallingMethod;
    BYTE    SMBIOSMajorVersion;
    BYTE    SMBIOSMinorVersion;
    BYTE    DmiRevision;
    DWORD   Length;
    BYTE    SMBIOSTableData[];
};

typedef struct _RawSMBIOSDataWindows RawSMBIOSDataWindows;


#endif