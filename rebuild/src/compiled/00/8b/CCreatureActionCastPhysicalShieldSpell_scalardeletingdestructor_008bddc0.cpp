// CCreatureAction_CastPhysicalShieldSpell::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor: the implicit ~CCreatureAction_CastPhysicalShieldSpell
//   (CCombatActionBase::~CCombatActionBase 0x0062E900 or the base chain's destructor, expanded) then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCCreatureAction_CastPhysicalShieldSpell@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008BDDC0. Identity: slot 0 of vftable 0x0127BDCC (RTTI .?AVCCreatureAction_CastPhysicalShieldSpell@@).
// Name: FableWin 0x02A18890 (one PDB, used as proven) ??_GCCreatureAction_CastPhysicalShieldSpell@@UAEPAXI@Z.
// Port + respell (agent BEH50, 2026-12-07, run uSG; landing beh48 ruling R48-3): was the made-up free __fastcall ?CCreatureAction_CastPhysicalShieldSpell_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_CastPhysicalShieldSpell@@HI@Z over a row-local struct;
//   now the member the compiler emits for the shared header class (engine/CCreatureAction_CastPhysicalShieldSpell.h, uPS's `_OVERRIDES`). The row invents no
//   inline ctor: the unnamed-namespace helper copy-constructs through the implicit copy constructor (??0CCreatureAction_CastPhysicalShieldSpell@@QAE@ABV0@@Z,
//   Ego_r + FableWin; retail 0x008BE430, called by the landed Clone row 0x008BE400; the helper calls it out of line, and the TU's pick-any copy is pk_all EQ
//   to 0x008BE430, evidence/pk_eq_lines.tsv), whose vtable store emits the vtable and this ??_G (the helper is internal,
//   no address). Defines and includes: those of the shared-header ctor row 0x008BB6F0 (the Clone row models the class locally).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_MAZE_DEFENSIVE_MELEE_PASS27
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_COPYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_FRAMEUPDATE
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_CCOMBATACTIONBASE_FINISHACTION
#define FABLE_RETAIL_CCOMBATACTIONBASE_ONANIMATIONLOADED
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_OWN_VIRTUALS
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_TARGETCTOR
#define FABLE_RETAIL_CCREATUREACTION_CASTPHYSICALSHIELD
#define FABLE_RETAIL_CCREATUREACTION_CASTPHYSICALSHIELD_CTOR
#define FABLE_RETAIL_CCREATUREACTION_CASTPHYSICALSHIELDSPELL_RTTI_DECLS
#define FABLE_RETAIL_CCREATUREACTION_CASTPHYSICALSHIELD_OVERRIDES
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CSoundPair.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CCreatureAction_CastPhysicalShieldSpell.h"

namespace {
CCreatureActionBase* EmitCastPhysicalShieldSpellDeletingDestructor(const CCreatureAction_CastPhysicalShieldSpell& source)
{
    return new CCreatureAction_CastPhysicalShieldSpell(source);
}
}
