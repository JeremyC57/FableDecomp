// CCreatureAction_MidAttackSide::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor: the implicit ~CCreatureAction_MidAttackSide
//   (CCombatActionBase::~CCombatActionBase 0x0062E900 or the base chain's destructor, expanded) then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCCreatureAction_MidAttackSide@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008B8760. Identity: slot 0 of vftable 0x0127AB3C (RTTI .?AVCCreatureAction_MidAttackSide@@).
// Name: Ego_d carved (one PDB, used as proven) ??_GCCreatureAction_MidAttackSide@@UAEPAXI@Z.
// Port + respell (agent BEH49, 2026-12-07, run uGA; landing beh48 ruling R48-3): was the made-up free __fastcall ?CCreatureAction_MidAttackSide_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_MidAttackSide@@HI@Z over a row-local struct;
//   now the member the compiler emits for the shared header class. Retail keeps this class's constructors out of line, so the row invents no inline
//   ctor: the unnamed-namespace helper copy-constructs through the implicit copy constructor (??0CCreatureAction_MidAttackSide@@QAE@ABV0@@Z, FableWin; the landed Clone row 0x008B8940
//   expands the same), whose vtable store emits the vtable and this ??_G (the helper is internal, no address). Defines and includes: those of the shared-header ctor row 0x008B8200 (the Clone row models the class locally).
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
#define FABLE_RETAIL_CCREATUREACTION_MIDATTACKSIDE_PROTOTYPE
#define FABLE_RETAIL_CCREATUREACTION_MIDATTACKSIDE_CTOR
#define FABLE_RETAIL_CCREATUREACTION_MIDATTACKSIDE_OVERRIDES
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
#include "engine/CCreatureAction_MidAttackSide.h"

namespace {
CCreatureActionBase* EmitMidAttackSideDeletingDestructor(const CCreatureAction_MidAttackSide& source)
{
    return new CCreatureAction_MidAttackSide(source);
}
}
