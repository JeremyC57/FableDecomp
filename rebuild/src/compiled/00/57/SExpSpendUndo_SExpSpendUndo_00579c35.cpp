// SExpSpendUndo::SExpSpendUndo(const SExpSpendUndo& other) -- copy constructor of the experience-spend undo record: copies the four undo lists, then the level count, the running totals and the pending amounts
// Leaf: ??0SExpSpendUndo@@QAE@ABU0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00579C35, 111 bytes, __fastcall, `ret 4`; Ego_r.pdb ??0SExpSpendUndo@@QAE@ABU0@@Z.
// Pragma: #pragma optimize("s", on) -- size TU (unaligned entry), the CTCInventoryExperience module.
// Callees: STLport list<long>::list(const list&) 0x00579A1C (four times, members in order).
// Shape: the memberwise copy (what the implicit copy constructor generates), emitted out of line as a COMDAT;
//   the ten longs are copied one by one through eax.
// Layout: as SExpSpendUndo::SaveBefore 0x0056E93D (Ego_r.pdb names, 4-byte STLport lists).
// The class comes from its shared header; the constructor is the compiler-generated one (Ego_r.pdb and FableWin.pdb flag it so).
#pragma optimize("s", on)
#define FABLE_RETAIL_COMPONENT_LIST_COPY_RANGE_PASS33
#define FABLE_RETAIL_SEXPSPENDUNDO_ONLY
#include "engine/CTCInventoryExperience.h"

namespace {
// Inline-budget: scaffolding, not retail: makes this object emit the constructor above as the pick-any copy its callers have. Internal to this TU; never called.
void* ReferenceCopyConstructor(const SExpSpendUndo& other)
{
#pragma inline_depth(0)
    void* copy = new SExpSpendUndo(other);
#pragma inline_depth()
    return copy;
}
}
