#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#pragma optimize("s",on)
// Leaf: ?ScalarDeletingDestructor_00578cb2@T@@QAEPAXI@Z
// Name: ScalarDeletingDestructor_00578cb2 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (ScalarDeletingDestructor) says what the body does. descriptive_names.tsv basis generated:link-only:dtor-shape; later evidence replaces it.
//   Deleting destructor; no reference found by gtable.py; class not determinable. It calls ~CCharString on this, as 26 other deleting destructors do: ??_G of that class and of its one-member wrappers compile alike.
//   The class token T is a pre-existing stand-in, kept because renaming it would move other symbols.
// vector deleting destructor whose deallocator is the engine free helper (0x00bfe9bc),
// cleaned with `pop ecx` (size peephole). __fastcall this=ecx, flags=stack (ret 4).
struct T { CCharString m_string; void* ScalarDeletingDestructor_00578cb2(unsigned flags); };
void operator delete(void*);
void* T::ScalarDeletingDestructor_00578cb2(unsigned flags) {
    m_string.CCharString::~CCharString();   // named with its class: the plain call would make the compiler emit a deleting destructor here
    if (flags & 1) operator delete(this);
    return this;
}
