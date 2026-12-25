// Leaf: ??0CCreatureAction_BriarRoseConcentrateOutof@@QAE@AAVCThingCreatureBase@@0@Z
// CCreatureAction_BriarRoseConcentrateOutof::CCreatureAction_BriarRoseConcentrateOutof(CThingCreatureBase&, CThingCreatureBase&) -- base CCreatureAction_CastWillDrainLifeSpell(owner, target, 0, global def index of "BRIAR_ROSE_DRAIN_LIFE_DEF"), own vtable (0x01280BB4)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008C2CB0, length 79 bytes.
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0 (implicit conversion of the literal @ 0x01280CF8),
// CGameDefinitionManager::Get @ 0x0044C6B0 (__fastcall singleton accessor), CDefinitionManager::GetDefGlobalIndexFromName
// (const CCharString&) @ 0x009AD410, CCreatureAction_CastWillDrainLifeSpell::CCreatureAction_CastWillDrainLifeSpell
// (CThingCreatureBase&, CThingCreatureBase*, long, long) @ 0x008BBBA0, CCharString::~CCharString @ 0x0099EAE0
// Shape: the def index is computed inside the base initialiser: the conversion temporary (re-addressed with `lea`
// for the lookup and the destructor: an implicit CCharString(const char*, long = -1), GOTCHAS wave 11) lives in the
// one-dword frame, the index rides in eax into the base call, the temporary is destroyed at the end of the
// initialiser and only then the vtable is stored. `ret 8`: two arguments.
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's 81 slots.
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
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CCreatureAction_BriarRoseConcentrateOutof.h"
CCreatureAction_BriarRoseConcentrateOutof::CCreatureAction_BriarRoseConcentrateOutof(CThingCreatureBase& owner, CThingCreatureBase& target)
    : CCreatureAction_CastWillDrainLifeSpell(owner, &target, 0, CGameDefinitionManager::Get().GetDefGlobalIndexFromName("BRIAR_ROSE_DRAIN_LIFE_DEF"))
{
}
