#pragma optimize("s",on)
// NUISystem::CActionParam::`scalar deleting destructor'(unsigned int) -- the inline ~CActionParam: its vftable, free when bit 0 is set
// Leaf: ??_GCActionParam@NUISystem@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0041C88F, oracle length 29 bytes (/Os form: `pop ecx` after operator delete).
// Identity: Ego_d (egod_carved_names, one PDB name set) ??_GCActionParam@NUISystem@@UAEPAXI@Z; RTTI .?AVCActionParam@NUISystem@@
//   vftable 0x0122F83C slot 0 = 0x0041C88F. The body stores 0x0122F83C (??_7CActionParam@NUISystem@@6B@) and frees through operator delete
//   0x00BFE9BC. ~CActionParam user-declared `public virtual` (FableWin.pdb ??1CActionParam@NUISystem@@UAE@XZ), inline in the shared header.
// Was: a local `struct CActionParam` with the unscoped made-up self ??_GCActionParam@@UAEPAXI@Z (Q50-2 base binding, DEF54).
#include "engine/NUISystem_CComponent.h"

// VC7.1 emits a class's vftable (and the deleting destructor it references) in a translation unit that constructs the object; this
// helper is that construction, nothing more.
// LF7 (link-first, LF7_MAKEONE_2): MakeOne is file-local (anonymous namespace). It was an external ?MakeOne@@YAPAXXZ that 204 (19 after LF5_MAKEONE_1) landed rows
//   defined strongly (group-1 collision, LNK2005); the object is unchanged but for that helper's name (objeq under the ?A0x rename).
namespace {
void* MakeOne()
{
    return new NUISystem::CActionParam;
}
}
