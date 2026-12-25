// CAnimFilterOf2Groups::CAnimFilterOf2Groups(const CCharString& groupA, const CCharString& groupB)
// Leaf: ??0CAnimFilterOf2Groups@@QAE@ABVCCharString@@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0073E9D0, length 48 bytes.
// Callees: CCharString::CCharString() @ 0x0099E4B0 twice (the two group names at +4 and +8),
// then the out-of-line initialiser @ 0x0073E040 (SetCurrentGroupNames(groupA, groupB), two arguments re-pushed
// from the parameter slots). Vtable 0x01267578 is CAnimFilterOf2Groups (rtti-vtables.tsv;
// PDB size 20); the base CAnimFilterBase contributes only the vptr (its inline constructor's
// vtable store is dead and dropped). `ret 8`: two stack arguments. The manifest label
// (CAIStateGroup_CreatureUseCoverBase dtor) is propagated garbage.
// Class (account C, 2026-12-25): the constructor is inline in the class. Nothing in Fable.exe calls this copy; 0x0073FEA0 (tc_creature_mode_manager.obj) and
//   0x009380E0, 0x009381B0 (ai_state_group_uses_seat.obj) have it expanded in place. The shared engine/CAnimFilterOf2Groups.h holds the body.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#define FABLE_RETAIL_CANIMFILTEROF2GROUPS_INLINE_CTOR
#include "engine/CAnimFilterOf2Groups.h"
namespace {
void* ReferenceConstructor(const CCharString& groupA, const CCharString& groupB) { return new CAnimFilterOf2Groups(groupA, groupB); }   // the constructor is inline in the class: this makes the compiler write its copy
}
