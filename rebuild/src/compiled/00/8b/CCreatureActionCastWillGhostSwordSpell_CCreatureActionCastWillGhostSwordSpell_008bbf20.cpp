// Leaf: ??0CCreatureAction_CastWillGhostSwordSpell@@QAE@AAVCThingCreatureBase@@@Z
// CCreatureAction_CastWillGhostSwordSpell::CCreatureAction_CastWillGhostSwordSpell(CThingCreatureBase&) -- will-spell combat action (action code 150, silent sound pair), spell level 0, animation "ST_CAST_SUMMON_GHOST_SWORD"
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008BBF20, length 106 bytes, `ret 4`. Vtable 0x0127CE7C.
// Callees: CCombatActionBase::CCombatActionBase(owner, actionCode, const CSoundPair&) @ 0x00858030,
//          CCharString::CCharString(const char*, long) @ 0x0099EBF0, CCombatActionBase::SetCombatAnimation @ 0x008574D0
//          (manifest label "CTCInGameMenu::SetPDef" is propagated), CCharString::~CCharString @ 0x0099EAE0.
// Shape: the CSoundPair temporary zeroed by its inline constructor (immediate stores: no second zero use shares a
//   register before the call), SpellLevel initialised to 0 after the vtable store, then the scoped named animation
//   string (constructor pushes scheduled above the vtable store) and the setter.
// Layout: engine/CCreatureAction_CastWillGhostSwordSpell.h is the PDB build (SpellLevel at +0x12c); the retail
//   CCombatActionBase is 0x114 bytes, so SpellLevel sits at +0x114 and the header is not used.
// Naming (NF457, r454b): the constructor takes `CThingCreatureBase&`, ??0CCreatureAction_CastWillGhostSwordSpell@@QAE@AAVCThingCreatureBase@@@Z as both PDB name sets (Ego_r + FableWin) spell it (was ??0CCreatureAction_CastWillGhostSwordSpell@@QAE@PAVCThingCreatureBase@@@Z); a reference passes the same pointer, so the object is unchanged.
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
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_CASTWILLGHOSTSWORDSPELL_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_CASTWILLGHOSTSWORDSPELL_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_CastWillGhostSwordSpell.h"
CCreatureAction_CastWillGhostSwordSpell::CCreatureAction_CastWillGhostSwordSpell(CThingCreatureBase& owner)
    : CCombatActionBase(owner, 150, CSoundPair())
    , SpellLevel(0)
{
    {
        CCharString name("ST_CAST_SUMMON_GHOST_SWORD", -1);
        SetCombatAnimation(name);
    }
}
