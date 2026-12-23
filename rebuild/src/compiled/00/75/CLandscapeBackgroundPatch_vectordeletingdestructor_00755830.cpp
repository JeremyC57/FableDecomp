// __fastcall this=ecx, flags=stack. base /O2 /Oy (no pragma). family len30 x22 (template 00412b00)
// Leaf: ?ScalarDeletingDestructor_00755830@T@@QAEPAXI@Z
// Name: ScalarDeletingDestructor_00755830 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (ScalarDeletingDestructor) says what the body does. descriptive_names.tsv basis generated:link-only:dtor-shape; later evidence replaces it.
//   Weak hint (unproven, not a witness; owner 2026-12-21 "Yes to both": it no longer blocks a created name): Ego_r.pdb object order (pos match, size equal: False) puts ??0CTCHeroRememberCrimes@@QAE@AAVCThing@@@Z at this position, tc_hero_remember_crimes.obj[007555e0..00755a30 gap4].
//   Deleting destructor; no reference found by gtable.py; class not determinable. It calls ~CCharString on this, as 26 other deleting destructors do: ??_G of that class and of its one-member wrappers compile alike.
//   The class token T is a pre-existing stand-in, kept because renaming it would move other symbols.
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
struct T { CCharString m_string; void* ScalarDeletingDestructor_00755830(unsigned flags); };
void __cdecl operator delete(void* p);
void* T::ScalarDeletingDestructor_00755830(unsigned flags) {
    m_string.~CCharString();
    if (flags & 1) ::operator delete(this);
    return this;
}
