// Leaf: ??0CCreatureAction_BlockRespond@@QAE@AAVCThingCreatureBase@@0J@Z
// CCreatureAction_BlockRespond::CCreatureAction_BlockRespond(CThingCreatureBase& creature, CThingCreatureBase& target, long param) -- block-base constructor with the action id 0x96, two flags (+0x124, +0x131) cleared, then the vtable
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00855B50, length 64 bytes.
// Callees: CCreatureAction_BlockBase::CCreatureAction_BlockBase(CThingCreatureBase*, CThingCreatureBase*, long, long) @ 0x00855AF0.
// Vtable 0x01276084 (CCreatureAction_BlockRespond, rtti-vtables.tsv). Manifest label "CGameJoystickManager::CGameJoystickManager" is propagated.
// Shape: the third argument is pushed first (base's 4th), then the constant 0x96 (3rd), target, creature; the two byte stores from
// `xor al,al` sit before the vtable store = initialiser-list members. The retail object is 0x138 bytes (PDB 0x14c) so a
// local layout is used.
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's whole list.
#define FABLE_RETAIL_VT_CCREATUREACTION_BLOCKRESPOND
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
#define FABLE_RETAIL_CCREATUREACTION_BLOCKBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_BLOCKRESPOND_VIRTUAL_MODEL
#define FABLE_RETAIL_COMBAT_SETSTRUCK_PASS29
#define FABLE_RETAIL_CCREATUREACTION_BLOCKBASE_CONSTRUCTORS
#define FABLE_RETAIL_CCREATUREACTION_BLOCKRESPOND_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_BlockRespond.h"
CCreatureAction_BlockRespond::CCreatureAction_BlockRespond(CThingCreatureBase& creature, CThingCreatureBase& target, long blowStrength)
    : CCreatureAction_BlockBase(creature, target, 150, blowStrength)
    , UseHitPos(false)
    , FaceTargetAtStart(false)
{
}
