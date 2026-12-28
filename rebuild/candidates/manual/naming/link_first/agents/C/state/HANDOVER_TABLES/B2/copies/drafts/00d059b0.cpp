// 00d059b0 NScript::CQ_BanditCampBossBattleScript::CAssassin2::GetParentScript -- in-class getter (same opt-in), emitted through the vtable by this registration TU
// Leaf: ?GetParentScript@CAssassin2@CQ_BanditCampBossBattleScript@NScript@@UBEPAVCScriptBase@@XZ
// Flags:
#define FABLE_RETAIL_BANDIT_CAMP_ASSASSIN_MAIN_DECL_ONLY   // Main is reached through the class table only; its rows are 0x00D05A60 / 0x00D06130
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BANDIT_CAMP_ASSASSIN_TYPED_CTORS_PASS29
#define FABLE_RETAIL_BANDIT_CAMP_ASSASSINS_PASS29
#define FABLE_RETAIL_BANDIT_CAMP_ASSASSIN_INCLASS_MAIN_PASS30
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_BASE_OBJECT

#define FABLE_RETAIL_CISTHINGALIVE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CSCRIPTRESOURCE_ORIGINAL_ACCESS
#define FABLE_RETAIL_PHASE1_ARCHER_PASS26
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
#define FABLE_RETAIL_EMPTY_SCRIPT_ALIVE_CTOR_PASS31
#include "fable_compiler.h"
#include "engine/CCountedPointer.h"
#include "engine/EScriptAIPriority.h"
#include "engine/TRetVoid.h"
#include "engine/EHeroAbility.h"
#include "engine/ETextGroupSelectionMethod.h"
#include "engine/CQ_BanditCampBossBattleScript.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CIsThingAlive.h"
// Fidelity: scaffolding, not retail. RegisterScripts takes Alloc's address, which emits Alloc and, through the class table, GetParentScript; Main is declared only here.
namespace {
typedef NScript::CQ_BanditCampBossBattleScript Script;
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *AllocFn)(Script&, CScriptDataBase*, const CScriptThing&);
AllocFn GetAssassinAlloc() { return &Script::CAssassin2::Alloc; }
}
