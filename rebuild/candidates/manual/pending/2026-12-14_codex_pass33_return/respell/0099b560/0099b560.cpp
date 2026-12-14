// Leaf: ?MakeOwnCopyOfData@CWideString@@IAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS24
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWIDESTRING_TOCHARSTRING_BODY
#define FABLE_RETAIL_CWIDESTRING_SPRINTF_ORIGINAL
#define FABLE_RETAIL_STLP_CHAR_TRAITS_LENGTH
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS32
#define FABLE_RETAIL_STLP_STRING_CSTR_CTOR_TAGGED

#define FABLE_RETAIL_WIDE_ALLOC_PASS33
#define FABLE_RETAIL_WIDE_COPY_PASS33
#include "fable_string.h"
#include "stlport/fable_string_bodies.h"
#include <wchar.h>

// Fidelity: scaffolding, not retail. Instantiate the shared member
// without adding a second external owner.
namespace {
template<class T> struct WideMember : T {
    static void Reference() { (void)&WideMember::MakeOwnCopyOfData; }
};
template struct WideMember<CWideString>;
}
