// CAIStateGroup_SeekEnemy::IsStillRunnable() const -- the remembered enemy is still worth seeking: alive, still the targeting component's
//   best enemy, one the creature is willing to attack, and either perceived directly within 15 seconds' worth of frames or otherwise known.
// Leaf: ?IsStillRunnable@CAIStateGroup_SeekEnemy@@ABE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0093B8B0, 319 bytes, __thiscall.
// Port (agent BEH30, 2026-12-06; T3 nf437): the row-local CAIStateGroup_SeekEnemyAccess / CThingNativeState / CTCPerceiveThingAccess / CInterfaceMap
//   models and the FABLE_FORCEINLINE GetTargetFromSlot29 helper replaced by the shared headers, as the landed same-class Update 0x0093B9F0.
//   - Self: Ego_r.pdb + FableWin.pdb ?IsStillRunnable@CAIStateGroup_SeekEnemy@@ABE_NXZ (private const; was the made-up
//     ?IsStillRunnable@CAIStateGroup_SeekEnemyAccess@@QAE_NXZ), declared by engine/CAIStateGroup_SeekEnemy.h FABLE_RETAIL_SEEK_ENEMY_UPDATE_PASS29.
//   - The creature is read once (PBrain->Creature); TCI_PERCEIVE_THING (0x34, the out pointer zeroed first: `xor ebx,ebx`) and TCI_TARGETING
//     (8, left unset on a miss) through CThing::PeekTC (const LowerBound 0x004365B0); slot 29 (+0x74) of the targeting component is
//     ?GetPBestEnemyCreatureForAttack@CTCTargetingBase@@UBEPAVCThingCreatureBase@@XZ.
//   - 0x008648A0 ?IsWillingToAttackTarget@NCreatureAI@@YI_NPBVCThingAICreature@@PBVCThing@@@Z, 0x008645E0
//     ?IsAwareOfThing@NCreatureAI@@YI_NPBVCThingAICreature@@PBVCThing@@_N@Z (engine/NCreatureAI.h); 0x007446A0
//     ?GetPerceivedThing@CTCPerceiveThing@@QBEPBVCThing@@XZ and 0x00643B3B ?IsAwareOfThing@CTCPerceiveThing@@QBE_NXZ out of line; the +0x1C read is
//     FableWin's inline ?GetFramesSinceDirectlyPerceivedThing@CTCPerceiveThing@@QBEJXZ (add-only
//     FABLE_RETAIL_CTCPERCEIVETHING_GETFRAMESSINCEDIRECTLYPERCEIVEDTHING_INLINE).
//   - The made-up global ?g_TargetPerceptionFrameScale@@3MA (0x012925B8) is the float literal 15.0f (0x41700000 in .rdata: __real@41700000);
//     the frame rate is ?GetConstantFPS@CMainGameComponent@@SIJXZ (inline, ConstantFPS 0x01375550).
#define FABLE_RETAIL_SEEK_ENEMY_UPDATE_PASS29
#define FABLE_RETAIL_CAISTATEGROUP_SEEKENEMY_VIRTUAL_MODEL
#define FABLE_RETAIL_CTCPERCEIVETHING_GETFRAMESSINCEDIRECTLYPERCEIVEDTHING_INLINE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_NCREATUREAI_WILLING_TO_ATTACK
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CTCPERCEIVETHING_SMELL
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CTCBase.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CTCPerceiveThing.h"
#include "engine/CTCTargetingBase.h"
#include "engine/CMainGameComponent.h"
#include "engine/NCreatureAI.h"
#include "engine/ThingAlive.h"
#include "engine/CAIStateGroup_SeekEnemy.h"

bool CAIStateGroup_SeekEnemy::IsStillRunnable() const
{
    const CThingAICreature& creature = GetCreature();
    const CTCPerceiveThing* perception = 0;
    creature.PeekTC(TCI_PERCEIVE_THING, &perception);
    const CTCTargetingBase* targeting;
    creature.PeekTC(TCI_TARGETING, &targeting);
    if (IS_THING_ALIVE(PEnemy)) {
        CThing* target = targeting->GetPBestEnemyCreatureForAttack();
        if (PEnemy.Get() == target) {
            if (NCreatureAI::IsWillingToAttackTarget(&GetCreature(), PEnemy.Get())) {
                const CThing* perceived = perception->GetPerceivedThing();
                if (PEnemy.Get() == perceived && perception->IsAwareOfThing()) {
                    long frames = perception->GetFramesSinceDirectlyPerceivedThing();
                    if (frames != -1 && (float)frames < CMainGameComponent::GetConstantFPS() * 15.0f)
                        return true;
                } else {
                    if (NCreatureAI::IsAwareOfThing(&GetCreature(), PEnemy.Get(), true))
                        return true;
                }
            }
        }
    }
    return false;
}
