// Leaf: ??0CCreatureAction_CastTimeSpell@@QAE@AAVCThingCreatureBase@@_NABVCCharString@@@Z
// CCreatureAction_CastTimeSpell::CCreatureAction_CastTimeSpell(CThingCreatureBase&, bool, const CCharString&) -- base CCombatActionBase(owner, 150, zeroed CSoundPair), Activate from the argument, own vtable, then the animation name handed to the base setter
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008CDEF0, length 80 bytes.
// Callees: CCombatActionBase::CCombatActionBase @ 0x00858030, CCombatActionBase::SetCombatAnimation @ 0x008574D0 (propagated
// manifest label "CTCInGameMenu::SetPDef"; every call site of the landed family passes an animation name).
// Vtable 0x01283E4C (rtti-vtables.tsv). Retail CCombatActionBase is 0x114 bytes (PDB 0x12c), so this class's
// members sit at +0x114.. (PDB +0x12c..) in the shared class; member names are the Ego_r.pdb names.
// `ret 0Ch`: three arguments; the name reference is pushed from its slot after the base call.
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
#define FABLE_RETAIL_CCREATUREACTION_CASTTIMESPELL_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_CASTTIMESPELL_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_CastTimeSpell.h"
CCreatureAction_CastTimeSpell::CCreatureAction_CastTimeSpell(CThingCreatureBase& owner, bool activate, const CCharString& animation)
    : CCombatActionBase(owner, 150, CSoundPair())
    , Activate(activate)
{
    SetCombatAnimation(animation);
}
