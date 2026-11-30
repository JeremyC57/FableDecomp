// CDefendingCombatantInfo::CCombatRing::GetAttackerProng(const CThingCreatureBase& attacker) const -- the prong the attacker occupies, or null
// Leaf: ?GetAttackerProng@CCombatRing@CDefendingCombatantInfo@@QBEPBVCProng@2@ABVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006E87D0, length 55 bytes (+ int3 padding).
// Identity: Ego_r.pdb / FableWin.pdb ?GetAttackerProng@CCombatRing@CDefendingCombatantInfo@@QBEPBVCProng@2@ABVCThingCreatureBase@@@Z;
//   engine/CDefendingCombatantInfo.h (WHEEL opt-in) declares it at 0x006E87D0 and the landed caller 0x006E89B0 binds it. Was the local
//   CCombatRing / CProng model spelling GetAttackerProng(CThing*) (NF554, 2026-11-30: ported onto the header with the landed sibling
//   0x006F2C00's CThing / CThingCreatureBase include set, so the occupier compare is the header's typed CProng::GetPOccupyingAttacker()
//   (COMBAT_PRONG_OCCUPIER_PASS26: POccupier.Get(), the out-of-line CBaseIntelligentPointer::GetPItem)).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (on each prong's POccupier at +0x14).
// Layout (engine header, PDB; CProng 28 bytes asserted): Prongs is the retail 12-byte std::vector at +0x10 of 28-byte prongs, each with
//   the occupier intelligent pointer at +0x14. The vector's end is re-read after every call (the out-of-line GetPItem may alias it).
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_WHEEL
#define FABLE_RETAIL_COMBAT_PRONG_OCCUPIER_PASS26
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "fable_compiler.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CDefendingCombatantInfo.h"

const CDefendingCombatantInfo::CProng* CDefendingCombatantInfo::CCombatRing::GetAttackerProng(const CThingCreatureBase& attacker) const
{
    for (std::vector<CProng>::const_iterator it = Prongs.begin(); it != Prongs.end(); ++it) {
        if (it->GetPOccupyingAttacker() == &attacker)
            return &*it;
    }
    return 0;
}
