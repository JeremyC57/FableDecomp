// CCombatActionBase::GetAnimationTransitionInTime() const -- the transition-in time of the action's animation entry: its
//   CAnimComponentTransitionInTime component (CAnimationEntry::GetComponent<T> 0x005E0280, out of line), the component's TransitionInTime (+8)
// Leaf: ?GetAnimationTransitionInTime@CCombatActionBase@@UBEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008571A0. Identity: the CCombatActionBase override (Ego_r.pdb / FableWin.pdb
//   ?GetAnimationTransitionInTime@CCombatActionBase@@UBEJXZ, public virtual const, returns long); the PDB-shaped name the tracker's T3 line
//   asked for (OPEN.tsv: emit ...UBEJXZ).
// Name (NF529, 2026-11-30, item 1): was ?GetAnimationTransitionInTime@CCombatActionBase@@QAEHXZ on a row-local model (`char pad[0x74]; Sub74*
//   m_sub` with the entry read raw); now the header class (engine/CCombatActionBase.h FABLE_RETAIL_CCOMBATACTIONBASE_MELEE branch, whose
//   FABLE_RETAIL_CCOMBATACTIONBASE_SCREAMER_VTABLE_PASS27 declares the override; PAnimEntry +0x74 the CCountedPointer<CAnimationEntry> of
//   engine/CCreatureActionBase.h; engine/CAnimComponentTransitionInTime.h TransitionInTime +8), the macro set of the landed 0x00859EF0
//   (CCombatActionBase::OnAnimationLoaded) minus its body-only opt-ins; no header edit. The callee keeps its HEAD spelling
//   ??$GetComponent@VCAnimComponentTransitionInTime@@@CAnimationEntry@@QBEXPAPBVCAnimComponentTransitionInTime@@@Z (declaration only).
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_OUTOFLINE
#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCREATUREACTIONBASE_ACCESSORS
#define FABLE_RETAIL_CCREATUREACTIONBASE_PEEKTHINGSEARCHTOOLS
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_OWN_VIRTUALS
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_ENVIRONMENT
#define FABLE_RETAIL_CENVIRONMENT
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CANIMATIONENTRY_GETCOMPONENT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_GET
#define FABLE_RETAIL_ANIMCOMPONENT
#define FABLE_RETAIL_CCOMBATABILITY
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CTCCOMBAT
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_ANGLE_BODIES
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CCOMBATACTIONBASE_SCREAMER_VTABLE_PASS27
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CDefPointer.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CAnimationEntry.h"
#include "engine/CAnimComponentTransitionInTime.h"

long CCombatActionBase::GetAnimationTransitionInTime() const
{
    const CAnimComponentTransitionInTime* component;
    PAnimEntry->GetComponent(&component);
    return component->TransitionInTime;
}
