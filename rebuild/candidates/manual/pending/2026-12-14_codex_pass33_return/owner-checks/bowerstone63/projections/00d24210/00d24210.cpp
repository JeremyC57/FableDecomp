// Leaf: ?Alloc@CBowerstoneIntroGuard@CQ_BowerstoneTownLifeIntroScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Flags: /O2 /Oy /W3 /Og- /d2vol9
// Inline-budget: retain the expanded actor cleanup on the initial cancellation.
// The movie holds a counted pointer whose cleanup is called at +0x333.
// Inline-budget: depth 4 in the shared movie release lets the movie slot
// expand all 87 bytes. At 3 the slot is 46 bytes. The original compiler
// setting behind /Og- /d2vol9 is unknown.
#define FABLE_RETAIL_SCOPED_MOVIE_PASS33
#include "fable_assert.h"
#if defined(_MSC_VER) && !defined(_DEBUG)
#pragma optimize("g",on)
#endif
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_ORCHARD_FARMER_INLINE_VIRTUAL
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CISTHINGALIVE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#define FABLE_RETAIL_CPREDICATEBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CISTHINGALIVE_BANDIT_OWNERS_PASS27
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SCRIPTED_HANDLE_ASSIGN_OWNER_PASS32
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_FORCEINLINE_CTOR
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_FLASH_MAP_CTOR_DECL_PASS30
#include "fable_compiler.h"
#include "engine/TRetVoid.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CIsThingAlive.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/fable_script_cutscene.h"
#include "engine/EScriptAIPriority.h"
void FABLE_FASTCALL AddLogbookTutorialEntry(const CCharString&);
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#include "engine/CQ_SunnyvaleMasterData.h"
#define FABLE_RETAIL_BOWERSTONE_GUARD_MAIN_PASS33
#include "engine/CQ_BowerstoneTownLifeIntroScript.h"

// Fidelity: scaffolding, not retail. Retain the registered entity factory.
namespace {
typedef NScript::CQ_BowerstoneTownLifeIntroScript Quest;
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *Factory)(Quest&, CScriptDataBase*, const CScriptThing&);
Factory ReferenceBowerstoneIntroGuard() { return &Quest::CBowerstoneIntroGuard::Alloc; }
}
