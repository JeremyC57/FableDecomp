// NScript::CQ_HobbeToothContestScript::OnPersist(CPersistContext& context) -- saves/loads QuestStartScreenShown by name (default false)
// Leaf: ?OnPersist@CQ_HobbeToothContestScript@NScript@@UAEXAAVCPersistContext@@@Z
// Inline-budget: the wait-loop exit expands the movie destructor and calls its pointer release.
// The poll after the loop exits the pause guard before calling the complete movie destructor.
// One depth-zero return inside the shared class preserves this split. The labels are inferred.
// Flags: /O2 /Oy /W3
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D9A160, 33 bytes, thiscall, `ret 4`; calls CPersistContext::Transfer<bool> 0x004045C0 (??$Transfer@_N@CPersistContext@@QAEXPBDAA_NAB_N@Z, already bound).
// Identity (naming wave 35, family op): outer script vtable 012d65cc slot 4 (slot 1 RegisterMain pushes "Main" 0x012C2F94); enclosing 00d9a190 (slot 2) registers 7 entity scripts whose PDB Alloc outer is CQ_HobbeToothContestScript; PDB ?OnPersist@CQ_HobbeToothContestScript@NScript@@; refs=1; was _unattributed::PersistTransfer_QuestStartScreenShown_00d9a160.
//   ?OnPersist@CQ_HobbeToothContestScript@NScript@@UAEXAAVCPersistContext@@@Z in Ego_r.pdb / FableWin.pdb (rebuild/candidates/manual/naming/2026-11-04_anniversary/wave3/labels_alloc.tsv). The persisted keys are the PDB member names.
// Was: CPersistable_00d9a160::PersistTransfer_QuestStartScreenShown_00d9a160(CPersistContext* context) -- persists the "QuestStartScreenShown" flag at +0x64 Retail: Fable.exe (TLC, VC7.1) function @ 0x00D9A160, oracle length... (catalog stand-in _unattributed).
// Class: the shared class model in engine/CQ_HobbeToothContestScript.h (PDB OnPersist declared there; bool QuestStartScreenShown at retail +0x64, the persisted key is its name). CPersistContext: engine/CPersistContext.h. (pass33 respell, 2026-12-19)
#define FABLE_RETAIL_ORCHARD_FARMER_MAIN_PASS33
#define FABLE_RETAIL_ORCHARD_FARMER_INLINE_VIRTUAL
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CQ_HOBBETOOTHCONTESTSCRIPT_ORCHARD_FARMER
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CPersistContext.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/TRetVoid.h"
#include "engine/EHeroAbility.h"
#include "engine/ETextGroupSelectionMethod.h"
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#include "engine/EScriptAIPriority.h"
#undef FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#include "engine/fable_script_animation_defaults.h"
#include "engine/fable_script_distance.h"
#include <stdlib.h>

#include "engine/CTimer.h"
#include "engine/CQ_HobbeToothContestScript.h"
void NScript::CQ_HobbeToothContestScript::OnPersist(CPersistContext& context)
{
    context.Transfer("QuestStartScreenShown", QuestStartScreenShown, false);
}
