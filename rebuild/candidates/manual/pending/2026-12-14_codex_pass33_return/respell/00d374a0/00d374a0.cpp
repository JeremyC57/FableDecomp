// Leaf: ?Init@CFH_Villager@CQ_FireHeartScript@NScript@@EAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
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

inline CScriptThing::CScriptThing(const CScriptThing& other)
    : CBaseClass(other), PImp(other.PImp) {}
// Inline-budget: Init expands the outer assignment and calls the counted member assignment at +40.
#pragma inline_depth(1)
inline CScriptThing& CScriptThing::operator=(const CScriptThing& other)
{
    PImp = other.PImp;
    return *this;
}
#pragma inline_depth()
long FABLE_FASTCALL GFCharStringToInt(const CCharString&);

void NScript::CQ_FireHeartScript::CFH_Villager::Init()
{
    MyID = GFCharStringToInt(Me.GetDataString());
    ParentClass.Villagers[MyID] = Me;
    ParentClass.ShouldVillagerSpeak[MyID] = false;
    Game.SetIsPushableByHero(Me, false);
}
