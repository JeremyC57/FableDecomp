// NCreatureMode::CModeCarryingWeaponStand::GetHoldingAnimIndex() const -- -1: no holding animation
// Leaf: ?GetHoldingAnimIndex@CModeCarryingWeaponStand@NCreatureMode@@MBEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008E3600, thiscall: `or eax,0FFFFFFFFh ; ret`.
// Name evidence: Ego_r.pdb 0x00753040 + FableWin.pdb 0x02841410 ?GetHoldingAnimIndex@CModeCarryingWeaponStand@NCreatureMode@@MBEJXZ; retail symbol map tier P1 (vt,cdx: the retail RTTI vftable of NCreatureMode::CModeCarryingWeaponStand, the slot = the donor
//   vftable slot). Was a shared made-up stand-in (group-1 collision).
// Class: no shared header models NCreatureMode::CModeCarryingWeaponStand; a local declaration over the shared CModeStandBase
//   (protected virtual, ?..@@MBEJXZ), as the landed sibling 0x008D6540 CModeCarryingPlateStand::GetHoldingAnimIndex declares it.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODESTANDBASE_PASS22_VTABLE
#include "engine/ETCInterfaceType.h"
#include "fable_string.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CModeStandBase.h"

namespace NCreatureMode {
class CModeCarryingWeaponStand : public CModeStandBase {
protected:
    virtual long GetHoldingAnimIndex() const;
};
}

long NCreatureMode::CModeCarryingWeaponStand::GetHoldingAnimIndex() const
{
    return -1;
}
