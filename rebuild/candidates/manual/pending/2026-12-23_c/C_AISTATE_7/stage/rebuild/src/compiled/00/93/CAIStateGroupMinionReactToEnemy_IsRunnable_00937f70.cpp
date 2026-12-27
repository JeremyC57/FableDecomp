// CAIStateGroup_MinionReactToEnemy::IsRunnable() -- runnable when the creature's interface-8 component names a live
// Leaf: ?IsRunnable@CAIStateGroup_MinionReactToEnemy@@UAE_NXZ
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: map pointer made const (the row grades the const LowerBound) re-padded by-value maps +8.
// enemy (virtual slot 29) that the creature can see; remember it in PEnemy.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00937F70, length 174 bytes.
// Callees: CVectorMap::LowerBound @ 0x004365B0 (inlined PeekTC, type 8 = TCI_TARGETING), the component's
// virtual slot 29 (+0x74, CTCTargetingBase::GetPBestEnemyCreatureForAttack), IsAwareOfThing @ 0x008645E0 (__fastcall viewer, target, false), the converting
// CIntelligentPointer temporary (vtable 0x0123E7D8 = CIntelligentPointer<CThingCreatureBase>): ctor @ 0x00A01B10,
// SetPItem @ 0x00A01B90 (twice), GetPItem @ 0x00A01B50, dtor @ 0x00A01C10.
// Shape: as the MotherProtectFamily sibling (0x00933C10) plus the dead-bit test (+0x91 bit 0) on the enemy.
// The pointer member PEnemy is +0x14.
// Classes: engine/CAIStateGroup_MinionReactToEnemy.h over engine/CAIStateGroupBase.h (account C, 2026-12-26); before, a local model.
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
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32
#define FABLE_RETAIL_CINTELLIGENTPOINTER_FORCEINLINE_CTOR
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
#include "engine/CAIStateGroup_MinionReactToEnemy.h"

bool CAIStateGroup_MinionReactToEnemy::IsRunnable()
{
    const CTCTargetingBase* targeting;
    if (GetCreature().PeekTC(TCI_TARGETING, &targeting)) {
        CThingCreatureBase* enemy = targeting->GetPBestEnemyCreatureForAttack();
        if (enemy != 0 && !enemy->IsDead() && NCreatureAI::IsAwareOfThing(&GetCreature(), enemy, false)) {
            PEnemy = enemy;
            return true;
        }
    }
    return false;
}
