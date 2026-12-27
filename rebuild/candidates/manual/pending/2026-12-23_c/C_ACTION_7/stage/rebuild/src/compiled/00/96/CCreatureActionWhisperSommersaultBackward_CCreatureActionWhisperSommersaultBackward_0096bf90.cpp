// CCreatureAction_WhisperSommersaultBackward::CCreatureAction_WhisperSommersaultBackward(CThingCreatureBase& creature,CThingCreatureBase& enemy) -- initialise a fifty-frame combat action before landing.
// Leaf: ??0CCreatureAction_WhisperSommersaultBackward@@QAE@AAVCThingCreatureBase@@0@Z
// Identity: proven; own RTTI 0129689C and both PDB two-creature-reference ctor; actual CCombatActionBase00857F30 and Landed donor300->retail276 after container contraction; exact original RTTI CCreatureActionBase->CBaseObject->CBaseClass chain.
// Layout: generated action/base headers flatten polymorphic bases, omit constructor API and have donor-derived member offsets; local actual real base chain preserves action168/combat276/Landed276. CThing tags only provide reference conversions, never object fields or size. Shared CSoundPair header absent.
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
#define FABLE_RETAIL_VT_CCREATUREACTION_WHISPERSOMMERSAULTBACKWARD
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_WhisperSommersaultBackward.h"
CCreatureAction_WhisperSommersaultBackward::CCreatureAction_WhisperSommersaultBackward(CThingCreatureBase& creature, CThingCreatureBase& target)
    : CCombatActionBase(creature, target, 50, CSoundPair())
    , Landed(false)
{
}
