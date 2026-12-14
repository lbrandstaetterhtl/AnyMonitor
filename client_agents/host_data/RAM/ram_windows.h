#ifndef RAM_WINDOWS_H
#define RAM_WINDOWS_H
 
#include <stdint.h>


typedef enum {
    PHYSICAL_TOTAL_RAM = 0,
    PHYSICAL_AVAILABLE_RAM = 1,
    PHYSICAL_USED_RAM = 2,
    VIRTUAL_TOTAL_RAM = 3,
    VIRTUAL_AVAILABLE_RAM = 4
} RAMValue;

int64_t RAM_WINDOWS_get(RAMValue value);

//For foreign programing languages friendliness which might not be able to use C enums
int64_t RAM_WINDOWS_get_total_physical(void);

int64_t RAM_WINDOWS_get_used_physical(void);

int64_t RAM_WINDOWS_get_available_physical(void);

int64_t RAM_WINDOWS_get_total_virtual(void);

int64_t RAM_WINDOWS_get_available_virtual(void);


#endif