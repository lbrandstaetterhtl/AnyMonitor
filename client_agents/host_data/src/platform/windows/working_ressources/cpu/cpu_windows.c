#include <windows.h>
#include <malloc.h>

#include "cpu_windows.h"




struct _CPUCache
{
    size_t cache_capacity;
    size_t cache_amount;
};

typedef struct _CPUCache CPUCache;

struct _CPUInformations
{
    size_t cores;
    size_t logical_cores;

    size_t processor_packages;

    size_t NUMA_nodes;


    CPUCache l1_cache;
    CPUCache l2_cache;
    CPUCache l3_cache;


};

typedef struct _CPUInformations CPUInformations;


static CPUInformations cpu_info = {0};
static BOOL initialized = FALSE;



// Helper function to count set bits in the processor mask. 
//Copied from Microsoft documentation https://learn.microsoft.com/en-us/windows/win32/api/sysinfoapi/nf-sysinfoapi-getlogicalprocessorinformation
static WORD CountSetBits(ULONG_PTR bitMask)
{
    DWORD LSHIFT = sizeof(ULONG_PTR)*8 - 1;
    DWORD bitSetCount = 0;
    ULONG_PTR bitTest = (ULONG_PTR)1 << LSHIFT;    
    DWORD i;
    
    for (i = 0; i <= LSHIFT; ++i)
    {
        bitSetCount += ((bitMask & bitTest)?1:0);
        bitTest/=2;
    }

    return bitSetCount;
}



static SYSTEM_LOGICAL_PROCESSOR_INFORMATION* _CPU_create_logical_processor_buffer(DWORD* buffer_size)
{
    SYSTEM_LOGICAL_PROCESSOR_INFORMATION* system_info_buffer = NULL;
    BOOL creating_buffer = TRUE;

    while(creating_buffer)
    {
        if (!GetLogicalProcessorInformation(system_info_buffer, buffer_size))
        {
            DWORD last_error = GetLastError();
            
            if (last_error == ERROR_INSUFFICIENT_BUFFER)
            {
                free(system_info_buffer);

                system_info_buffer = malloc(*buffer_size);
                if (system_info_buffer == NULL)
                    goto error;
            }
            else
                goto error;


        }
        else
            creating_buffer = FALSE;
    }

    return system_info_buffer;

    error:
        free(system_info_buffer);
        return NULL;
}


static CPUInformations _CPU_extract_cpu_informations(SYSTEM_LOGICAL_PROCESSOR_INFORMATION* info_buffer, DWORD buffer_size)
{
    size_t byte_offset = 0;
    CPUInformations cpu_infos = {0};


    while (byte_offset + sizeof(SYSTEM_LOGICAL_PROCESSOR_INFORMATION) <= buffer_size)
    {
        switch (info_buffer->Relationship)
        {

            case RelationNumaNode:
                cpu_infos.NUMA_nodes++;
                break;

            case RelationProcessorCore:
            {
                cpu_infos.cores++;
                cpu_infos.logical_cores += CountSetBits(info_buffer->ProcessorMask);
                break;
            }
                


            case RelationCache:
            {
                CACHE_DESCRIPTOR cache = info_buffer->Cache;
                if (cache.Level == 1)
                {
                    cpu_infos.l1_cache.cache_amount++;
                    cpu_infos.l1_cache.cache_capacity += cache.Size;
                }
        
                else if(cache.Level == 2)
                {
                    cpu_infos.l2_cache.cache_amount++;
                    cpu_infos.l2_cache.cache_capacity += cache.Size;
                }
                else if (cache.Level == 3)
                {
                    cpu_infos.l3_cache.cache_amount++;
                    cpu_infos.l3_cache.cache_capacity += cache.Size;
                }
                break;
            }

            case RelationProcessorPackage:
                cpu_infos.processor_packages++;
                break;
            
            default:
                break;
        }

    //Going to the next thing
        byte_offset += sizeof(SYSTEM_LOGICAL_PROCESSOR_INFORMATION);
        info_buffer++;


    }
    return cpu_infos;
}


int64_t CPU_get(CPUValue value)
{

    if (initialized)
        goto return_values;
    DWORD buffer_size = 0;
//Buffer size gets changed by buffer creation function. Malloc gets used for buffer and needs to freed seperatly
    SYSTEM_LOGICAL_PROCESSOR_INFORMATION* info = _CPU_create_logical_processor_buffer(&buffer_size);
    if (!info)
        return -1;

    cpu_info = _CPU_extract_cpu_informations(info, buffer_size);
    free(info);
    initialized = TRUE;

    return_values:
        switch (value)
        {
        case CPU_PACKAGES:
            return cpu_info.processor_packages;

        case CPU_NUMA_NODES:
            return cpu_info.NUMA_nodes;


        case CPU_PHYSICAL_CORES:
            return cpu_info.cores;
        case CPU_LOGICAL_CORES:
            return cpu_info.logical_cores;


        case CPU_CACHE_L1_AMOUNT:
            return cpu_info.l1_cache.cache_amount;
        case CPU_CACHE_L2_AMOUNT:
            return cpu_info.l2_cache.cache_amount;
        case CPU_CACHE_L3_AMOUNT:
            return cpu_info.l3_cache.cache_amount;
        
        case CPU_CACHE_L1_CAPACITY:
            return cpu_info.l1_cache.cache_capacity;
        case CPU_CACHE_L2_CAPACITY:
            return cpu_info.l2_cache.cache_capacity;
        case CPU_CACHE_L3_CAPACITY:
            return cpu_info.l3_cache.cache_capacity;
        

        default:
            return -2;
        }
    
    
}




static uint64_t _CPU_FILETIME_to_uint64(FILETIME time)
{
    return ((uint64_t)time.dwHighDateTime << 32 | (uint64_t)time.dwLowDateTime);
}



float CPU_get_usage(void)
{
    static uint64_t last_idle = 0;
    static uint64_t last_kernel = 0;
    static uint64_t last_user = 0;
    static int initialized = 0;

    FILETIME file_idle;
    FILETIME file_kernel;
    FILETIME file_user;

    if (!GetSystemTimes(
        &file_idle,
        &file_kernel,
        &file_user
    ))
        return -1.0f;

    uint64_t idle = _CPU_FILETIME_to_uint64(file_idle);
    uint64_t kernel = _CPU_FILETIME_to_uint64(file_kernel);
    uint64_t user = _CPU_FILETIME_to_uint64(file_user);

    if (!initialized)
    {
        last_idle = idle;
        last_kernel = kernel;
        last_user = user;
        initialized = 1;

        return -2.0f;
    }

    uint64_t delta_idle = idle - last_idle;
    uint64_t delta_kernel = kernel - last_kernel;
    uint64_t delta_user = user - last_user;

    uint64_t delta_total = delta_kernel + delta_user;

    last_idle = idle;
    last_kernel = kernel;
    last_user = user;

    if (delta_total == 0)
        return -3.0f;

    return (float)(100.0 * (
        1.0 - (double)delta_idle / (double)delta_total
    ));
}




//For foreign programing languages friendliness which might not be able to use C enums

int64_t CPU_get_physical_cores(void)
{
    return CPU_get(CPU_PHYSICAL_CORES);
}

int64_t CPU_get_logical_cores(void)
{
    return CPU_get(CPU_LOGICAL_CORES);
}

int64_t CPU_get_packages(void)
{
    return CPU_get(CPU_PACKAGES);
}

int64_t CPU_get_numa_nodes(void)
{
    return CPU_get(CPU_NUMA_NODES);
}


// Cache amount

int64_t CPU_get_l1_cache_amount(void)
{
    return CPU_get(CPU_CACHE_L1_AMOUNT);
}

int64_t CPU_get_l2_cache_amount(void)
{
    return CPU_get(CPU_CACHE_L2_AMOUNT);
}

int64_t CPU_get_l3_cache_amount(void)
{
    return CPU_get(CPU_CACHE_L3_AMOUNT);
}


// Cache capacity

int64_t CPU_get_l1_cache_capacity(void)
{
    return CPU_get(CPU_CACHE_L1_CAPACITY);
}

int64_t CPU_get_l2_cache_capacity(void)
{
    return CPU_get(CPU_CACHE_L2_CAPACITY);
}

int64_t CPU_get_l3_cache_capacity(void)
{
    return CPU_get(CPU_CACHE_L3_CAPACITY);
}