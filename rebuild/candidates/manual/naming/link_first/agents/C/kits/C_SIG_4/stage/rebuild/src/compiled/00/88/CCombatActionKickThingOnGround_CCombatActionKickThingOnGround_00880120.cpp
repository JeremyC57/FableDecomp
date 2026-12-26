// CCombatAction_KickThingOnGround::CCombatAction_KickThingOnGround(const CCombatAction_KickThingOnGround&) -- copy constructor
// Leaf: ??0CCombatAction_KickThingOnGround@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00880120, 112 bytes. Called by Clone @ 0x008800F0.
// Callees: CCombatActionBase::CCombatActionBase(const CCombatActionBase&) @ 0x0062F3B0.
// Shape: base copy constructor first, then this class's vtable 0x01277D3C, then the seven members copied
// in declaration order one register at a time (eax/ecx/edx rotation): MoveToPos (C3DVector, +0x114),
// Movement (C3DVector, +0x120) and MaxRunningSpeed (+0x12c). Retail sizeof = 0x130; the PDB header
// (sizeof 0x148) places the same members 0x18 bytes higher because the retail CCombatActionBase is
// 0x18 bytes narrower. The vectors copy word by word through eax/ecx/edx (the inline copy constructor of C3DVector).
// Class (account C, 2026-12-26): the shared headers in place of the local copies; the class table has retail's 81 slots.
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
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#define FABLE_RETAIL_CCOMBATACTION_KICKTHINGONGROUND_VIRTUAL_MODEL
#define FABLE_RETAIL_CCOMBATACTION_KICKTHINGONGROUND_COPY_CTOR
#define FABLE_RETAIL_CCOMBATACTION_KICKTHINGONGROUND_VECTOR_MEMBERS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCombatAction_KickThingOnGround.h"
CCombatAction_KickThingOnGround::CCombatAction_KickThingOnGround(const CCombatAction_KickThingOnGround& other)
    : CCombatActionBase(other)
    , MoveToPos(other.MoveToPos)
    , Movement(other.Movement)
    , MaxRunningSpeed(other.MaxRunningSpeed)
{
}
