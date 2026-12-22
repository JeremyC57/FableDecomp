// CTBaseSingleton<CSkeletalMorphResourceManager>::`scalar deleting destructor'(unsigned int flags) -- the inline empty destructor (restores the class's
//   vtable), then operator delete when bit 0 of flags is set; returns this
// Leaf: ??_G?$CTBaseSingleton@VCSkeletalMorphResourceManager@@@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004A7D00, 31 bytes, thiscall `ret 4`; slot 0 of ??_7?$CTBaseSingleton@VCSkeletalMorphResourceManager@@@@6B@ 0x01238C50
//   (its RTTI type name is .?AV?$CTBaseSingleton@VCSkeletalMorphResourceManager@@@@).
// Name: FableWin.pdb ??_G?$CTBaseSingleton@VCSkeletalMorphResourceManager@@@@UAEPAXI@Z (0x01B56390); Ego_r.pdb lists the ??_E alias (0x004B1E70).
//   Callee: operator delete 0x00BFE9BC.
// Respell (link-first, LINK_OWN_NAMES): was ??_GCTBaseSingleton@@UAEPAXI@Z, a deleting destructor of a row-local non-template
//   `struct CTBaseSingleton` that four rows shared. Same form as the landed row 0x009C5B60 (CTBaseSingleton<CFileInstaller>).
#define FABLE_RETAIL_CTBASESINGLETON_INLINE_DTOR_PASS32
#include <new>
#include "engine/CTBaseSingleton.h"
class CSkeletalMorphResourceManager;

namespace {
// Fidelity: scaffolding, not retail: a TU-internal class whose implicit constructor runs the singleton base's inline protected constructor
// (its vtable store), so this object emits ??_7?$CTBaseSingleton@VCSkeletalMorphResourceManager@@@@6B@ and with it this deleting destructor as pick-any
// COMDATs (GOTCHAS nf86 / nf88; retail's 0x004A7D00 is that copy). Internal to this TU; never called.
struct __declspec(novtable) ProbeCSkeletalMorphResourceManagerSingleton : CTBaseSingleton<CSkeletalMorphResourceManager> {
};
void ReferenceCSkeletalMorphResourceManagerSingletonVtable(void* where)
{
    new (where) ProbeCSkeletalMorphResourceManagerSingleton;
}
}
