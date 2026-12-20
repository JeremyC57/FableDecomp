#pragma optimize("s",on)
// NUISystem::CActionParamState::`scalar deleting destructor'(unsigned int) -- the inline ~CActionParamState (it stores CActionParam's vftable)
// Leaf: ??_GCActionParamState@NUISystem@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0047CE87, oracle length 29 bytes (/Os form: `pop ecx` after operator delete).
// Identity: egod_carved_names (Ego_d), one PDB ??_GCActionParamState@NUISystem@@UAEPAXI@Z; RTTI .?AVCActionParamState@NUISystem@@ vftable 0x012366EC slot 0 = 0x0047CE87.
//   The body stores 0x0122F83C (??_7CActionParam@NUISystem@@6B@): the derived dtor has no work of its own, so VC7.1 drops the dead
//   CActionParamState vftable store (DEF50 q3/RETAIL_SCAN.txt). Both PDBs: ~CActionParamState user-declared `public virtual`.
// Was: a local `struct CActionParam` with the unscoped made-up self ??_GCActionParam@@UAEPAXI@Z (Q50-2 binding, DEF53).
#define FABLE_RETAIL_CACTIONPARAMSTATE
#define FABLE_RETAIL_CACTIONPARAMSTATE_INLINE_DTOR
#include "engine/NUISystem_CActionParamState.h"

// VC7.1 emits a class's vftable (and the deleting destructor it references) in a translation unit that constructs the object; this
// helper is that construction, nothing more.
// LF7 (link-first, LF7_MAKEONE_2): MakeOne is file-local (anonymous namespace). It was an external ?MakeOne@@YAPAXXZ that 204 (19 after LF5_MAKEONE_1) landed rows
//   defined strongly (group-1 collision, LNK2005); the object is unchanged but for that helper's name (objeq under the ?A0x rename).
namespace {
void* MakeOne()
{
    return new NUISystem::CActionParamState(0);
}
}
