// CAIStateGroup_MeleeCombatNearbyBase::OnReadyToAttack() -- in combat mode 3, when the current region forbids fighting, ask for money and terminate unless the group may continue
// Leaf: ?OnReadyToAttack@CAIStateGroup_MeleeCombatNearbyBase@@MAEXXZ
// Respell (agent DEF68, 2026-12-09, run ora; PRIORITY beh8 / beh62 line 0x0093D720): was ?OnReadyToAttack@CAIStateGroup_MeleeCombatNearbyBase@@UAEXXZ (public in
//   the row-local model). Ego_r.pdb (ai_state_group_melee_combat_nearby_base.obj 0x009618B0, 135 bytes) and FableWin.pdb (0x02B8F700) S_GPROC32 records
//   spell it protected virtual. Access change only; bytes unchanged.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0093D720, length 128 bytes. Vtable slot 15 of
// CAIStateGroup_MeleeCombatNearbyBase (0x0128B954).
// Callees: the creature's virtual slot 48 (+0xc0, GetProperties), CAIStateGroupBase::PeekWorldMap @ 0x008FCFF0 (x2),
// CWorldMap's current-region index getter @ 0x004FB150 (`[this+9Ch]`; manifest "CWorld::DrawGetEnvironment" is
// propagated), CWorldMap::GetRegion(long) @ 0x004FC180 (0x58-byte regions), CAIStateGroup_MeleeCombatNearbyBase::
// RequestMoney @ 0x0093D580, this group's virtual slot 5 (+0x14), CAIStateGroupBase::Terminate @ 0x008FCF40, the
// region def's virtual slot 1 (destroy, tail-jumped).
//
// Shape: the region's counted def pointer is copied by GetPRegionDef() into a CDefPointer local whose null test guards the body;
// the copy add-refs in place (`inc dword ptr [esi+4]`) and the destructor releases at both exits.
// Header port (agent DEF70, 2026-12-09, run ora2; DEF68 debt): the row-local models are gone. `this` is engine/
//   CAIStateGroup_MeleeCombatNearbyBase.h (the FABLE_RETAIL_CAISTATEGROUP_MELEECOMBATNEARBY_MOVE branch: both PDBs' member set, with
//   protected RequestMoney and OnReadyToAttack); the callees are CAIStateGroupBase::PeekWorldMap() const (both PDBs, a const
//   CWorldMap&), CWorldMap::GetLoadedRegion() const / GetRegion(long) const, CRegion::GetPRegionDef(), CRegionDef::UseCrimes (+0x9d),
//   the creature's virtual GetProperties() (slot 48) and the group's virtual IsStillValid() (slot 5). Bytes unchanged.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_SPEECH
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_MELEECOMBATNEARBY_MOVE
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CREGION
#define FABLE_RETAIL_CREGION_PREGIONDEF
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CDefPointer.h"
#include "engine/CRegionDef.h"
#include "engine/CRegion.h"
#include "engine/CWorldMap.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_MeleeCombatNearbyBase.h"

void CAIStateGroup_MeleeCombatNearbyBase::OnReadyToAttack()
{
    if (GetCreature().GetProperties() == 3) {
        CDefPointer<const CRegionDef> def = PeekWorldMap().GetRegion(PeekWorldMap().GetLoadedRegion()).GetPRegionDef();
        if (def.Get() != 0) {
            if (def->UseCrimes) {
                RequestMoney();
                if (!IsStillValid()) {
                    Terminate();
                    return;
                }
            }
        }
    }
}
