// CAIStateGroup_MinionBehaviourGreetCreature::IsRunnable() -- runnable when the creature's interface-8 component
// Leaf: ?IsRunnable@CAIStateGroup_MinionBehaviourGreetCreature@@UAE_NXZ
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: map pointer made const (the row grades the const LowerBound) re-padded by-value maps +8.
// offers a creature to greet (virtual slot 32 with `true`) that the creature can see; remember it in PTarget.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009575C0, length 170 bytes.
// Callees: CVectorMap::LowerBound @ 0x004365B0 (inlined PeekTC, type 8 = TCI_TARGETING), the component's
// virtual slot 32 (+0x80, CTCTargetingBase::GetPBestCreatureForInteractionType), IsAwareOfThing @ 0x008645E0 (__fastcall viewer, target, false), the converting
// CIntelligentPointer temporary (vtable 0x01237F1C): ctor @ 0x00A01B10, SetPItem @ 0x00A01B90 (twice),
// GetPItem @ 0x00A01B50, dtor @ 0x00A01C10.
// Shape: the component of PeekTC is used straight as `this` in the virtual call;
// the temporary reuses the key slot. The pointer member PTarget is +0x14.
// Classes: engine/CAIStateGroup_MinionBehaviourGreetCreature.h over engine/CAIStateGroupBase.h (account C, 2026-12-26); before, a local model.
// Name fix (agentNF6 2026-11-10): NCreatureAI::IsAwareOfThing 0x008645E0 is ?IsAwareOfThing@NCreatureAI@@YI_NPBVCThingAICreature@@PBVCThing@@_N@Z (Ego_r.pdb / FableWin.pdb), was a free CanCreatureSeeCreature(const CThing*, const CThing*, bool).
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
#include "engine/CTCTargetingBase.h"
#include "engine/NCreatureAI.h"
#include "engine/CAIStateGroup_MinionBehaviourGreetCreature.h"

bool CAIStateGroup_MinionBehaviourGreetCreature::IsRunnable()
{
    const CTCTargetingBase* targeting;
    if (GetCreature().PeekTC(TCI_TARGETING, &targeting)) {
        CThing* other = targeting->GetPBestCreatureForInteractionType((ECreatureInteractionType)1);
        if (other != 0 && NCreatureAI::IsAwareOfThing(&GetCreature(), other, false)) {
            PTarget = CIntelligentPointer<const CThing>(other);
            return true;
        }
    }
    return false;
}
