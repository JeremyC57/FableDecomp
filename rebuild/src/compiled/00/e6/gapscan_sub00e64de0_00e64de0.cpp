// NScript::CV_ChickenKickingScript::CChickenSign::GetParentScript() const -- the parent level script (ParentClass, +0x14)
// Leaf: ?GetParentScript@CChickenSign@CV_ChickenKickingScript@NScript@@UBEPAVCScriptBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E64DE0, 4 bytes, mov eax,[ecx+14h] ; ret.
// Identity: slot 3 of the class table 0x012E7648. The class: registration 0x00E62B4D "ChickenSign" in 0x00E62A00 with Alloc 0x00E64D10, which stores this table; CV_ChickenKickingScript::CChickenSign in Ego_r.pdb / FableWin.pdb.
//   The slot: every NScript entity table is 0 deleting destructor, 1 Main, 2 Init, 3 GetParentScript, 4 OnPersist, 5 OnPredicateFail, 6 OnInterrupted
//   (CEntityScriptBase; landed rows of the sibling tables). FableWin.pdb has this spelling. No code calls the address, only the table holds it.
// Naming (GEN5, 2026-12-22): the self was the generated link-only name ?GetIntMember_00e64de0@T@@QAEHXZ.
#define FABLE_RETAIL_CCHARSTRING
#include "engine/EHeroAbility.h"
#include "engine/EScriptingStateGroups.h"
#include "engine/ETextGroupSelectionMethod.h"
#include "engine/ECutsceneBehaviour.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_STLPORT_HTTP
#define FABLE_STLPORT_CONSTRUCTORS
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "engine/C3DVector.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CRGBColour.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/CSpawnedFunc.h"
#include "stlport/fable_map.h"
#define FABLE_RETAIL_CV_CHICKENKICKINGSCRIPT_CHICKENSIGN
#include "engine/NScript_CV_ChickenKickingScript.h"
CScriptBase* NScript::CV_ChickenKickingScript::CChickenSign::GetParentScript() const
{
    return &ParentClass;
}
