// CAIStateGroup_MoveGoodsBase::FetchGoods(CIntelligentPointer<CThing>, float, vector<long>, CAIFilterBase*, CThing*) -- target the container (or the next crate of its crate stack), walk up to it and face it, then perform the fetch action with the good for the top crate, free the action point, take the crate off the stack and return true; false when the walk fails, the target dies or the action fails
// Leaf: ?FetchGoods@CAIStateGroup_MoveGoodsBase@@IAE_NV?$CIntelligentPointer@VCThing@@@@MV?$vector@PBVCCharString@@V?$allocator@PBVCCharString@@@std@@@std@@ABVCAIFilterBase@CAIStateGroupBase@@PBVCThing@@@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00915890, length 720 bytes (+ int3 padding), `ret 20h`, `and esp,-8` frame.
// Callees: CBaseIntelligentPointer ctor @ 0x00A01B10 / GetPItem @ 0x00A01B50 / SetPItem @ 0x00A01B90 / dtor @ 0x00A01C10,
// CVectorMap::LowerBound @ 0x0040F020 (GetInterface 0xB5 = CTCCrateStack, bit 21 of +0x34; 0x2D = CTCUserActionPointBase),
// CTCCrateStack::GetNextCrate @ 0x007B6750 / GetNumCrates @ 0x007B6660 / RemoveNextCrate @ 0x007B6790,
// AIAction_MoveToPossiblyBlockedObjectAndFace @ 0x00980770, the fetch action ctor @ 0x00916590 / ~CCreatureActionBase
// @ 0x00693EF0, CCreatureActionBase::GetActionID @ 0x00692620, AIAction_PerformActionAndWait @ 0x0097DB70,
// CTCUserActionPointBase::SetActionPointAsFree @ 0x007FEF40, free @ 0x00BFEA14 (the by-value vector's storage).
// Layout: local model (PBrain +4; brain PCreature +0x18; CurrentActionID +0x18; retail CThing bitset +0x20, map +0x44, dead bit +0x91;
// STLport vector 12 bytes; the fetch action is CCreatureActionBase (0xa8) + a CIntelligentPointer<CThing> at +0xa8).
// Shape: one shared false tail (success path nested); goods.Start read into a local after the walk; the target item hoisted into a local before the action ctor; the crate-stack lookup is the word-local HasTC in the first test and the masked test (null-checked) in the second.
// Name fix (agentNF7 2026-11-10): the local CIntelligentPointer wrapper structs replaced by the shared CIntelligentPointer<T> (engine/CIntelligentPointer.h), so the vtables bind ??_7?$CIntelligentPointer@VCThing@@@@6B@ 0x01238C6C / ??_7?$CIntelligentPointer@$$CBVCThing@@@@6B@ 0x01237F1C.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_GETACTIONID
#define FABLE_RETAIL_CCREATUREACTIONBASE_ANIMCTOR
#define FABLE_RETAIL_CCREATUREACTION_PICKUPGOODS_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_PICKUPGOODS_CONSTRUCTORS
#define FABLE_RETAIL_CCREATUREACTION_PICKUPGOODS_TYPED_MEMBERS
#define FABLE_RETAIL_CTCCRATESTACK
#define FABLE_RETAIL_CTCUSERACTIONPOINTBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_FILTER
#define FABLE_RETAIL_CAISTATEGROUPBASE_MOVETOPOSSIBLYBLOCKED
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_CAISTATEGROUP_MOVEGOODSBASE
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CTCCrateStack.h"
#include "engine/CTCUserActionPointBase.h"
#include "engine/CCreatureAction_PickUpGoods.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_MoveGoodsBase.h"

FABLE_FORCEINLINE bool IS_THING_ALIVE(const CIntelligentPointer<CThing>& p)
{
    if (p.GetPItem() != 0) {
        if (!((CThing*)p.GetPItem())->IsDead())
            return true;
    }
    return false;
}

bool CAIStateGroup_MoveGoodsBase::FetchGoods(CIntelligentPointer<CThing> container, float distance, std::vector<const CCharString*> goods,
    const CAIFilterBase& filter, const CThing* ignore)
{
    CIntelligentPointer<CThing> target;
    target.SetPItem((CBaseObject*)(container.GetPItem()));
    CTCCrateStack* stack = 0;
    if (((CThing*)container.GetPItem())->GetTC(TCI_CRATE_STACK, &stack))
        target = CIntelligentPointer<CThing>(stack->GetNextCrate());
    long actionPoint;
    if (AIAction_MoveToPossiblyBlockedObjectAndFace(target, actionPoint, distance, 10.0f, filter, ignore, 0, 1.0f) == 2
            && IS_THING_ALIVE(target)) {
        const CCharString** data = goods.begin();
        long index;
        CTCCrateStack* crates;
        if (((CThing*)container.GetPItem())->GetTC(TCI_CRATE_STACK, &crates) && crates)
            index = crates->GetNumCrates() - 1;
        else
            index = 0;
        CThing* item = (CThing*)target.GetPItem();
        CCreatureAction_PickUpGoods action(GetCreature(), *item, *data[index]);
        PickUpGoodsActionID = action.GetActionID();
        if (AIAction_PerformActionAndWait(action, false) == 2) {
            if (IS_THING_ALIVE(target)) {
                CTCUserActionPointBase* point;
                ((CThing*)target.GetPItem())->GetTC(TCI_SINGLE_USER_ACTION_POINTS, &point);
                point->SetActionPointAsFree(actionPoint);
            }
            if (container.GetPItem() && stack)
                stack->RemoveNextCrate();
            return true;
        }
    }
    return false;
}