// 00d06130 NScript::CQ_BanditCampBossBattleScript::CAssassin3::Main -- in-class Main (header opt-in FABLE_RETAIL_BANDIT_CAMP_ASSASSIN_INCLASS_MAIN_PASS30), emitted through the vtable by this registration TU
// Leaf: ?Main@CAssassin3@CQ_BanditCampBossBattleScript@NScript@@EAEXXZ
// Flags:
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
// Fidelity: scaffolding, not retail. In Fable.exe's object other scripts used the handle before this function; here this helper does.
namespace {
void UseScriptedThingHandle() { CScriptGameResourceObjectScriptedThingBase handle; }
}
// Pick-any: the 46-byte movie scalar destructor matches the landed copies in 00EA2720 and 00E50FD0 (R2).
// Pick-any (R-LINKORDER-1 debt, R-P50HELD-2): the vtable-reached ??_GCScriptGameResourceObjectScriptedThingBase is the 30-byte call form (retail
//   Main calls the out-of-line dtor 0x007E74D0), identical to landed 0x00EA2720's copy; retail's vtable kept the 87-byte copy 0x007E7520
//   that landed 0x00E50FD0 emits (masked EQ). NOADDR here; see UNITS/assassins/README.md.
// Fidelity: scaffolding, not retail. RegisterScripts takes Alloc's address, which emits the inline Main via the vtable.
namespace {
typedef NScript::CQ_BanditCampBossBattleScript Script;
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *AllocFn)(Script&, CScriptDataBase*, const CScriptThing&);
AllocFn GetAssassinAlloc() { return &Script::CAssassin3::Alloc; }
}