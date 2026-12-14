#define FABLE_RETAIL_SCRIPT_RESOURCE_BASE_EXPAND_PASS31
#define FABLE_RETAIL_SCOPED_MOVIE_PASS33
#include "fable_compiler.h"
#ifdef _MSC_VER
#pragma optimize("g",on)
#endif
#include "fable_assert.h"
#define FABLE_RETAIL_BANDIT_MISSION_SOURCE_PASS33
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
// Leaf: ?BanditKingMissionProcess@CQ_BanditCampBossBattleScript@NScript@@QAEXXZ
// Flags: /O2 /Oy /W3 /Og- /d2vol9
// Inline-budget: /Og- with global optimization enabled above uses the 3077 volume budget.
// Both movie cleanups call the counted destructor. The scalar deleting copy expands the release.
// Ego_d and FableWin agree on the signed loop index and the nested Theresa scope.
// GetMasterData and both RGB constructors follow the editor calls at lines 625, 647 and 667.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_FORCEINLINE_CTOR
#define FABLE_RETAIL_SCRIPTED_HANDLE_ASSIGN_OWNER_PASS32
#define FABLE_RETAIL_KRAKEN_THING_MEMBERS_PASS31
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#include "engine/EScriptAIPriority.h"
#define FABLE_RETAIL_PRISON_EVENT_PASS33
#include "stlport/fable_containers.h"
#undef FABLE_RETAIL_PRISON_EVENT_PASS33
#include "fable_string.h"
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#include "engine/CCountedPointer.h"
class CScriptThing;
template<> CCountedPointer<CScriptThing>& CCountedPointer<CScriptThing>::operator=(const CCountedPointer<CScriptThing>&);
#define FABLE_RETAIL_BANDIT_KING_ACTOR_PASS33
#include "engine/CScriptThing.h"

#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CRGBColour.h"
#include "engine/C3DVector.h"
#include "engine/CGameScriptInterfaceBase.h"

#include "engine/CWideScreenMagicPauseEntities.h"
inline bool CScriptThing::MsgIsKilledBy(const CCharString& killer) const { if (!PImp.Data) return false; return PImp->MsgIsKilledBy(killer); }
#include "engine/CQ_SunnyvaleMasterData.h"
#define FABLE_RETAIL_PRISON_EVENT_PASS33
#include "stlport/fable_map.h"
#undef FABLE_RETAIL_PRISON_EVENT_PASS33

#include "engine/fable_script_cutscene.h"
#include "engine/fable_script_def_global.h"
#include "engine/EHeroAbility.h"
#include "engine/EMusicSetType.h"
#define FABLE_RETAIL_MINION_GUARD_CHATTER_PASS29
#include "engine/CTimer.h"
#include "engine/TRetVoid.h"
#define FABLE_RETAIL_BANDIT_KING_MISSION_PASS33
#include "engine/CQ_BanditCampBossBattleScript.h"

namespace {
// Fidelity: scaffolding, not retail. Reference the original thread entry.
typedef void (NScript::CQ_BanditCampBossBattleScript::*Mission)();
Mission BanditKingMissionEntry()
{
    return &NScript::CQ_BanditCampBossBattleScript::BanditKingMissionProcess;
}
}
