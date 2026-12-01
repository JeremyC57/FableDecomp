// CAnimComponentStrikeSpeedMultiplier::Clone() const -- a fresh component from Alloc() carrying this one's multiplier
// Leaf: ?Clone@CAnimComponentStrikeSpeedMultiplier@@UBEPAVCAnimComponentBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005DB470, thiscall: `call [vtbl+10h]` (slot 4, Alloc), then the word at +8 copied.
// Identity: slot 5 of ??_7CAnimComponentStrikeSpeedMultiplier@@6B@ 0x01255800 (RTTI); Ego_r.pdb / FableWin.pdb
//   ?Clone@CAnimComponentStrikeSpeedMultiplier@@UBEPAVCAnimComponentBase@@XZ. AnimationSpeedMultiplier +0x08 (Ego_r.pdb).
// wfn3 (2026-12-01): was the free stand-in ?CAnimComponentStrikeSpeedMultiplier_Clone@@YIPAV...@@PAV1@@Z on a row-local model.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_ANIMCOMPONENT
#include "fable_string.h"
#include "engine/CAnimComponentStrikeSpeedMultiplier.h"

CAnimComponentBase* CAnimComponentStrikeSpeedMultiplier::Clone() const
{
    CAnimComponentStrikeSpeedMultiplier* clone = (CAnimComponentStrikeSpeedMultiplier*)Alloc();
    clone->AnimationSpeedMultiplier = AnimationSpeedMultiplier;
    return clone;
}
