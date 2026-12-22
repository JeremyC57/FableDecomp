// NScript::CV_FisticuffsClubScript::CFisticuffsMember::GetParentScript() const -- the parent level script (ParentClass, +0x14)
// Leaf: ?GetParentScript@CFisticuffsMember@CV_FisticuffsClubScript@NScript@@UBEPAVCScriptBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E83980, 4 bytes, mov eax,[ecx+14h] ; ret.
// Identity: slot 3 of the class table 0x012EB0F8. The class: registration 0x00E822D4 "FisticuffsMember" in 0x00E82220 with Alloc 0x00E838A0, which stores this table; CV_FisticuffsClubScript::CFisticuffsMember in Ego_r.pdb / FableWin.pdb.
//   The slot: every NScript entity table is 0 deleting destructor, 1 Main, 2 Init, 3 GetParentScript, 4 OnPersist, 5 OnPredicateFail, 6 OnInterrupted
//   (CEntityScriptBase; landed rows of the sibling tables). FableWin.pdb has this spelling. No code calls the address, only the table holds it.
// Naming (GEN5, 2026-12-22): the self was the generated link-only name ?GetIntMember_00e83980@T@@QAEHXZ.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CTimer.h"
#define FABLE_RETAIL_CV_FISTICUFFSCLUBSCRIPT_CFISTICUFFSMEMBER_ALLOC_INCLASS
#include "engine/CV_FisticuffsClubScript.h"
CScriptBase* NScript::CV_FisticuffsClubScript::CFisticuffsMember::GetParentScript() const
{
    return ParentClass;
}
