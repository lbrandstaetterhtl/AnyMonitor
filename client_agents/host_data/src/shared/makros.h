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


//Sets the specific field of an struct to a value casted to a specific type -> UNSAFE
#define SET_AND_CONVERT_STRUCT_FIELD_PTR(obj, field, type, value) \
        ((obj)->field = (type)(value))

#define SET_AND_CONVERT_STRUCT_FIELD(obj, field, type, value) \
        ((obj).field = (type)(value))



#endif