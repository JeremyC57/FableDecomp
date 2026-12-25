// CCreatureAction_TentacleStrikeGetHit::CCreatureAction_TentacleStrikeGetHit() -- the CCombatActionBase base built for type 150, then this class's vtable
// Leaf: ??0CCreatureAction_TentacleStrikeGetHit@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008CF8F0, 23 bytes, thiscall, plain `ret`, returns this.
// Identity (proven): stores vtable 0x01285184 (RTTI .?AVCCreatureAction_TentacleStrikeGetHit@@ : CCombatActionBase ...); FableWin.pdb ??0CCreatureAction_TentacleStrikeGetHit@@QAE@XZ; its caller is the action factory 0x006F5C10; the action type 150 goes to the landed CCombatActionBase(long) 0x00857E40 (bound public; Ego_r.pdb has it protected).
// Callees: CCombatActionBase::CCombatActionBase(long) 0x00857E40.
// Shape (family K092, representative 0x0044C535): the base call with the constant pushed, the vtable store (size TU).
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's whole list.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CCREATUREACTION_TENTACLESTRIKEGETHIT_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_TENTACLESTRIKEGETHIT_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_TentacleStrikeGetHit.h"
inline void DefineCopy(const CCreatureAction_TentacleStrikeGetHit& a) { CCreatureAction_TentacleStrikeGetHit b(a); }   // Fidelity: scaffolding, not retail; unused: its first use of the class table gives the deleting destructor speed mode, as in Fable.exe (0x008CFB20)
#pragma optimize("s", on)
CCreatureAction_TentacleStrikeGetHit::CCreatureAction_TentacleStrikeGetHit()
    : CCombatActionBase(150)
{
}
#pragma optimize("", on)
