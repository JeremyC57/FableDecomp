// CCreatureAction_CastStrengthMultiStrikeProper::CCreatureAction_CastStrengthMultiStrikeProper(CThingCreatureBase*, CThing*, long) -- targeted form: base CCombatActionBase(owner, target, 150, zeroed sound), SpellLevel, then the animation named by SPECIAL_ABILITIES_MULTI_STRIKE_DEF's Animations[SpellLevel - 1]
// Leaf: ??0CCreatureAction_CastStrengthMultiStrikeProper@@QAE@AAVCThingCreatureBase@@0J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008E6BB0, length 215 bytes (+ int3 padding), `ret 0Ch`. Vtable 0x012877A4.
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase*, CThing*, long, const CSoundPair&) 0x00857F30, CCharString ctor
// 0x0099EBF0 / dtor 0x0099EAE0 ("SPECIAL_ABILITIES_MULTI_STRIKE_DEF" @ 0x01235A9C), CGameDefinitionManager::Get() 0x0044C6B0 (twice),
// GetDefIndexFromName 0x009AD390, GetDef<CSpecialAbilitiesMultiStrikeDef> 0x007CD760, CDefStringTable::GetString 0x009D49B0 (global
// table @ 0x013CA828), SetCombatAnimation 0x008574D0; the def's virtual slot 1 on the last release.
// Shape: as CCreatureAction_CastStrengthMultiStrikeProper::Initialise 0x008E6690 (named def-name block, function-scope CDefPointer);
// the GetString result is a temporary argument of SetCombatAnimation; Animations[SpellLevel - 1] reads `[def+level*4+4Ch]`.
// Layout: SpellLevel at retail +0x114 (PDB +0x12c); Animations (CDefString[4]) at def +0x50 (Ego_r.pdb).
// B_SH_ANIMENTRY (2026-12-22): the row-local stand-ins the notes above mention are replaced by the shared headers; 0x007CD760 is called under the home row's own name. The constructor takes references, as in both PDBs.
#define FABLE_RETAIL_JACKDRAGON_NATIVE_ACTION_SLOTS_PASS27
#define FABLE_RETAIL_CCOMBATACTIONBASE_FRAMEUPDATE
#define FABLE_RETAIL_CCOMBATACTIONBASE_OWN_VIRTUALS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_TARGETCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_SETCOMBATANIMATION
#define FABLE_RETAIL_CCREATUREACTION_CASTSTRENGTHMULTISTRIKEPROPER_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_CASTSTRENGTHMULTISTRIKEPROPER_CTORS
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CSpecialAbilitiesMultiStrikeDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CSoundPair.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureAction_CastStrengthMultiStrikeProper.h"

CCreatureAction_CastStrengthMultiStrikeProper::CCreatureAction_CastStrengthMultiStrikeProper(CThingCreatureBase& creature, CThingCreatureBase& target, long spell_level)
    : CCombatActionBase(creature, target, 150, CSoundPair())
    , SpellLevel(spell_level)
{
    CDefPointer<const CSpecialAbilitiesMultiStrikeDef> def;
    long index = CGameDefinitionManager::Get().GetGlobalIndexFromClassIndex("SPECIAL_ABILITIES_MULTI_STRIKE_DEF", 1);
    CGameDefinitionManager::Get().GetDef(index, &def);
    SetCombatAnimation(def->Animations[SpellLevel].GetString());
}
