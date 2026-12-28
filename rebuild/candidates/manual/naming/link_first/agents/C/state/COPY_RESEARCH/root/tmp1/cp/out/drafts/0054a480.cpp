// NUISystem::CActionParamFloat::`scalar deleting destructor'(unsigned int) -- the inline ~CActionParamFloat (it stores CActionParam's vftable)
// Leaf: ??_GCActionParamFloat@NUISystem@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0054A480, oracle length 31 bytes (/O2 form: `add esp,4` after operator delete).
// Identity: FableWin.pdb ??_GCActionParamFloat@NUISystem@@UAEPAXI@Z (one PDB name set; also named in the chunk-752 header comment from Ego_r);
//   RTTI vftable 0x01248CD0 (NUISystem::CActionParamFloat) slot 0 = 0x0054A480. The body stores 0x0122F83C (??_7CActionParam@NUISystem@@6B@):
//   the derived dtor has no work of its own, so VC7.1 drops the dead CActionParamFloat vftable store. The only /O2 body of this family in retail
//   .text (q3/RETAIL_SCAN.txt), next to the NUISystem::CSlider rows that construct CActionParamFloat (0x0054AC90 / 0x0054B4B0).
// Was: a local `struct CActionParam` with the unscoped made-up self ??_GCActionParam@@UAEPAXI@Z (DEF50 NAME_FIXES; Q50-2 respell, DEF51).
// The base class CActionParam comes from a size unit (its deleting destructor 0x0041C88F: `pop ecx`), this class from a speed one (`add esp,4`). VC7.1
//   gives a class's deleting destructor the optimize mode in force at the class, so the base header is read in size mode.
#pragma optimize("s", on)
#include "engine/NUISystem_CComponent.h"
#pragma optimize("", on)
#define FABLE_RETAIL_CACTIONPARAMFLOAT_INLINE_DTOR
#include "engine/NUISystem_CActionParamFloat.h"

// VC7.1 emits a class's vftable (and the deleting destructor it references) in a translation unit that constructs the object; this
// helper is that construction, nothing more.
// LF7 (link-first, LF7_MAKEONE_2): MakeOne is file-local (anonymous namespace). It was an external ?MakeOne@@YAPAXXZ that 204 (19 after LF5_MAKEONE_1) landed rows
//   defined strongly (group-1 collision, LNK2005); the object is unchanged but for that helper's name (objeq under the ?A0x rename).
namespace {
void* MakeOne()
{
    return new NUISystem::CActionParamFloat(0.0f);
}
}
