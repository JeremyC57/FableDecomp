from b3 import *
from b17 import JD
G=JD.replace('#define FABLE_RETAIL_CTCPHYSICSBASE\n#define FABLE_RETAIL_CAISTATEGROUP_JACKDRAGON\n','''#define FABLE_RETAIL_CTCENEMY_ARETHINGSENEMIES
#define FABLE_RETAIL_CTCPERCEIVETHING
#define FABLE_RETAIL_CTCPERCEIVETHING_AWARENESS
#define FABLE_RETAIL_CTCPERCEIVETHING_AWARE_CALLED
#define FABLE_RETAIL_NCREATUREAI_WILLING_TO_ATTACK
''').replace('#include "engine/CAIStateGroup_JackDragon.h"\n','')
INC='''#include "engine/CTCPerceiveThing.h"
#include "engine/CTCTargetingAI.h"
#include "engine/CTCEnemy.h"
#include "engine/NCreatureAI.h"
'''
GA=G.replace('#define FABLE_RETAIL_CTCPERCEIVETHING\n#define FABLE_RETAIL_CTCPERCEIVETHING_AWARENESS\n#define FABLE_RETAIL_CTCPERCEIVETHING_AWARE_CALLED\n','#define FABLE_RETAIL_CTCPERCEIVETHING_FLAT_GETPERCEIVEDTHING\n').replace('#include "engine/CAIBrain.h"','#include "engine/CAIStateGroupBase.h"\n#include "engine/CAIBrain.h"')
GB=G.replace('#define FABLE_RETAIL_CTCENEMY_ARETHINGSENEMIES\n','').replace('#define FABLE_RETAIL_CTCPERCEIVETHING\n#define FABLE_RETAIL_CTCPERCEIVETHING_AWARENESS\n#define FABLE_RETAIL_CTCPERCEIVETHING_AWARE_CALLED\n','#define FABLE_RETAIL_CTCPERCEIVETHING_SMELL\n#define FABLE_RETAIL_CTCPERCEIVETHING_GETFRAMESSINCEDIRECTLYPERCEIVEDTHING_INLINE\n#define FABLE_RETAIL_SEEK_ENEMY_UPDATE_PASS29\n')
wr('0093c4e0','''// CAIStateGroup_StealthSeekEnemy::IsStillRunnable(const CTCPerceiveThing& perceive) const -- the enemy lives, is the thing perceived and seen or known, is a valid target, is an enemy of the creature, and the creature is willing to attack it
// Leaf: ?IsStillRunnable@CAIStateGroup_StealthSeekEnemy@@ABE_NABVCTCPerceiveThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0093C4E0, 275 bytes.
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50, CAIStateGroupBase::IsStopping 0x008FD010, CTCPerceiveThing::GetPerceivedThing 0x007446A0, CVectorMap::LowerBound 0x004365B0 (PeekTC expanded, 8), CTCTargetingAI::IsThingValidTarget
//   0x007F6170, CTCEnemy::AreThingsEnemies 0x0076D2F0, NCreatureAI::IsWillingToAttackTarget 0x008648A0.
// Classes: the shared headers; the state group is written here because engine/CAIStateGroup_StealthSeekEnemy.h does not declare the function.
'''+GA%''+INC.replace('#include "engine/CTCTargetingAI.h"\n','')+'''
class CTCTargetingAI { public: bool IsThingValidTarget(const CThing& thing) const; };   // component 8; 0x007F6170
class CAIStateGroup_StealthSeekEnemy : public CAIStateGroupBase {
    CIntelligentPointer<CThing> PEnemy;                               // +0x14
    bool IsStillRunnable(const CTCPerceiveThing& perceive) const;     // private in Ego_r.pdb
};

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
}''')
t=ro('0093b740')
wr('0093b740','''// CAIStateGroup_SeekEnemy::IsRunnable() -- runnable for a living target the creature is willing to attack: when it is the perceived thing, the creature must be aware of it and have perceived it within 15 seconds; otherwise the creature must be
//   aware of it. The target becomes the enemy
// Leaf: ?IsRunnable@CAIStateGroup_SeekEnemy@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0093B740, 356 bytes, slot 11 of the class table 0x0128B7C8.
// Callees: CVectorMap::LowerBound 0x004365B0 (PeekTC expanded, 8 and 0x34), CTCTargetingBase::GetPBestEnemyCreatureForAttack (slot 29), NCreatureAI::IsWillingToAttackTarget 0x008648A0 and IsAwareOfThing 0x008645E0, CTCPerceiveThing::GetPerceivedThing
//   0x007446A0 and IsAwareOfThing 0x00643B3B, CIntelligentPointer<CThing>'s constructor 0x004A96F0 and operator= 0x004A9760 (both called at the first site), CBaseIntelligentPointer.
// Data: CMainGameComponent::ConstantFPS 0x01375550.
// Classes: the shared headers.
'''+GB%'''#define FABLE_RETAIL_CAISTATEGROUP_SEEKENEMY_VIRTUAL_MODEL
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_DIRECT
'''+INC.replace('CTCTargetingAI.h','CTCTargetingBase.h').replace('#include "engine/CTCEnemy.h"\n','')+'''#include "engine/CMainGameComponent.h"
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
}''')
