// __fastcall this=ecx, flags=stack. base /O2 /Oy (no pragma). family len30 x22 (template 00412b00)
// Leaf: ?ScalarDeletingDestructor_0071ea90@T@@QAEPAXI@Z
// Name: ScalarDeletingDestructor_0071ea90 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (ScalarDeletingDestructor) says what the body does. descriptive_names.tsv basis generated:link-only:dtor-shape; later evidence replaces it.
//   Deleting destructor; no reference found by gtable.py; class not determinable. It calls ~CCharString on this, as 26 other deleting destructors do: ??_G of that class and of its one-member wrappers compile alike.
//   The class token T is a pre-existing stand-in, kept because renaming it would move other symbols.
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
struct T { CCharString m_string; void* ScalarDeletingDestructor_0071ea90(unsigned flags); };
void __cdecl operator delete(void* p);
void* T::ScalarDeletingDestructor_0071ea90(unsigned flags) {
    m_string.~CCharString();
    if (flags & 1) ::operator delete(this);
    return this;
}
