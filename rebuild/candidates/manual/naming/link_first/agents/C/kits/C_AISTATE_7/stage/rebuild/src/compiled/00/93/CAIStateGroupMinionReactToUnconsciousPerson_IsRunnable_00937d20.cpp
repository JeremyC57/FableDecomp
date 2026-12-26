// CAIStateGroup_MinionReactToUnconsciousPerson::IsRunnable() -- runnable when there is an unconscious person to
// Leaf: ?IsRunnable@CAIStateGroup_MinionReactToUnconsciousPerson@@UAE_NXZ
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// react to (an undiscovered one unless the creature is already in life state 3); remember it in PUnconsciousPerson.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00937D20, length 122 bytes (+ int3 padding). Vtable slot 11.
// Callees: CThingCreatureBase::GetProperty() const @ 0x00662010 (`[this+0E0h]+0F0h`), FindUnconsciousPerson @ 0x00937C20
// (state 3) / FindUndiscoveredUnconsciousPerson @ 0x00937B10, then the converting CIntelligentPointer temporary
// (vtable 0x0123E7D8 = CIntelligentPointer<CThingCreatureBase>): CBaseIntelligentPointer::CBaseIntelligentPointer
// @ 0x00A01B10, SetPItem @ 0x00A01B90 (twice), GetPItem @ 0x00A01B50, ~CBaseIntelligentPointer @ 0x00A01C10.
// Shape: `if (state == 3) person = FindUnconsciousPerson(); else person = FindUndiscoveredUnconsciousPerson();` (the `this`
// reload sits between the compare and the branch), the result tested for null and the dead bit (+0x91 bit 0),
// `PUnconsciousPerson = person` through the temporary in the 8-byte frame, explicit `return true` / `return false`
// (`mov al,1` / `xor al,al`). PUnconsciousPerson is +0x14.
// Classes: engine/CAIStateGroup_MinionReactToUnconsciousPerson.h over engine/CAIStateGroupBase.h (account C, 2026-12-26); before, a local model.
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
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32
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
#include "engine/CAIStateGroup_MinionReactToUnconsciousPerson.h"

bool CAIStateGroup_MinionReactToUnconsciousPerson::IsRunnable()
{
    CThingCreatureBase* person;
    if (GetCreature().GetProperty() == 3)
        person = FindUnconsciousPerson();
    else
        person = FindUndiscoveredUnconsciousPerson();
    if (person != 0 && !person->IsDead()) {
        PUnconsciousPerson = CIntelligentPointer<CThingCreatureBase>(person);
        return true;
    }
    return false;
}
