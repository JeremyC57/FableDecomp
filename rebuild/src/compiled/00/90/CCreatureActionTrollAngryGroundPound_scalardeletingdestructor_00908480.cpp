// CCreatureAction_TrollAngryGroundPound::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor: the implicit ~CCreatureAction_TrollAngryGroundPound
//   (CCombatActionBase::~CCombatActionBase 0x0062E900 or the base chain's destructor, expanded) then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCCreatureAction_TrollAngryGroundPound@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00908480. Identity: slot 0 of vftable 0x0128E23C (RTTI .?AVCCreatureAction_TrollAngryGroundPound@@).
// Name: Ego_d carved (one PDB, used as proven) ??_GCCreatureAction_TrollAngryGroundPound@@UAEPAXI@Z.
// Port + respell (agent BEH49, 2026-12-07, run uTG; landing beh48 ruling R48-3; its slot 3 PerformAction 0x008C63A0 is ported in this run): was the made-up free __fastcall ?CCreatureAction_TrollAngryGroundPound_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_TrollAngryGroundPound@@HI@Z over a row-local struct;
//   now the member the compiler emits for the shared header class. Retail keeps this class's constructors out of line, so the row invents no inline
//   ctor: the unnamed-namespace helper copy-constructs through the implicit copy constructor (??0CCreatureAction_TrollAngryGroundPound@@QAE@ABV0@@Z, FableWin; the landed Clone row 0x00908750
//   expands the same), whose vtable store emits the vtable and this ??_G (the helper is internal, no address). Defines and includes: the Clone row's.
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
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CCREATUREACTION_TROLLANGRYGROUNDPOUND_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_TROLLWHACKGROUNDBASE_CLASS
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
#include "engine/CCreatureAction_TrollAngryGroundPound.h"

namespace {
CCreatureActionBase* EmitTrollAngryGroundPoundDeletingDestructor(const CCreatureAction_TrollAngryGroundPound& source)
{
    return new CCreatureAction_TrollAngryGroundPound(source);
}
}
