// Leaf: ??4CWideString@@QAEABV0@ABV0@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS24
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWIDESTRING_TOCHARSTRING_BODY
#define FABLE_RETAIL_CWIDESTRING_SPRINTF_ORIGINAL
#define FABLE_RETAIL_STLP_CHAR_TRAITS_LENGTH
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS32
#define FABLE_RETAIL_STLP_STRING_CSTR_CTOR_TAGGED



#define FABLE_RETAIL_WIDE_ASSIGN_PASS33
#include "fable_string.h"
#include "stlport/fable_string_bodies.h"
#include <wchar.h>


#include <new>
namespace {
// Fidelity: scaffolding, not retail. Emit the shared special member in its owner.
#pragma inline_depth(0)
template<class T> struct WideOwnerReference { static const CWideString& AssignWideString(CWideString& dst,const CWideString& src) { return dst=src; } };
template struct WideOwnerReference<CWideString>;
#pragma inline_depth()
}
