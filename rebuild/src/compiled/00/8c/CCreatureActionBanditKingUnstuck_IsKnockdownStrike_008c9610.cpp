// CCreatureAction_BanditKingUnstuck::IsKnockdownStrike() const -- the flag Knockdown
// Leaf: ?IsKnockdownStrike@CCreatureAction_BanditKingUnstuck@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008C9610, 7 bytes, thiscall; a slot of the class table 0x01281D9C (RTTI .?AVCCreatureAction_BanditKingUnstuck@@).
// Layout: Knockdown +0x114 (the PDB class is 0x18 bytes longer in front: its containers are 4 bytes wider there).
// Class (account C, 2026-12-25): the shared headers in place of the local class.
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
#define FABLE_RETAIL_CCREATUREACTION_BANDITKINGUNSTUCK_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_BANDITKINGUNSTUCK_NATURAL
#define FABLE_RETAIL_VT_CCREATUREACTION_BANDITKINGUNSTUCK
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_BanditKingUnstuck.h"
bool CCreatureAction_BanditKingUnstuck::IsKnockdownStrike() const
{
    return Knockdown;
}
