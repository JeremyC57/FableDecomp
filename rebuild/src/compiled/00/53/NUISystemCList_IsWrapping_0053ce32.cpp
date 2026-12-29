// NUISystem::CList::IsWrapping() const -- returns bit 3 of FlagsSetTwo
// Leaf: ?IsWrapping@CList@NUISystem@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0053CE32, thiscall, `ret`.
// Identity (agentFAM03 proof, re-verified by agentFAM04): slot 170 of NUISystem::CList's vtable 0x012462E4 (the slot holds this body in 1 vtable(s), owner NUISystem::CList); the Xbox 360 Test PDB virtual order (third source) aligned on 76 TLC-named slots of that vtable puts IsWrapping(void) at this slot [gap kind GS]; Ego_r/FableWin name set: ?IsWrapping@CList@NUISystem@@UBE_NXZ; `ret` matches the signature.
// Was: _unattributed::vfunc_170 (rebuild/src/compiled/00/53/unattributed_vfunc170_0053ce32.cpp).
// Size mode: 0x0053CE32 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#include "engine/NUISystem_CList.h"
namespace NUISystem {
bool CList::IsWrapping() const
{
    return (FlagsSetTwo >> 3) & 1;
}
}
