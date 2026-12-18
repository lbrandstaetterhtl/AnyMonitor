#ifndef JSON_H
#define JSON_H

#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <inttypes.h>


typedef struct
{
    FILE* json_file;

    size_t cur_depth;
    size_t index_depth;

    bool first_element;

} JSONWriter;

JSONWriter* JSON_create(const char* json_file, size_t index_depth);
void JSON_finish_and_destroy(JSONWriter* writer);

void JSON_write_escaped_string(JSONWriter* writer, const char* string);
void JSON_write_escaped_keyword(JSONWriter* writer, const char* keyword);

#define JSON_ADD_BLANK_SPACE(writer) \
    fprintf((writer)->json_file, \
        "%*s", \
        (int)((writer)->index_depth * (writer)->cur_depth), \
        "")


#define JSON_ADD_COMMA_NEWLINE(writer) \
    fputs(",\n", (writer)->json_file)


#define JSON_PREPARE_ELEMENT(writer) \
    do { \
        if (!(writer)->first_element) \
            JSON_ADD_COMMA_NEWLINE(writer); \
        JSON_ADD_BLANK_SPACE(writer); \
        (writer)->first_element = false; \
    } while (0)


//####BASIC KEYWORD VALUE MAKROS

#define JSON_ADD_KEYWORD_NULL(writer, keyword) \
    do { \
        JSON_PREPARE_ELEMENT(writer); \
        JSON_write_escaped_keyword((writer),(keyword));  \
        fprintf((writer)->json_file, "null"); \
    } while (0)


#define JSON_ADD_KEYWORD_BOOL(writer, keyword, value) \
    do { \
        JSON_PREPARE_ELEMENT(writer); \
        JSON_write_escaped_keyword((writer), (keyword));  \
        fprintf((writer)->json_file, "%s", (value) ? "true" : "false");  \
    } while (0)


#define JSON_ADD_KEYWORD_STRING(writer, keyword, string) \
    do { \
        JSON_PREPARE_ELEMENT(writer); \
        JSON_write_escaped_keyword((writer), (keyword)); \
        JSON_write_escaped_string((writer), (string)); \
    } while (0)

#define JSON_ADD_KEYWORD_INT(writer, keyword, integer) \
    do { \
        JSON_PREPARE_ELEMENT(writer); \
        JSON_write_escaped_keyword((writer), (keyword));   \
        fprintf((writer)->json_file, \
            "%" PRIdMAX, \
            (intmax_t)(integer)); \
    } while (0)

#define JSON_ADD_KEYWORD_UINT(writer, keyword, integer) \
    do { \
        JSON_PREPARE_ELEMENT(writer); \
        JSON_write_escaped_keyword((writer), (keyword));   \
        fprintf((writer)->json_file, \
            "%" PRIuMAX, \
            (uintmax_t)(integer)); \
    } while (0)

//####ADDING VALUES WITHOUT KEYWORD

#define JSON_ADD_STRING(writer, string) \
    do { \
        JSON_PREPARE_ELEMENT(writer); \
        JSON_write_escaped_string((writer), (string)); \
    } while (0)


#define JSON_ADD_BOOL(writer, value) \
    do { \
        JSON_PREPARE_ELEMENT(writer); \
        fputs((value) ? "true" : "false", \
            (writer)->json_file); \
    } while (0)


#define JSON_ADD_INT(writer, integer) \
    do { \
        JSON_PREPARE_ELEMENT(writer); \
        fprintf((writer)->json_file, \
            "%" PRIdMAX, (intmax_t)(integer)); \
    } while (0)


#define JSON_ADD_UINT(writer, integer) \
    do { \
        JSON_PREPARE_ELEMENT(writer); \
        fprintf((writer)->json_file, \
            "%" PRIuMAX, (uintmax_t)(integer)); \
    } while (0)


#define JSON_ADD_NULL(writer) \
    do { \
        JSON_PREPARE_ELEMENT(writer); \
        fputs("null", (writer)->json_file); \
    } while (0)




void JSON_begin_dictionary(JSONWriter* writer, const char* keyword);
void JSON_begin_list(JSONWriter* writer, const char* keyword);
void JSON_end_dictionary(JSONWriter* writer);
void JSON_end_list(JSONWriter* writer);

//DEPTH CHANGING STRUCTS

#define JSON_ADD_KEYWORD_DICTIONARY(writer, keyword, ...) \
    do { \
        JSON_begin_dictionary((writer), (keyword)); \
        __VA_ARGS__ \
        JSON_end_dictionary(writer); \
    } while (0)

#define JSON_ADD_DICTIONARY(writer, ...) \
    do { \
        JSON_begin_dictionary((writer), NULL); \
        __VA_ARGS__ \
        JSON_end_dictionary(writer); \
    } while (0)




#define JSON_ADD_KEYWORD_LIST(writer, keyword, ...) \
    do {    \
        JSON_begin_list((writer), (keyword)); \
        __VA_ARGS__ \
        JSON_end_list(writer);  \
    } while (0)



#define JSON_ADD_LIST(writer, ...) \
    do { \
        JSON_begin_list((writer), NULL); \
        __VA_ARGS__ \
        JSON_end_list(writer); \
    } while (0)

#endif