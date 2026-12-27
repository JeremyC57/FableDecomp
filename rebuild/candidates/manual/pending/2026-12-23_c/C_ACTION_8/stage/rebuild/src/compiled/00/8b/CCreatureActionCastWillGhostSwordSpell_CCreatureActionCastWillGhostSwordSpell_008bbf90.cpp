// CCreatureAction_CastWillGhostSwordSpell::CCreatureAction_CastWillGhostSwordSpell(CThingCreatureBase& creature, long spellLevel) -- CCombatActionBase(creature, 150, zeroed CSoundPair), SpellLevel, then the combat animation "ST_CAST_SUMMON_GHOST_SWORD"
// Leaf: ??0CCreatureAction_CastWillGhostSwordSpell@@QAE@AAVCThingCreatureBase@@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008bbf90, 100 bytes, thiscall, `ret 8`.
// Identity (proven): it stores vtable 0x0127CE7C (RTTI .?AVCCreatureAction_CastWillGhostSwordSpell@@) after the CCombatActionBase constructor 0x00858030; Ego_r.pdb ??0CCreatureAction_CastWillGhostSwordSpell@@QAE@AAVCThingCreatureBase@@J@Z; Ego_r.pdb member SpellLevel (the last field; retail +0x114); animation literal 0x0127CFC0 "ST_CAST_SUMMON_GHOST_SWORD".
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&) 0x00858030, CCharString::CCharString(
//   const char*, long) 0x0099EBF0, CCombatActionBase::SetCombatAnimation(const CCharString&) 0x008574D0, ~CCharString 0x0099EAE0.
// Shape (family L091): the family L076 constructor with the one-creature base constructor and the member initialiser stored after
//   the vtable (retail +0x114, the class's only own member).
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
CCreatureAction_CastWillGhostSwordSpell::CCreatureAction_CastWillGhostSwordSpell(CThingCreatureBase& creature, long value)
    : CCombatActionBase(creature, 150, CSoundPair()), SpellLevel(value)
{
    {
        CCharString name("ST_CAST_SUMMON_GHOST_SWORD", -1);
        SetCombatAnimation(name);
    }
}
