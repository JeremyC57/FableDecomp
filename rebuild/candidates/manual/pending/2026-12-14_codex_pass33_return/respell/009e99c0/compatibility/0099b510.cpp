// Leaf: ??1CWideString@@QAE@XZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_STLP_STRING_CSTR_CTOR_TAGGED
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS32
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS24
#define FABLE_RETAIL_STLP_CHAR_TRAITS_LENGTH
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWIDESTRING_SPRINTF_ORIGINAL
#define FABLE_RETAIL_CWIDESTRING_COPYCTOR_INLINE
#define FABLE_RETAIL_CWIDESTRING_DTOR_INLINE
#define FABLE_RETAIL_CWIDESTRING_ADDCHAR
#define FABLE_RETAIL_CWIDESTRING_MAKEOWNCOPYOFDATA
#define FABLE_RETAIL_CWIDESTRING_TOCHARSTRING_BODY
#define FABLE_RETAIL_CWIDESTRINGDATA_CTOR_TEXT
#define FABLE_RETAIL_CWIDESTRINGDATA_APPEND_CHAR
#include <wchar.h>
#include "fable_string.h"
#include "stlport/fable_string_bodies.h"


// Fidelity: separate compilation of the destructor expanded by original wide-string callers.
namespace {
template<class T> struct WideLifetime {
    static void Destroy(T& value) { value.CWideString::~CWideString(); }
};
template struct WideLifetime<CWideString>;
}
