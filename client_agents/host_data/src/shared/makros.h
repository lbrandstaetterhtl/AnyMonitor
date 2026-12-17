#ifndef MAKROS_H
#define MAKROS_H

/*
--------- MAKROS ---------
Just some general makros to support all files
Mainly for practice tbh

*/

//Used to get and set the value of struct fields
#define GET_STRUCT_FIELD(obj, field) \
        ((obj).field)

#define GET_STRUCT_FIELD_PTR(obj, field) \
        ((obj)->field)


//Just returns size_t of a struct field
#define GET_STRUCT_FIELD_SIZE(obj, field) \
        (sizeof((obj).field))

#define GET_STRUCT_FIELD_SIZE_PTR(obj, field) \
        (sizeof((obj)->field))


#define REPLACE_VALUE(value, target, replacement) \
    (((value) == (target)) ? (replacement) : (value))


#define SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(obj, struct_type, field, type, default_value)  \
    (((obj)->header.length >= offsetof(struct_type, field) + sizeof((obj)->field))              \
        ? (type)((obj)->field)                                                                  \
        : (type)(default_value))

//Makro to get a value from 
#define SMBIOS_GET_FIELD_WITH_UNKNOWN(obj, struct_type, field, type, unknown_value)             \
    REPLACE_VALUE(                                              \
        SMBIOS_GET_STRUCT_FIELD_PTR_WITH_DEFAULT(               \
            (obj), struct_type, field, type, -2                 \
        ),                                                      \
        (unknown_value),                                        \
        -1                                                      \
    )


#define IS_BIT_SET(value, bit_shift) \
    (((value) & (UINT64_C(1) << (bit_shift))) != 0)

#define KEEP_LOW_BITS(value, amount) \
    ((value) & ((1ULL << (amount)) - 1ULL))




//Sets the specific field of an struct to a value casted to a specific type -> UNSAFE
#define SET_AND_CONVERT_STRUCT_FIELD_PTR(obj, field, type, value) \
        ((obj)->field = (type)(value))

#define SET_AND_CONVERT_STRUCT_FIELD(obj, field, type, value) \
        ((obj).field = (type)(value))



#endif