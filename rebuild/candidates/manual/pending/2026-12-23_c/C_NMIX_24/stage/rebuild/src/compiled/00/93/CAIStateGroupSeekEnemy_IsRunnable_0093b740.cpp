// CAIStateGroup_SeekEnemy::IsRunnable() -- runnable for a living target the creature is willing to attack: when it is the perceived thing, the creature must be aware of it and have perceived it within 15 seconds; otherwise the creature must be
//   aware of it. The target becomes the enemy
// Leaf: ?IsRunnable@CAIStateGroup_SeekEnemy@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0093B740, 356 bytes, slot 11 of the class table 0x0128B7C8.
// Callees: CVectorMap::LowerBound 0x004365B0 (PeekTC expanded, 8 and 0x34), CTCTargetingBase::GetPBestEnemyCreatureForAttack (slot 29), NCreatureAI::IsWillingToAttackTarget 0x008648A0 and IsAwareOfThing 0x008645E0, CTCPerceiveThing::GetPerceivedThing
//   0x007446A0 and IsAwareOfThing 0x00643B3B, CIntelligentPointer<CThing>'s constructor 0x004A96F0 and operator= 0x004A9760 (both called at the first site), CBaseIntelligentPointer.
// Data: CMainGameComponent::ConstantFPS 0x01375550.
// Classes: the shared headers.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CTCPERCEIVETHING_SMELL
#define FABLE_RETAIL_CTCPERCEIVETHING_GETFRAMESSINCEDIRECTLYPERCEIVEDTHING_INLINE
#define FABLE_RETAIL_SEEK_ENEMY_UPDATE_PASS29
#define FABLE_RETAIL_NCREATUREAI_WILLING_TO_ATTACK
#define FABLE_RETAIL_CAISTATEGROUP_SEEKENEMY_VIRTUAL_MODEL
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_DIRECT
#include "engine/CThing.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIBrain.h"
#include "engine/CTCPerceiveThing.h"
#include "engine/CTCTargetingBase.h"
#include "engine/NCreatureAI.h"
#include "engine/CMainGameComponent.h"
#include "engine/CAIStateGroup_SeekEnemy.h"

bool CAIStateGroup_SeekEnemy::IsRunnable()
{
    const CTCTargetingBase* targeting;
    if (PBrain->GetCreature().PeekTC(TCI_TARGETING, &targeting)) {
        CThing* target = targeting->GetPBestEnemyCreatureForAttack();
        if (target && !target->IsDead() && NCreatureAI::IsWillingToAttackTarget(&PBrain->GetCreature(), target)) {
            const CTCPerceiveThing* perceive;
            if (PBrain->GetCreature().PeekTC(TCI_PERCEIVE_THING, &perceive)) {
                if (perceive->GetPerceivedThing() == target) {
                    if (perceive->IsAwareOfThing()) {
                        long frames = perceive->GetFramesSinceDirectlyPerceivedThing();
                        if (frames != -1 && (float)frames < (float)CMainGameComponent::GetConstantFPS() * 15.0f) {
                            PEnemy = target;
                            return true;
                        }
                    }
                    return false;
                }
            }
            if (NCreatureAI::IsAwareOfThing(&PBrain->GetCreature(), target, true)) {
                const CIntelligentPointer<CThing>& enemy = target;   // the assignment written out: Fable.exe has it expanded here, VC7.1 would call operator= as above
                PEnemy.SetPItem(enemy.GetPItem());
                return true;
            }
        }
    }
    return false;
}
