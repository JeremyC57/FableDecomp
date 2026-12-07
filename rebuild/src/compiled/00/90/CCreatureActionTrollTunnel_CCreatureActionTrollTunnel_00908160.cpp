// CCreatureAction_TrollTunnel::CCreatureAction_TrollTunnel(CThingCreatureBase&) -- the out-of-line constructor: CCreatureAction_TrollWhackGroundBase(creature), the vtable, then SetCombatAnimation("TUNNEL")
// Leaf: ??0CCreatureAction_TrollTunnel@@QAE@AAVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00908160, 90 bytes, thiscall; vtable 0x0128E504.
// Name: FableWin.pdb only (one PDB, used as proven; 0x02B41E00) ??0CCreatureAction_TrollTunnel@@QAE@AAVCThingCreatureBase@@@Z (public, user-declared).
// Callees: ??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@JABVCSoundPair@@@Z 0x00858030 (through the inline CCreatureAction_TrollWhackGroundBase ctor),
//   CCharString::CCharString(const char*, long) 0x0099EBF0, ?SetCombatAnimation@CCombatActionBase@@QAEXABVCCharString@@@Z 0x008574D0, CCharString::~CCharString 0x0099EAE0.
// Port + respell (agent BEH48, 2026-12-07, run uAC2): was the pointer form ??0CCreatureAction_TrollTunnel@@QAE@PAVCThingCreatureBase@@@Z over a row-local
//   class; now the PDB reference form on the shared action header (FABLE_RETAIL_CCREATUREACTION_TROLLTUNNEL_VIRTUAL_MODEL + _CTOR, the declaration-only opt-in
//   of run uON4) defined out of line, as the BEH46 uOC row 0x008BFBE0. The callers already bind this spelling (landing beh47 ruling 2: split_fixable until this port).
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
#define FABLE_RETAIL_CCREATUREACTION_TROLLWHACKGROUNDBASE_CLASS
#define FABLE_RETAIL_CCREATUREACTION_TROLLWHACKGROUNDBASE_INLINE_CTOR
#define FABLE_RETAIL_CCREATUREACTION_TROLLTUNNEL_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_TROLLTUNNEL_CTOR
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
#include "engine/CCreatureAction_TrollTunnel.h"

CCreatureAction_TrollTunnel::CCreatureAction_TrollTunnel(CThingCreatureBase& creature)
    : CCreatureAction_TrollWhackGroundBase(creature)
{
    CCharString name("TUNNEL");
    SetCombatAnimation(name);
}
