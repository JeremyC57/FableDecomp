// CGameCameraManager::GetCameraManager(const CGameCameraManager** manager) const -- hands this manager out through the pointer and returns true (the const overload)
// Leaf: ?GetCameraManager@CGameCameraManager@@UBE_NPAPBV1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0069E1D0, 11 bytes: mov eax,[esp+4] ; mov [eax],ecx ; mov al,1 ; ret 4.
// Identity: retail RTTI places 0x0069E1D0 in slot 10 of CGameCameraManager's vftable 0x0125C754 (rebuild/manifest/rtti-vtables.tsv). FableWin.pdb has the
//   pair as ?GetCameraManager@CGameCameraManager@@UBE_NPAPBV1@@Z 0x021FC9F0 then ?GetCameraManager@CGameCameraManager@@UAE_NPAPAV1@@Z 0x021FCA10 (this
//   one: 0x021FC9F0, the first of the pair), and retail's two bodies 0x0069E1D0 / 0x0069E1E0 keep that order. The slots agree: VC7.1 lays an overload group out in reverse
//   declaration order, so the const overload (declared first) is slot 10 and the non-const one slot 9, as in the base CAIGameCameraBase's
//   0x006970B0 / 0x006970C0 (engine/CAIGameCameraBase.h). Ego_r.pdb also has the UAE spelling.
// Naming kit P4A_MIX1 (PLAN4 E3): was ?GetCameraManager@CGameCameraManager@@QAE_NPAPAX@Z on a row-local model (one stand-in spelling at both
//   addresses); the class model is now engine/CGameCameraManager.h under FABLE_RETAIL_CGAMECAMERAMANAGER_FULL (preamble of the landed
//   CGameCameraManager_SetViewThing_006976f0.cpp).
#define FABLE_RETAIL_CGAMECAMERAMANAGER_FULL
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CGameCameraManager.h"

bool CGameCameraManager::GetCameraManager(const CGameCameraManager** manager) const
{
    *manager = this;
    return true;
}
