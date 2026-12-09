// NCreatureMode::CModeHoverBase::GetEffectHelperPointName() const -- the base hover mode has no effect helper point: returns an empty name
// Leaf: ?GetEffectHelperPointName@CModeHoverBase@NCreatureMode@@MBE?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00743DF0, thiscall, `ret 4`.
// Identity (agentFAM03 proof, re-verified by agentFAM04): slot 15 of NCreatureMode::CModeHoverBase's vtable 0x01287D14 (the slot holds this body in 3 vtable(s), owner NCreatureMode::CModeHoverBase); the Xbox 360 Test PDB virtual order (third source) aligned on 8 TLC-named slots of that vtable puts GetEffectHelperPointName(void) at this slot [gap kind GS]; Ego_r/FableWin name set: ?GetEffectHelperPointName@CModeHoverBase@NCreatureMode@@MBE?AVCCharString@@XZ; `ret` matches the signature.
// Was: NCreatureMode::CModeHoverBase::vfunc_15 (rebuild/src/compiled/00/74/CActionDoCreatureAction_GetActionName_00743df0.cpp).
// No shared header for NCreatureMode::CModeHoverBase: minimal local definition (RTTI base CTCCreatureModeManager::CModeBase).
// Ego_r.pdb members HoverStates (vector) +0x1c, CurrentName, PCurrentState, CurrentMovementType, AnimQueue (list), PParticleEffect,
// size 0x4c; retail is 0x40 (the derived Filter at +0x40, `lea eax,[ecx+40h]`): the STLport vector / list are smaller in retail
// (opaque here).
// Port (agent DEF63, run hover1; PRIORITY beh71, the landing_beh68_uTD DEBT "~21 row-local CModeHoverBase models"): the row-local
//   NCreatureMode::CModeHoverBase -> the shared engine/NCreatureMode_CModeHoverBase.h (slot 15, protected const virtual, as declared there),
//   with the 0x00744160 macro set the header needs (CCHARSTRING .. CMODEBASE_VIRTUALS, CINTELLIGENTPOINTER, C3DVECTOR). Same bytes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#include "fable_string.h"
#include "engine/NCreatureMode_CModeHoverBase.h"
namespace NCreatureMode {
CCharString CModeHoverBase::GetEffectHelperPointName() const
{
    return CCharString("");
}
}
