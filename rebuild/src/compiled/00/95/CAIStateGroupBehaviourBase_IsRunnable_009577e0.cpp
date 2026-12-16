// CAIStateGroupBehaviourBase::IsRunnable() -- reset target, check behavior predicate, and acquire perceived target.
// Leaf: ?IsRunnable@CAIStateGroupBehaviourBase@@UAE_NXZ
// Grade: RELOCATION_MATCH -- explicit reset temporary lifetime preserves retail target-address ordering.
// Naming (NF168, 2026-11-20): the perceived-thing getter 0x007446A0 is the real ?GetPerceivedThing@CTCPerceiveThing@@QBEPBVCThing@@XZ
//   (Ego_r.pdb / FableWin.pdb; engine/CTCPerceiveThing.h flat-branch opt-in FABLE_RETAIL_CTCPERCEIVETHING_FLAT_GETPERCEIVEDTHING), replacing the
//   CPerceptionMethods::GetThing stand-in (a struct derived from CTCPerceiveThing and a cast to it).
// Identity (P4A_E3C): self ?IsRunnable@CAIStateGroupBehaviourBase@@UAE_NXZ, slot 11 of CAIStateGroupBehaviourBase's vftable 0x0128C444 (and of
//   CAIStateGroup_MinionBehaviourSad's 0x0128D11C, which inherits it), in the Ego_r.pdb and FableWin.pdb name sets; declared by
//   engine/CAIStateGroupBehaviourBase.h (FABLE_RETAIL_CAISTATEGROUPBEHAVIOURBASE). Was the row-local ?IsRunnable@CBehaviourMethods@@QAE_NXZ on a
//   CBehaviourVirtualView / CBehaviourMethods model; the slot-15 CanRun of that view is the header's IsRunnableLeaf (slot 15: the base's 14
//   slots, then InitLeaf 14, IsRunnableLeaf 15). The +0x91 dead bit keeps the row's CThingRetailLife view.
#define FABLE_RETAIL_CTCPERCEIVETHING_FLAT_GETPERCEIVEDTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_DIRECT
#define FABLE_RETAIL_CTCPERCEIVETHING
#define FABLE_RETAIL_CTCPERCEIVETHING_AWARENESS
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBEHAVIOURBASE
#include "engine/CAIStateGroupBehaviourBase.h"
class CThing;

struct CThingRetailLife { unsigned char _beforeDead[0x91]; unsigned char Dead:1; };
bool CAIStateGroupBehaviourBase::IsRunnable() {
 {
 CIntelligentPointer<const CThing> empty(0);
 const CThing* item=empty.Get();
 PTargetThing.Set(item);
 }
 if (PTargetThing.Get() && !((CThingRetailLife*)PTargetThing.Get())->Dead &&
     IsRunnableLeaf()) {
  PTargetThing=PTCPerception->GetPerceivedThing();
  return true;
 }
 return false;
}
