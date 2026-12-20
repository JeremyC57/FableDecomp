// CWaspQueenBattleDef::Transfer(CPersistContext& context) -- persist the pause between the wasp queen's attacks
// Leaf: ?Transfer@CWaspQueenBattleDef@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E39A2, 16 bytes, `ret 4`: slot 18 of CWaspQueenBattleDef's vftable 0x01242DD4 (RTTI .?AVCWaspQueenBattleDef@@).
// Identity: Ego_r.pdb + FableWin.pdb ?Transfer@CWaspQueenBattleDef@@UAEXAAVCPersistContext@@@Z (kit LF19_DEFTRANSFER_1; HEAD spelled it with the
//   stand-in ?Transfer@S@@QAEXPAVCPersistContext@@@Z, shared with 0x004DE772 CBoastingPodiumDef::Transfer).
// Callee: CPersistContext::Transfer<long> @ 0x00431102 (??$Transfer@J@CPersistContext@@QAEXAAJ@Z) on NumFramesPauseBetweenAttacks (+0x3C, Ego_r.pdb).
// Model: the new shared engine/CWaspQueenBattleDef.h over engine/CParentDefClassBase.h; engine/CPersistContext.h.
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CPersistContext.h"
#include "engine/CWaspQueenBattleDef.h"

void CWaspQueenBattleDef::Transfer(CPersistContext& context)
{
    context.Transfer(NumFramesPauseBetweenAttacks);
}
