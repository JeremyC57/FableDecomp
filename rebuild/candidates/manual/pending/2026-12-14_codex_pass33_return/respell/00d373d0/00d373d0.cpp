// Leaf: ?Alloc@CFH_Villager@CQ_FireHeartScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Flags: /O2 /Oy /W3
// Inline-budget: after the pause guard ends, a depth-zero return calls the movie destructor.
// Normal exit and cancellation inside the wait loop expand it and call the pointer release.
// The scope and interruption labels are inferred from these distinct cleanup paths.
#define FABLE_RETAIL_FIREHEART_VILLAGER_MAIN_PASS33
#define FABLE_RETAIL_ORCHARD_FARMER_INLINE_VIRTUAL
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_SCRIPT_MOVE_ENUM
#define FABLE_RETAIL_PHASE1_ARCHER_PASS26
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_FORCEINLINE_CTOR
#define FABLE_RETAIL_FIREHEART_VILLAGER_PASS33
#include "engine/EScriptAIPriority.h"
#include "engine/EHeroAbility.h"
#include "engine/ETextGroupSelectionMethod.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CCountedPointer.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CLevelScriptBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/fable_script_text.h"
#include "engine/fable_script_fade.h"
float FABLE_FASTCALL GetSquaredDistanceBetweenThings(const CScriptThing&, const CScriptThing&);
#include "engine/TRetVoid.h"
inline CScriptThing::~CScriptThing() {}
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CQ_FireHeartScript.h"
// Fidelity: scaffolding, not retail. Take the address of the actual entity factory.
namespace {
typedef NScript::CQ_FireHeartScript Quest;
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *Factory)(Quest&, CScriptDataBase*, const CScriptThing&);
Factory VillagerFactory()
{
    return &Quest::CFH_Villager::Alloc;
}
}
