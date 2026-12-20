#pragma optimize("s",on)
// NUISystem::CActionParamEBOOL::`scalar deleting destructor'(unsigned int) -- the inline ~CActionParamEBOOL (it stores CActionParam's vftable)
// Leaf: ??_GCActionParamEBOOL@NUISystem@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0047CEF3, oracle length 29 bytes (/Os form: `pop ecx` after operator delete).
// Identity: FableWin.pdb ??_GCActionParamEBOOL@NUISystem@@UAEPAXI@Z (one PDB name set); slot 0 of ??_7CActionParamEBOOL@NUISystem@@6B@
//   (vtgate2, F49-2). The body stores 0x0122F83C (??_7CActionParam@NUISystem@@6B@): the derived dtor has no work of its own, so VC7.1 drops
//   the dead CActionParamEBOOL vftable store (DEF50 q3/RETAIL_SCAN.txt).
// Was: a local `struct CActionParam` with the unscoped made-up self ??_GCActionParam@@UAEPAXI@Z (DEF50 NAME_FIXES; Q50-2 respell, DEF51).
#define FABLE_RETAIL_CACTIONPARAMEBOOL
#define FABLE_RETAIL_CACTIONPARAMEBOOL_INLINE_DTOR
#include "engine/NUISystem_CActionParamEBOOL.h"

// VC7.1 emits a class's vftable (and the deleting destructor it references) in a translation unit that constructs the object; this
// helper is that construction, nothing more.
// LF7 (link-first, LF7_MAKEONE_2): MakeOne is file-local (anonymous namespace). It was an external ?MakeOne@@YAPAXXZ that 204 (19 after LF5_MAKEONE_1) landed rows
//   defined strongly (group-1 collision, LNK2005); the object is unchanged but for that helper's name (objeq under the ?A0x rename).
namespace {
void* MakeOne()
{
    return new NUISystem::CActionParamEBOOL(false);
}
}
