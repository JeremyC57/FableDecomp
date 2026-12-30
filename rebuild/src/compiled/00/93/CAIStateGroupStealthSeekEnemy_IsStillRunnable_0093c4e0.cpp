// CAIStateGroup_StealthSeekEnemy::IsStillRunnable(const CTCPerceiveThing& perceive) const -- the enemy lives, is the thing perceived and seen or known, is a valid target, is an enemy of the creature, and the creature is willing to attack it
// Leaf: ?IsStillRunnable@CAIStateGroup_StealthSeekEnemy@@ABE_NABVCTCPerceiveThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0093C4E0, 275 bytes.
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50, CAIStateGroupBase::IsStopping 0x008FD010, CTCPerceiveThing::GetPerceivedThing 0x007446A0, CVectorMap::LowerBound 0x004365B0 (PeekTC expanded, 8), CTCTargetingAI::IsThingValidTarget
//   0x007F6170, CTCEnemy::AreThingsEnemies 0x0076D2F0, NCreatureAI::IsWillingToAttackTarget 0x008648A0.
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
#define FABLE_RETAIL_CAISTATEGROUP_STEALTHSEEKENEMY_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_STEALTHSEEKENEMY_IMPLICIT_CTOR
#define FABLE_RETAIL_CAISTATEGROUP_STEALTHSEEKENEMY_SEEK
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CTCTARGETINGAI_ATTACK
#define FABLE_RETAIL_CTCENEMY_ARETHINGSENEMIES
#define FABLE_RETAIL_CTCPERCEIVETHING_FLAT_GETPERCEIVEDTHING
#define FABLE_RETAIL_NCREATUREAI_WILLING_TO_ATTACK
#include "engine/CThing.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CTCPerceiveThing.h"
#include "engine/CTCEnemy.h"
#include "engine/NCreatureAI.h"
#include "engine/CTargetingDef.h"
#include "engine/CTCTargetingAI.h"
#include "engine/CAIStateGroup_StealthSeekEnemy.h"

bool CAIStateGroup_StealthSeekEnemy::IsStillRunnable(const CTCPerceiveThing& perceive) const
{
    if (PEnemy.Get() && !PEnemy->IsDead() && !IsStopping()) {
        if (perceive.ExtendedLineOfSight || perceive.AwarenessTimer != 0.0f) {
            CThing* enemy = PEnemy.Get();
            if (perceive.GetPerceivedThing() == enemy) {
                const CTCTargetingAI* targeting;
                if (GetCreature().PeekTC(TCI_TARGETING, &targeting) && targeting->IsThingValidTarget(*PEnemy.Get()))
                    return CTCEnemy::AreThingsEnemies(*PEnemy.Get(), GetCreature()) && NCreatureAI::IsWillingToAttackTarget(&GetCreature(), PEnemy.Get());
            }
        }
    }
    return false;
}
