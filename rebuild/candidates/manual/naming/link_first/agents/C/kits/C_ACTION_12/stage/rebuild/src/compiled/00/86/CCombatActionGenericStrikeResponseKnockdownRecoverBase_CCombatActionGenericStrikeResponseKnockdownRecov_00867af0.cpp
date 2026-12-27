// Leaf: ??0CCombatAction_GenericStrikeResponseKnockdownRecoverBase@@QAE@AAVCThingCreatureBase@@_N@Z
// CCombatAction_GenericStrikeResponseKnockdownRecoverBase::CCombatAction_GenericStrikeResponseKnockdownRecoverBase(CThingCreatureBase*, bool flip) -- base(owner, 250, zeroed CSoundPair), CanBeHit = false, Flip = flip
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00867AF0, length 60 bytes (+ int3 padding).
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&) @ 0x00858030.
// Vtable 0x01271BAC = CCombatAction_GenericStrikeResponseKnockdownRecoverBase (rtti-vtables.tsv).
// Members: CanBeHit (+0x114) and Flip (+0x115) carry the Ego_r.pdb names (there at +0x12c/+0x12d: the PDB
// build's CCombatActionBase is 0x12c bytes, retail's is 0x114, so engine/<Class>.h disagrees with the bytes
// and the layout is modelled locally). The second argument is read after the base call (`mov dl,[esp+14h]`).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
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
#define FABLE_RETAIL_CCOMBATACTION_KNOCKDOWNRECOVER
#define FABLE_RETAIL_CCOMBATACTION_KNOCKDOWNRECOVER_ALL_SLOTS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCombatAction_GenericStrikeResponseKnockdownRecoverBase.h"

CCombatAction_GenericStrikeResponseKnockdownRecoverBase::CCombatAction_GenericStrikeResponseKnockdownRecoverBase(CThingCreatureBase& owner, bool flip)
    : CCombatActionBase(owner, 250, CSoundPair()), CanBeHit(false), Flip(flip)
{
}