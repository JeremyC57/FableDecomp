// NScript::CV_TalentlessBardScript::CTB_Bard::GetParentScript() const -- the parent level script (ParentClass, +0x14)
// Leaf: ?GetParentScript@CTB_Bard@CV_TalentlessBardScript@NScript@@UBEPAVCScriptBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00ED7DA0, 4 bytes, mov eax,[ecx+14h] ; ret.
// Identity: slot 3 of the class table 0x012F3494. The class: registration 0x00ED78E0 "TB_Bard" in 0x00ED7830 with Alloc 0x00ED7CD0, which stores this table; CV_TalentlessBardScript::CTB_Bard in Ego_r.pdb / FableWin.pdb.
//   The slot: every NScript entity table is 0 deleting destructor, 1 Main, 2 Init, 3 GetParentScript, 4 OnPersist, 5 OnPredicateFail, 6 OnInterrupted
//   (CEntityScriptBase; landed rows of the sibling tables). FableWin.pdb has this spelling. No code calls the address, only the table holds it.
// Naming (GEN5, 2026-12-22): the self was the generated link-only name ?GetIntMember_00ed7da0@T@@QAEHXZ.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#define FABLE_RETAIL_CTB_BARD_DECLS
#define FABLE_RETAIL_CV_TALENTLESSBARDSCRIPT_CTB_BARD_ALLOC_INCLASS
#include "engine/NScript_CV_TalentlessBardScript.h"
CScriptBase* NScript::CV_TalentlessBardScript::CTB_Bard::GetParentScript() const
{
    return ParentClass;
}
