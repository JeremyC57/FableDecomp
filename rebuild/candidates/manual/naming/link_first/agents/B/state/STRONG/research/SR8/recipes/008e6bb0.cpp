// Leaf: ??0CCreatureAction_CastStrengthMultiStrikeProper@@QAE@AAVCThingCreatureBase@@0J@Z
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
