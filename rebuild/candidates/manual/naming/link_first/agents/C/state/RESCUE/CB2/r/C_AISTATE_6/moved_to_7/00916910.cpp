// CAIStateGroup_StayNearSchool::Update() -- during school hours, keep walking back to within 15 units of the (alive)
// Leaf: ?Update@CAIStateGroup_StayNearSchool@@UAEXXZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// school while the kid's village school is open; terminate when any of that stops holding.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00916910, length 300 bytes (+ int3 padding).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (the +0x170 school pointer), IsInSchoolHours @ 0x00916790,
// CVectorMap::LowerBound @ 0x0040F020 (inlined GetInterface 0x23 = CTCVillager; the bitset test's bool materialised
// to a frame byte), GFGetPVillageInterface @ 0x007EE540 (x2), CTCVillage::IsSchoolTime @ 0x00658A35,
// AIAction_MoveToThingProximity @ 0x0097E380 (by-value CIntelligentPointer<const CThing> built in its slot, vtable
// 0x01237F1C), Terminate @ 0x008FCF40.
// Shape: `do { if (!valid) { Terminate(); return; } r = Move(...); } while (r == 4);` (the exits tail-merge with the
// outer Terminate); the move target is a named pointer read before the argument pushes.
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
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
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
#include "engine/CAIStateGroup_StayNearSchool.h"

class CTCVillage { public:
    bool IsSchoolTime() const;                  // 0x00658A35
};
class CTCVillageMember : public CTCBase { public:
    CTCVillage* GetPVillage() const;            // 0x007EE540
};
inline CThingBuilding* CThingAICreature::GetWorkBuilding() const { return WorkBuilding.Get(); }

void CAIStateGroup_StayNearSchool::Update()
{
    CThing* school = GetCreature().GetWorkBuilding();
    if (school && !school->IsDead() && IsInSchoolHours()) {
        EAIActionReturn result;
        do {
            CThing* current = GetCreature().GetWorkBuilding();
            CTCVillageMember* member;
            if (!current || current->IsDead() || !GetCreature().GetTC(TCI_VILLAGE_MEMBER, &member)
                    || !member->GetPVillage()
                    || !member->GetPVillage()->IsSchoolTime()) {
                Terminate();
                return;
            }
            CThing* target = GetCreature().GetWorkBuilding();
            bool reached;
            result = AIAction_MoveToThingProximity(ACTION_REPEAT_CALLBACK, target, 15.0f, reached, AI_MOVEMENT_WALKING, true, false, true, true, 0.0f);
        } while (result == AI_ACTION_IN_PROGRESS);
        return;
    }
    Terminate();
}
