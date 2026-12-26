// CAIStateGroup_MinionSitAtSchool::InitCreaturePosition() -- during school time, place the creature near its home building (radius 5).
// Leaf: ?InitCreaturePosition@CAIStateGroup_MinionSitAtSchool@@MAE_NXZ
// Plan phase 2 (2026-11-04), CVectorMap wave (stand-in map): the local CInterfaceMap stand-in (and its same-TU LowerBound body) replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<..> > derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D; the same-TU noinline LowerBound is the header's); entries read as pair first/second, the map end through end(). Spellings unified: 0040f020: ?LowerBound@CInterfaceMap@@QAEPAUSEntry@1@PBJ@Z -> ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QAEPAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z
// Grade: RELOCATION_MATCH -- same-TU LowerBound body; the && chain inside `if (HasTC(TCI_VILLAGE_MEMBER)) { return ...; } return false;` (trailing byte false block, as retail); the creature comes from GetCreature() in the call, so it is loaded AFTER the school-time call (a named local loads it before)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0090FC50, length 127 bytes (+ int3 padding). Vtable slot 3.
// Callees: CVectorMap::LowerBound @ 0x0040F020 (inlined GetTC, type 0x23 = TCI_VILLAGE_MEMBER, bit 3 of the bitset
// dword at +0x24), CTCVillageMember::GetPVillage @ 0x007EE540, the village's
// CTCVillage::IsSchoolTime @ 0x00658A35 (manifest "CTCVillage::IsCookTime" is a propagated label on this body),
// CBaseIntelligentPointer::GetPItem @ 0x00A01B50 on the creature's WorkBuilding at +0x170, CThingCreatureBase::
// AutoPlaceNearBuilding(CThingBuilding*, float) @ 0x00666EF0 with 5.0f.
// Shape: a trailing `return false` for the interface miss (byte `xor al,al`; HasTC on the masked word), then a bool
// `&&` chain returned through the full register (`mov eax,1` / `xor eax,eax`) whose first call takes the
// component of GetTC straight into ecx; the creature is read through the inline GetCreature() for the building
// lookup and the call (esi).
// Classes: engine/CAIStateGroup_MinionSitAtSchool.h over engine/CAIStateGroupBase.h (account C, 2026-12-26); before, a local model.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_USESSEAT_VIRTUALS_PASS27
#define FABLE_RETAIL_CAISTATEGROUP_MINIONSITONSEATBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_MINIONSITONSEATBASE_REAL_POWNER
#define FABLE_RETAIL_CTHINGAICREATURE_HOMEBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_SAVE
#define FABLE_RETAIL_CTHINGAICREATURE_WORKBUILDING
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCVILLAGE_SCHOOLSTORYTIME
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CThingBuilding.h"
#include "engine/CTCVillageMember.h"
#include "engine/CTCVillage.h"
#include "engine/CAIStateGroup_MinionSitAtSchool.h"

inline CThingBuilding* CThingAICreature::GetWorkBuilding() const { return WorkBuilding.Get(); }

bool CAIStateGroup_MinionSitAtSchool::InitCreaturePosition()
{
    if (GetCreature().HasTC(TCI_VILLAGE_MEMBER)) {
        return static_cast<CTCVillageMember&>(GetCreature().GetTC(TCI_VILLAGE_MEMBER)).GetPVillage()->IsSchoolTime()
            && GetCreature().AutoPlaceNearBuilding(GetCreature().GetWorkBuilding(), 5.0f);
    }
    return false;
}
