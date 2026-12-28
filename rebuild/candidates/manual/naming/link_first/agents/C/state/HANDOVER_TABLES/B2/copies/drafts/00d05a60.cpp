// 00d05a60 NScript::CQ_BanditCampBossBattleScript::CAssassin2::Main -- in-class Main (header opt-in FABLE_RETAIL_BANDIT_CAMP_ASSASSIN_INCLASS_MAIN_PASS30), emitted through the vtable by this registration TU
// Leaf: ?Main@CAssassin2@CQ_BanditCampBossBattleScript@NScript@@EAEXXZ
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
// Inline-budget: FABLE_FORCEINLINE on ~CCountedPointer<CScriptGameResourceObjectScriptedThingBase> (the shared header's text) -- the class table's ??_G 0x007E7520
//   and ~ScriptedThingBase 0x007E74D0 expand it as retail does, and the in-class Main calls 0x007E74D0. Without it Main expands ~ScriptedThingBase (1491 v 1400 bytes).
class CScriptGameResourceObjectScriptedThingBase;
template <> FABLE_FORCEINLINE CCountedPointer<CScriptGameResourceObjectScriptedThingBase>::~CCountedPointer()
{
    if (Info) {
        --Info->RefCount;
        if (Info->RefCount == 0) {
            Info->DeleteFunc(Info->Data);
            delete Info;
        }
    }
    Data = 0;
    Info = 0;
}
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
// Pick-any: the 46-byte movie scalar destructor matches the landed copies in 00EA2720 and 00E50FD0 (R2).
// Pick-any: ??_GCScriptGameResourceObjectScriptedThingBase is the 87-byte 0x007E7520 (implicit destructor); Main calls the out-of-line destructor 0x007E74D0 at its three exits.
// Fidelity: scaffolding, not retail. RegisterScripts takes Alloc's address, which emits the inline Main via the vtable.
namespace {
typedef NScript::CQ_BanditCampBossBattleScript Script;
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *AllocFn)(Script&, CScriptDataBase*, const CScriptThing&);
AllocFn GetAssassinAlloc() { return &Script::CAssassin2::Alloc; }
}
