// CAIGameCameraBase::GetCameraManager(const CGameCameraManager** manager) const -- the base camera is no camera manager: returns false (the const overload)
// Leaf: ?GetCameraManager@CAIGameCameraBase@@UBE_NPAPBVCGameCameraManager@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006970B0, 5 bytes: xor al,al ; ret 4.
// Identity: retail RTTI places 0x006970B0 in slot 10 of CAIGameCameraBase's vftable 0x0125C1F4 (rebuild/manifest/rtti-vtables.tsv), as
//   engine/CAIGameCameraBase.h's retail branch declares it. FableWin.pdb has the pair as ?GetCameraManager@CAIGameCameraBase@@UBE_NPAPBVCGameCameraManager@@@Z
//   0x021FC870 then ?GetCameraManager@CAIGameCameraBase@@UAE_NPAPAVCGameCameraManager@@@Z 0x021FC890 (this one: 0x021FC870, the first of the pair), and retail's bodies
//   0x006970B0 / 0x006970C0 keep that order; VC7.1's reverse layout of an overload group puts the const one in slot 10 and the non-const one in slot 9.
// Naming kit P4A_MIX1 (PLAN4 E3; T3 nf324): was the free stand-in ?CAIGameCameraBase_GetCameraManager@@YI_NPAXHH@Z at both addresses; the class model is
//   engine/CAIGameCameraBase.h under FABLE_RETAIL_CAIGAMECAMERABASE (the landed sibling CAIGameCameraBase_ScriptStart_00697100.cpp).
#define FABLE_RETAIL_CAIGAMECAMERABASE
#include "engine/CAIGameCameraBase.h"

bool CAIGameCameraBase::GetCameraManager(const CGameCameraManager** manager) const
{
    return false;
}
