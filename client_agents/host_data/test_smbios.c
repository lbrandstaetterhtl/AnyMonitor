#include <stdio.h>
#include <string.h>
#include <inttypes.h>

#include "src/hardware/smbios_api.h"

#define PRINT_NUM(obj, field) \
    printf("  " #field ": %" PRIdMAX "\n", (intmax_t)(obj).field)

#define PRINT_STR(obj, field) \
    printf("  " #field ": %s\n", \
           (obj).field ? (obj).field : "N/A")

static void print_help(const char* program)
{
    printf("Usage: %s [--detail default|detailed|full]\n", program);
    printf("Without arguments: default\n");
}

static void print_ram_info(const RAMInfo* ram)
{
    puts("[DEFAULT]");

    PRINT_NUM(ram->basic, installed_state);
    PRINT_NUM(ram->basic, capacity_bytes);
    PRINT_NUM(ram->basic, speed_mt);
    PRINT_NUM(ram->basic, configured_speed_mt);
    PRINT_STR(ram->basic, memory_type);
    PRINT_STR(ram->basic, device_locator);

    if (ram->has_detailed_info)
    {
        puts("[DETAILED]");

        PRINT_STR(ram->detailed, manufacturer);
        PRINT_STR(ram->detailed, serial_number);
        PRINT_STR(ram->detailed, asset_tag);
        PRINT_STR(ram->detailed, part_number);
        PRINT_STR(ram->detailed, bank_locator);
        PRINT_STR(ram->detailed, firmware_version);
        PRINT_STR(ram->detailed, form_factor);
        PRINT_NUM(ram->detailed, ranks);
        PRINT_NUM(ram->detailed, total_width_bits);
        PRINT_NUM(ram->detailed, data_width_bits);
        PRINT_NUM(ram->detailed, minimum_voltage_mv);
        PRINT_NUM(ram->detailed, maximum_voltage_mv);
        PRINT_NUM(ram->detailed, configured_voltage_mv);
    }

    if (ram->has_full_info)
    {
        puts("[FULL]");

        PRINT_NUM(ram->full, handle);
        PRINT_NUM(ram->full, physical_memory_array_handle);
        PRINT_NUM(ram->full, memory_error_information_handle);
        PRINT_NUM(ram->full, device_set);
        PRINT_NUM(ram->full, type_detail);
        PRINT_STR(ram->full, memory_technology);
        PRINT_NUM(ram->full, memory_operating_mode_capability);
        PRINT_NUM(ram->full, non_volatile_size_bytes);
        PRINT_NUM(ram->full, volatile_size_bytes);
        PRINT_NUM(ram->full, cache_size_bytes);
        PRINT_NUM(ram->full, logical_size_bytes);
        PRINT_NUM(ram->full, module_manufacturer_id);
        PRINT_NUM(ram->full, module_product_id);
        PRINT_NUM(ram->full, memory_subsystem_controller_manufacturer_id);
        PRINT_NUM(ram->full, memory_subsystem_controller_product_id);
        PRINT_NUM(ram->full, pmic0_manufacturer_id);
        PRINT_NUM(ram->full, pmic0_revision_number);
        PRINT_NUM(ram->full, rcd_manufacturer_id);
        PRINT_NUM(ram->full, rcd_revision_number);
    }
}

int main(int argc, char** argv)
{
    SMBiosDataDetailLevel detail = SMBIOS_DATA_DETAIL_DEFAULT;

    if (argc == 2 &&
        (strcmp(argv[1], "--help") == 0 || strcmp(argv[1], "-h") == 0))
    {
        print_help(argv[0]);
        return 0;
    }

    if (argc != 1)
    {
        if (argc != 3 || strcmp(argv[1], "--detail") != 0)
        {
            print_help(argv[0]);
            return 1;
        }

        if (strcmp(argv[2], "default") == 0)
            detail = SMBIOS_DATA_DETAIL_DEFAULT;
        else if (strcmp(argv[2], "detailed") == 0)
            detail = SMBIOS_DATA_DETAIL_DETAILED;
        else if (strcmp(argv[2], "full") == 0)
            detail = SMBIOS_DATA_DETAIL_FULL;
        else
        {
            fprintf(stderr, "Invalid detail level: %s\n", argv[2]);
            print_help(argv[0]);
            return 1;
        }
    }

    SMBiosParsedData* data = NULL;

    SMBiosApiResult result = SMBIOS_get_parsed_data(&data, detail);

    if (result != SMBIOS_API_SUCCESS)
    {
        fprintf(stderr, "SMBIOS error: %d\n", (int)result);
        return 1;
    }

    printf("RAM structures: %zu\n", data->ram_count);

    for (size_t i = 0; i < data->ram_count; i++)
    {
        printf("\n=== RAM SLOT %zu ===\n", i + 1);
        print_ram_info(&data->ram_infos[i]);
    }

    SMBIOS_destroy_parsed_data(data);
    return 0;
}
