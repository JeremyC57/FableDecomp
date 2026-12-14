// Leaf: ??0CWideStringData@@QAE@PBGJ@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS24
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWIDESTRING_TOCHARSTRING_BODY
#define FABLE_RETAIL_CWIDESTRING_SPRINTF_ORIGINAL
#define FABLE_RETAIL_STLP_CHAR_TRAITS_LENGTH
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS32
#define FABLE_RETAIL_STLP_STRING_CSTR_CTOR_TAGGED

#include "fable_string.h"
#include "stlport/fable_string_bodies.h"
#include <wchar.h>

namespace {
// Fidelity: scaffolding, not retail. Instantiate only the shared inline
// constructor. Both original wide-data constructors carry S_FRAMEPROC fInlSpec.
template<class T> struct DataConstruction {
    static T* FromText(const wchar_t* text,long n) { return new T(text,n); }
};
template struct DataConstruction<CWideStringData>;
}
