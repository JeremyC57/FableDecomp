// 00d21b40 NScript::CQ_BreakSiegeScript::CBanditSiegeLeader::Main
// Leaf: ?Main@CBanditSiegeLeader@CQ_BreakSiegeScript@NScript@@EAEXXZ
// Flags: none
// Inline-budget: native 00411570 remains a call while the invoking equality and movie construction expand.
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_CTOR_NOINLINE
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_TEXT_EQ
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_INLINE
#define FABLE_RETAIL_ORCHARD_FARMER_INLINE_VIRTUAL
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_FORCEINLINE_ASSIGN
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CISTHINGALIVE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CPREDICATEBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_FORCEINLINE_CTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRGBCOLOUR

#if defined(_MSC_VER) && _MSC_VER < 1400
#define for if(0) { } else for
#endif
#include "fable_string.h"
#define FABLE_RETAIL_SIEGE_RESOURCE_SPECIALIZATIONS_PASS31
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#define FABLE_RETAIL_CISTHINGALIVE_BANDIT_OWNERS_PASS27
#include "engine/CIsThingAlive.h"
#include "engine/CRGBColour.h"
#include "engine/CSpawnedFuncBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#define FABLE_RETAIL_CQ_HOBBETOOTHCONTESTSCRIPT_ORCHARD_FARMER
#include "engine/CTimer.h"
#include "engine/CScriptDef.h"
#include "engine/CDefPointer.h"
#include "engine/ETextGroupSelectionMethod.h"
#define FABLE_RETAIL_PHASE1_GUARD_PASS29
#include "engine/EScriptAIPriority.h"
#include "engine/EHeroAbility.h"
#include "engine/fable_script_distance.h"
#include "engine/CSpawnedFunc2.h"
#include "engine/TRetVoid.h"


#include "stlport/fable_map.h"
#include "stlport/fable_containers.h"
#include "engine/fable_script_cutscene.h"
template std::map<CCharString, CScriptGameResourceObjectScriptedThingBase>::map();

template std::vector<CScriptThing>::~vector();
template std::vector<CScriptThing>::vector(const std::allocator<CScriptThing>&);
template std::_Vector_base<CScriptThing,std::allocator<CScriptThing> >::_Vector_base(const std::allocator<CScriptThing>&);
#define FABLE_RETAIL_BREAK_SIEGE_ORIGINAL_CTOR_PASS31
#define FABLE_RETAIL_SIEGE_LEADER_MAIN_PASS31
#include "engine/CQ_BreakSiegeScript.h"
#if defined(_MSC_VER) && _MSC_VER < 1400
#undef for
#endif
// Fidelity: scaffolding, not retail. The original entity binding uses this member.
namespace {
typedef NScript::CQ_BreakSiegeScript SiegeQuest;
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *SiegeAllocator)(
    SiegeQuest&, CScriptDataBase*, const CScriptThing&);
SiegeAllocator GetSiegeLeaderAllocator() { return &SiegeQuest::CBanditSiegeLeader::Alloc; }
}
