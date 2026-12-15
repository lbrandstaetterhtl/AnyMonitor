#include <sysinfoapi.h>

#include "ram_windows.h"






int64_t RAM_WINDOWS_get(RAMValue value)
{
    MEMORYSTATUSEX status = {
        .dwLength = sizeof(status)
    };

    if (!GlobalMemoryStatusEx(&status) != 0)
        return -1;
   

    switch (value)
    {
    case PHYSICAL_TOTAL_RAM:
        return status.ullTotalPhys;
        
    case PHYSICAL_AVAILABLE_RAM:
        return status.ullAvailPhys;

    case PHYSICAL_USED_RAM:
        return status.ullTotalPhys - status.ullAvailPhys;
    
    case VIRTUAL_TOTAL_RAM:
        return status.ullTotalVirtual;

    case VIRTUAL_AVAILABLE_RAM:
        return status.ullAvailVirtual;

    default:
        return -2;
    }
}

//For foreign programing languages friendliness which might not be able to use C enums

int64_t RAM_WINDOWS_get_total_physical(void)
{
    return RAM_WINDOWS_get(PHYSICAL_TOTAL_RAM);
}

int64_t RAM_WINDOWS_get_used_physical(void)
{
    return RAM_WINDOWS_get(PHYSICAL_USED_RAM);
}

int64_t RAM_WINDOWS_get_available_physical(void)
{
    return RAM_WINDOWS_get(PHYSICAL_AVAILABLE_RAM);
}

int64_t RAM_WINDOWS_get_total_virtual(void)
{
    return RAM_WINDOWS_get(VIRTUAL_TOTAL_RAM);
}

int64_t RAM_WINDOWS_get_available_virtual(void)
{
    return RAM_WINDOWS_get(VIRTUAL_AVAILABLE_RAM);
}
