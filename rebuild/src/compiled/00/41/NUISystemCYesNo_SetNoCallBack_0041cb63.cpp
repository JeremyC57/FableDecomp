// NUISystem::CYesNo::SetNoCallBack(void __fastcall(void) (*)(void)) -- stores the no callback (the Ego_r member is a plain void(*)(), the FableWin setter takes a __fastcall pointer)
// Leaf: ?SetNoCallBack@CYesNo@NUISystem@@UAEXP6IXXZ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0041CB63, thiscall, `ret 4`.
// Identity (agentFAM03 proof, re-verified by agentFAM04): slot 143 of NUISystem::CYesNo's vtable 0x0122F884 (the slot holds this body in 1 vtable(s), owner NUISystem::CYesNo); the Xbox 360 Test PDB virtual order (third source) aligned on 64 TLC-named slots of that vtable puts SetNoCallBack(void (*)(void)) at this slot [gap kind GSC]; Ego_r/FableWin name set: ?SetNoCallBack@CYesNo@NUISystem@@UAEXP6IXXZ@Z; no `ret` to check (UNKSIZE).
// Was: NUISystem::CYesNo::vfunc_143 (rebuild/src/compiled/00/41/gapscan_sub0041cb63_0041cb63.cpp).
// Size mode: 0x0041CB63 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_CYESNO
#define FABLE_RETAIL_CYESNO_CALLBACKS
#define FABLE_RETAIL_CYESNO_CTOR
#include "engine/NUISystem_CYesNo.h"
namespace NUISystem {
void CYesNo::SetNoCallBack(void (__fastcall* callback)())
{
    NoCallback = (void (*)())callback;
}
}
