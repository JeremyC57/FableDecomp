// Concatenate two wide strings. The expanded copy and destruction paths share the original string owners.
// Leaf: ??H@YI?AVCWideString@@ABV0@0@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS24
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWIDESTRING_TOCHARSTRING_BODY
#define FABLE_RETAIL_CWIDESTRING_SPRINTF_ORIGINAL
#define FABLE_RETAIL_STLP_CHAR_TRAITS_LENGTH
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS32
#define FABLE_RETAIL_STLP_STRING_CSTR_CTOR_TAGGED

#define FABLE_RETAIL_WIDE_CONVERT_PASS33
#define FABLE_RETAIL_WIDE_APPEND_PASS33
#define FABLE_RETAIL_CWIDESTRING_COPYCTOR_INLINE
#define FABLE_RETAIL_CWIDESTRING_DTOR_INLINE
#define FABLE_RETAIL_WIDE_ALLOC_PASS33
#define FABLE_RETAIL_WIDE_COPY_PASS33
#include "fable_string.h"
#include "stlport/fable_string_bodies.h"

CWideString FABLE_FASTCALL operator+(const CWideString& left, const CWideString& right)
{
    CWideString sum(left);
    sum += right;
    return sum;
}
