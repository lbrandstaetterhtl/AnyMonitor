#ifndef CPU_WINDOWS_H
#define CPU_WINDOWS_H

#include <stdint.h>

typedef enum 
{
    CPU_CACHE_L1_AMOUNT,
    CPU_CACHE_L2_AMOUNT,
    CPU_CACHE_L3_AMOUNT,

    CPU_CACHE_L1_CAPACITY,
    CPU_CACHE_L2_CAPACITY,
    CPU_CACHE_L3_CAPACITY,

    CPU_NUMA_NODES,
    CPU_PACKAGES,

    CPU_PHYSICAL_CORES,
    CPU_LOGICAL_CORES,


} CPUValue;




float CPU_get_usage(void);

int64_t CPU_get(CPUValue value);


//For foreign programing languages friendliness which might not be able to use C enums

// Processor topology
int64_t CPU_get_physical_cores(void);
int64_t CPU_get_logical_cores(void);
int64_t CPU_get_packages(void);
int64_t CPU_get_numa_nodes(void);


// Cache amount
int64_t CPU_get_l1_cache_amount(void);
int64_t CPU_get_l2_cache_amount(void);
int64_t CPU_get_l3_cache_amount(void);


// Cache capacity in bytes
int64_t CPU_get_l1_cache_capacity(void);
int64_t CPU_get_l2_cache_capacity(void);
int64_t CPU_get_l3_cache_capacity(void);

#endif