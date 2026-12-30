// CCombatActionBase::Initialise() -- clears the values of the last strike, plays the animation that the creature picks from the candidates, runs the base Initialise and, for a strike action, moves the creature's combo chain on
// Leaf: ?Initialise@CCombatActionBase@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00857520, 145 bytes; virtual slot 12.
// Name: Ego_r.pdb and FableWin.pdb. The debug build (FableWin 0x02827A90) calls SetupCombatAnimation; the compiler expanded it here (it is a member of the same file).
// Every class but the ones named here comes from the shared headers.
#define FABLE_RETAIL_CCREATUREACTIONBASE_PRIORITYCTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_CLEARCOMBATACTIONVARIABLES
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_DIRECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCCOMBAT
#define FABLE_RETAIL_CTCCOMBAT_SETNEXTCOMBOCHAINPOS_DECL
#define FABLE_RETAIL_CCOMBATABILITY
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_POSSIBLECOMBATANIMS
#define FABLE_RETAIL_CTHINGCREATUREBASE_COMBATANIM
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCREATUREACTIONBASE_SETANIMATION
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_COPYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_PRIORITYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_OWN_VIRTUALS
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_TARGETCTOR
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CSoundPair.h"
#include "engine/CTCCombat.h"

void CCombatActionBase::Initialise()
{
    ClearCombatActionVariables();
    long index = PCreature->GetAppropriateCombatAnimationFromList(CombatAnimations);   // SetupCombatAnimation, expanded by the compiler
    SetAnimation(*CombatAnimations[index], -1.0f, 1.0f);
    CCreatureActionBase::Initialise();
    if (IsStrikeAction()) {
        CTCCombat* combat;
        if (PCreature->GetTC(TCI_COMBAT, &combat))
            combat->SetNextComboChainPos(*this);
    }
}
