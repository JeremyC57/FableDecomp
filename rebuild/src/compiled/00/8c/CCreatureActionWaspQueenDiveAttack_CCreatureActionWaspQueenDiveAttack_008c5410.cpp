// CCreatureAction_WaspQueenDiveAttack::CCreatureAction_WaspQueenDiveAttack(CThingCreatureBase& creature,CThingCreatureBase& enemy) -- select the combat sound pair and animation.
// Leaf: ??0CCreatureAction_WaspQueenDiveAttack@@QAE@AAVCThingCreatureBase@@0@Z
// Identity: proven; own RTTI 01281304 and exact PDB ctor; base00857F30; protected GetSoundPair008561A0 and SetCombatAnimation008574D0 exact PDB names; own animation literal DIVE_ATTACK and null sound name.
// Signature audit: original CCharString(const char*,long) uses PDB ??0CCharString@@QAE@PBDJ@Z; old int/H alias removed, actual test constructor corrected too.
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
#define FABLE_RETAIL_CCREATUREACTION_WASPQUEENDIVEATTACK_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_WASPQUEENDIVEATTACK_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_WaspQueenDiveAttack.h"
CCreatureAction_WaspQueenDiveAttack::CCreatureAction_WaspQueenDiveAttack(CThingCreatureBase& creature, CThingCreatureBase& target)
    : CCombatActionBase(creature, target, 150, GetSoundPair(creature, static_cast<const char*>(0)))
{
    {
        CCharString name("DIVE_ATTACK", -1);
        SetCombatAnimation(name);
    }
}
