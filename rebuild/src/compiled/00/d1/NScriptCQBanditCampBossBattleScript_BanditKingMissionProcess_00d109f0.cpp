// NScript::CQ_BanditCampBossBattleScript::BanditKingMissionProcess() -- the bandit king boss thread (body inline in engine/CQ_BanditCampBossBattleScript.h under FABLE_RETAIL_BANDIT_KING_MISSION_PASS33, FableWin module 23 marks it inline): wait for BanditCampBoss, cancel and lock the ghost-sword / summon abilities, checkpoint, lock Gate3Inner, spawn the king and play CS_BANDITKING_INTRO_BLACK / CS_BANDITKING_INTRO, then the barrier quest, the invisible walls, the fight and the defeat cutscenes
// Inline-budget: /Og- with global optimization enabled above uses the 3077 volume budget; inline_depth(0) brackets in the header body keep retail's out-of-line temporary-actor, map construction and cancellation cleanup calls
// Leaf: ?BanditKingMissionProcess@CQ_BanditCampBossBattleScript@NScript@@QAEXXZ
// Flags: /O2 /Oy /W3 /Og- /d2vol9
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D109F0, 3890 bytes, thiscall, frame 0xA4. Identity: Ego_r.pdb + FableWin.pdb 0x0368D940 + Ego_d.pdb
//   ?BanditKingMissionProcess@CQ_BanditCampBossBattleScript@NScript@@QAEXXZ.
// Source: Codex pass 33 king-finish63 candidate (rebuild/candidates/manual/pending/2026-12-14_codex_pass33_return/owner-checks/king-finish63),
//   regraded RELOCATION_MATCH with its standalone test on origin/FullDecomp; the header body it instantiates is already on the branch.
// Callees (retail, all landed rows): CCharString 0x0099EBF0 / ~CCharString 0x0099EAE0; CScriptBase::IsActiveThreadTerminating 0x00CB7940;
//   CScriptThing 0x004AA840; CBaseClass 0x0099A2D0; CCountedPointer operator= 0x00704580 / 0x008AB1E0; CBaseObject 0x0099A380 / 0x0099A3B0 /
//   0x0099A430; malloc 0x00BFEA0E; the CCharString -> scripted-handle map (operator[] 0x00CD3D2E, _Rb_tree 0x00CDBF70, erase 0x00CDBFB0);
//   RunCutsceneMacro 0x00CBFB7D; the movie handle's counted release 0x006E7AB0; CScriptGameResourceObjectScriptedThingBase 0x007E72A0 /
//   0x007E74D0 / Release 0x00CD2770; __ftol2 0x00BFEA70; CScriptThing::IsAlive 0x004AB130; vector<CScriptThing> 0x008AC970.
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
