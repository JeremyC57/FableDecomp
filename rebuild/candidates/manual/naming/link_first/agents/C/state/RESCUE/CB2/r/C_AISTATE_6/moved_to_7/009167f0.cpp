// CAIStateGroup_StayNearSchool::IsRunnable() -- a villager kid with a school, during school hours, stays near the
// Leaf: ?IsRunnable@CAIStateGroup_StayNearSchool@@UAE_NXZ
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: map pointer made const (the row grades the const LowerBound) re-padded by-value maps +8.
// school when the school building's material is a school (def flag bit 2) and the kid is NOT already within 20
// units (XY) of it.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009167F0, length 286 bytes (+ int3 padding).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (the kid's +0x170 school pointer), CVectorMap::LowerBound
// const @ 0x004365B0 (inlined GetInterface 0x23 = CTCVillager, bit 3 of +0x24), GFGetPVillageInterface @ 0x007EE540,
// CAIStateGroup_WorkBase::IsInSchoolHours @ 0x00916790, CThingBuilding::PeekPMaterial @ 0x0082D2D0 (CDefPointer by
// hidden pointer; inline release through the def's slot 1), CThing::GetPos @ 0x004C73D0 (x2). Constant 400.0f
// @ 0x0125D824.
// Shape: the landed CAIStateGroup_Clean / LightHomeCandle CDefPointer model (force-inlined release); the range test
// is an inline bool helper (`mov eax,1 / xor eax,eax`) negated into bl (`sete bl`) that rides across the release.
// ---- shared AI state-group model (same shapes as the landed CAIStateGroup_* sources) ----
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
#define FABLE_RETAIL_CTHINGAICREATURE_HOMEBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_SAVE
#define FABLE_RETAIL_CTHINGAICREATURE_WORKBUILDING
#define FABLE_RETAIL_CTHINGBUILDING_PEEKSIMDEF
#define FABLE_RETAIL_CSIMBUILDINGDEF
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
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
#include "engine/CDefPointer.h"
#include "engine/CSimBuildingDef.h"
#include "engine/CThingBuilding.h"
#include "engine/CAIStateGroup_StayNearSchool.h"

class CTCVillage;
class CTCVillageMember : public CTCBase { public: CTCVillage* GetPVillage() const; };   // 0x007EE540
inline CThingBuilding* CThingAICreature::GetWorkBuilding() const { return WorkBuilding.Get(); }
FABLE_FORCEINLINE bool IsNearSchool(const CThing& school, const CThing& kid)   // Fidelity: scaffolding, not retail; within 20 units on the ground
{
    const C3DVector& schoolPos = school.GetPos();
    const C3DVector& kidPos = kid.GetPos();
    float x = kidPos.X - schoolPos.X;
    float y = kidPos.Y - schoolPos.Y;
    return x * x + y * y < 400.0f;
}

bool CAIStateGroup_StayNearSchool::IsRunnable()
{
    CThingBuilding* school = GetCreature().GetWorkBuilding();
    if (school && GetCreature().HasTC(TCI_VILLAGE_MEMBER)) {
        CTCVillageMember& member = static_cast<CTCVillageMember&>(GetCreature().GetTC(TCI_VILLAGE_MEMBER));
        if (member.GetPVillage() && IsInSchoolHours()) {
            CDefPointer<const CSimBuildingDef> def = school->PeekPSimDefinition();
            if (def.Get()) {
                if (def->Property & 4) {
                    bool stay = !IsNearSchool(*school, GetCreature());
                    return stay;
                }
            }
        }
    }
    return false;
}
