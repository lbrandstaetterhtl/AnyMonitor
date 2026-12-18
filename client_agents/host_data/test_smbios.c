#include <stdio.h>
#include <string.h>
#include "include/host_data.h"

static void print_help(const char* program)
{
    printf("Usage: %s [--detail default|detailed|full] [-o|-output|--output PATH]\n", program);
    puts("Defaults: detail=default, output=hardware.json (current directory)");
}

int main(int argc, char** argv)
{
    SMBiosDataDetailLevel detail = SMBIOS_DATA_DETAIL_DEFAULT;
    const char* output = "hardware.json";

    for (int i = 1; i < argc; ++i)
    {
        const char* arg = argv[i];
        if (strcmp(arg, "--help") == 0 || strcmp(arg, "-h") == 0)
        {
            print_help(argv[0]);
            return 0;
        }
        if (strcmp(arg, "--detail") == 0 || strcmp(arg, "-detail") == 0)
        {
            if (++i >= argc) goto missing_value;
            if (strcmp(argv[i], "default") == 0)
                detail = SMBIOS_DATA_DETAIL_DEFAULT;
            else if (strcmp(argv[i], "detailed") == 0)
                detail = SMBIOS_DATA_DETAIL_DETAILED;
            else if (strcmp(argv[i], "full") == 0)
                detail = SMBIOS_DATA_DETAIL_FULL;
            else
            {
                fprintf(stderr, "Invalid detail level: %s\n", argv[i]);
                return 1;
            }
        }
        else if (strcmp(arg, "-o") == 0 || strcmp(arg, "-output") == 0 ||
                 strcmp(arg, "--output") == 0)
        {
            if (++i >= argc || !argv[i][0] || argv[i][0] == '-') goto missing_value;
            output = argv[i];
        }
        else
        {
            fprintf(stderr, "Unknown argument: %s\n", arg);
            print_help(argv[0]);
            return 1;
        }
        continue;

missing_value:
        fprintf(stderr, "Missing value for %s\n", arg);
        return 1;
    }

    SMBiosApiResult result = SMBIOS_JSON_get_parsed_data_and_convert_export_to_json(output, detail);
    if (result != SMBIOS_API_SUCCESS)
    {
        fprintf(stderr, "SMBIOS export failed (error %d): %s\n", (int)result, output);
        return (int)result;
    }
    return 0;
}
