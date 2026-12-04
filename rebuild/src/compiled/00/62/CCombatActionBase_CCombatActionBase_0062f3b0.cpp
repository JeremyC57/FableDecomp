// Leaf: ??0CCombatActionBase@@QAE@ABV0@@Z
#define FABLE_RETAIL_INTERRUPTABLE_AUTOTURN_PASS30
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCREATUREACTIONBASE_COPYCTOR
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CTORS_PASS22
#define FABLE_RETAIL_STLP_LIST_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#include "engine/CThingCreatureBase.h"
#include "engine/CMeleeCombatAbilityDef.h"
#include "engine/CCombatActionBase.h"

namespace std {
template<> list<CCountedPointer<CCombatActionBase::CStrikeEvent> >::list(const list& other);
}

CCombatActionBase::CCombatActionBase(const CCombatActionBase& other)
    : CCreatureActionBase(other),
      PTarget(other.PTarget),
      PCameraPoint(other.PCameraPoint),
      PMeleeAbilityDef(other.PMeleeAbilityDef),
      StrikeEvents(other.StrikeEvents),
      LastStrikeEventEndTime(other.LastStrikeEventEndTime),
      StrikeEventInterruptTime(other.StrikeEventInterruptTime),
      StrikeEventResetComboTime(other.StrikeEventResetComboTime),
      MovementEventInterruptFrame(other.MovementEventInterruptFrame),
      StrikeSpeedVariationStartTime(other.StrikeSpeedVariationStartTime),
      StrikeSpeedVariationEndTime(other.StrikeSpeedVariationEndTime),
      HasStrikeEventInterrupt(other.HasStrikeEventInterrupt),
      HasStrikeEventResetCombo(other.HasStrikeEventResetCombo),
      HasMovementEventInterrupt(other.HasMovementEventInterrupt),
      StrikeEventInterruptActive(other.StrikeEventInterruptActive),
      MovementEventInterruptActive(other.MovementEventInterruptActive),
      PreferredFinalPosSet(other.PreferredFinalPosSet),
      HasPerformAction(other.HasPerformAction),
      SentMissedEvent(other.SentMissedEvent),
      HasResetMeleeCombatAbilityEffects(other.HasResetMeleeCombatAbilityEffects),
      LastAnimStage(other.LastAnimStage),
      HitThing(other.HitThing),
      HitCreature(other.HitCreature),
      FrameUpdatePauseFrames(other.FrameUpdatePauseFrames),
      CombatAnimations(other.CombatAnimations),
      ActiveStrikeEventIndex(other.ActiveStrikeEventIndex),
      LastWeaponUsedInStrike(other.LastWeaponUsedInStrike),
      PreferredMovementVector(other.PreferredMovementVector)
{
}
