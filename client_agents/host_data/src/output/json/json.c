#include "json.h"
#include <malloc.h>


//Opens a destination file, allocates memory in heap for the writer and starts the json file with {
JSONWriter* JSON_create(const char* json_file, size_t index_depth)
{
    if (json_file == NULL || *json_file == '\0')
        return NULL;

    FILE* f = fopen(json_file, "w");
    if (f == NULL)
        return NULL;

    JSONWriter* writer = malloc(sizeof(JSONWriter));
    if (writer == NULL)
    {
        fclose(f);
        return NULL;
    }

    writer->index_depth = index_depth;
    writer->cur_depth = 1;
    writer->json_file = f;
    writer->first_element = true;

    fputs("{\n", f);

    return writer;

}

//Destroys json writer, finishes the file with }, closes the file and destroys the pointer
void JSON_finish_and_destroy(JSONWriter* writer)
{
    if (writer == NULL)
        return;

    fputs("\n}\n", writer->json_file);
    fclose(writer->json_file);
    free(writer);

}





void JSON_write_escaped_string(JSONWriter* writer, const char* string)
{
    FILE* f = writer->json_file;

    if (string == NULL)
    {
        fputs("null", f);
        return;
    }

    fputc('"', f);
    while (*string != '\0')
    {
        unsigned char c = (unsigned char)*string;
        switch (c)
        {
            case '"':
                fputs("\\\"", f);
                break;

            case '\\':
                fputs("\\\\", f);
                break;

            case '\n':
                fputs("\\n", f);
                break;

            case '\r':
                fputs("\\r", f);
                break;

            case '\t':
                fputs("\\t", f);
                break;

            case '\b':
                fputs("\\b", f);
                break;

            case '\f':
                fputs("\\f", f);
                break;

            default:
                if (c < 0x20)
                    fprintf(f, "\\u%04x", (unsigned int)c);
                else
                    fputc(c, f);

                break;
        }

        string++;
    }

    fputc('"', f);
}


void JSON_write_escaped_keyword(JSONWriter* writer, const char* keyword)
{
    JSON_write_escaped_string(writer, keyword);
    fputs(": ", writer->json_file);
}



void JSON_begin_dictionary(JSONWriter* writer, const char* keyword)
{
    JSON_PREPARE_ELEMENT(writer);

    if (keyword != NULL)
        JSON_write_escaped_keyword(writer, keyword);

    fputs("{\n", writer->json_file);

    writer->cur_depth++;
    writer->first_element = true;
}

void JSON_end_dictionary(JSONWriter* writer)
{
    writer->cur_depth--;

    fputs("\n", writer->json_file);
    JSON_ADD_BLANK_SPACE(writer);
    fputs("}", writer->json_file);

    writer->first_element = false;
}



void JSON_begin_list(JSONWriter* writer, const char* keyword)
{
    JSON_PREPARE_ELEMENT(writer);

    if (keyword != NULL)
        JSON_write_escaped_keyword(writer, keyword);

    fputs("[\n", writer->json_file);

    writer->cur_depth++;
    writer->first_element = true;
}


void JSON_end_list(JSONWriter* writer)
{
    writer->cur_depth--;
    fputs("\n", writer->json_file);
    JSON_ADD_BLANK_SPACE(writer);
    fputs("]", writer->json_file);

    writer->first_element = false;
}