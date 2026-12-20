#pragma optimize("s",on)
// NUISystem::CActionParamSLONG::`scalar deleting destructor'(unsigned int) -- the inline ~CActionParamSLONG (it stores CActionParam's vftable)
// Leaf: ??_GCActionParamSLONG@NUISystem@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0047CEBD, oracle length 29 bytes (/Os form: `pop ecx` after operator delete).
// Identity: FableWin.pdb, one PDB ??_GCActionParamSLONG@NUISystem@@UAEPAXI@Z; RTTI .?AVCActionParamSLONG@NUISystem@@ vftable 0x012366F4 slot 0 = 0x0047CEBD.
//   The body stores 0x0122F83C (??_7CActionParam@NUISystem@@6B@): the derived dtor has no work of its own, so VC7.1 drops the dead
//   CActionParamSLONG vftable store (DEF50 q3/RETAIL_SCAN.txt). Both PDBs: ~CActionParamSLONG user-declared `public virtual`.
// Was: a local `struct CActionParam` with the unscoped made-up self ??_GCActionParam@@UAEPAXI@Z (Q50-2 binding, DEF53).
#define FABLE_RETAIL_CACTIONPARAMSLONG
#define FABLE_RETAIL_CACTIONPARAMSLONG_INLINE_DTOR_PASS27
#include "engine/NUISystem_CActionParamSLONG.h"

// VC7.1 emits a class's vftable (and the deleting destructor it references) in a translation unit that constructs the object; this
// helper is that construction, nothing more.
// LF7 (link-first, LF7_MAKEONE_2): MakeOne is file-local (anonymous namespace). It was an external ?MakeOne@@YAPAXXZ that 204 (19 after LF5_MAKEONE_1) landed rows
//   defined strongly (group-1 collision, LNK2005); the object is unchanged but for that helper's name (objeq under the ?A0x rename).
namespace {
void* MakeOne()
{
    return new NUISystem::CActionParamSLONG(0);
}
}
