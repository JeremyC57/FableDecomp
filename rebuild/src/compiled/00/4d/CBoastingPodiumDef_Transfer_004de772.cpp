// CBoastingPodiumDef::Transfer(CPersistContext& context) -- persist the podium's hero radius
// Leaf: ?Transfer@CBoastingPodiumDef@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DE772, 16 bytes, `ret 4`: slot 18 of CBoastingPodiumDef's vftable 0x0123BF0C (RTTI .?AVCBoastingPodiumDef@@).
// Identity: Ego_r.pdb + FableWin.pdb ?Transfer@CBoastingPodiumDef@@UAEXAAVCPersistContext@@@Z (kit LF19_DEFTRANSFER_1; HEAD spelled it with the
//   stand-in ?Transfer@S@@QAEXPAVCPersistContext@@@Z, shared with 0x004E39A2 CWaspQueenBattleDef::Transfer).
// Callee: CPersistContext::Transfer<float> @ 0x00431061 (??$Transfer@M@CPersistContext@@QAEXAAM@Z) on HeroOnPodiumRadius (+0x28, Ego_r.pdb).
// Model: the new shared engine/CBoastingPodiumDef.h over engine/CSubDefClassBase.h; engine/CPersistContext.h.
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CPersistContext.h"
#include "engine/CBoastingPodiumDef.h"

void CBoastingPodiumDef::Transfer(CPersistContext& context)
{
    context.Transfer(HeroOnPodiumRadius);
}
