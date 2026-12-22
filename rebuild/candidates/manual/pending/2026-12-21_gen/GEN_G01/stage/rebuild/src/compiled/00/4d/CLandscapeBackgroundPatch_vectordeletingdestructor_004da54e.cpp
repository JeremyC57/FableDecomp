#pragma optimize("s", on)
// Leaf: ?ScalarDeletingDestructor_004da54e@@YIPAXPAXHI@Z
// Name: ScalarDeletingDestructor_004da54e is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (ScalarDeletingDestructor) says what the body does. descriptive_names.tsv basis generated:link-only:dtor-shape; later evidence replaces it.
//   Deleting destructor; no reference found by gtable.py; class not determinable. It calls ~CBaseIntelligentPointer on this, as 40 other deleting destructors do: ??_G of that class and of its one-member wrappers compile alike.
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
class CBaseObject;
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
void* __fastcall ScalarDeletingDestructor_004da54e(void* self, int, unsigned int flags)
{
    ((CBaseIntelligentPointer*)(self))->CBaseIntelligentPointer::~CBaseIntelligentPointer();
    if (flags & 1)
        operator delete(self);
    return self;
}