// NScript::CV_BodyGuardScript::CBodyGuard::GetParentScript() const -- the parent level script (ParentClass, +0x14)
// Leaf: ?GetParentScript@CBodyGuard@CV_BodyGuardScript@NScript@@UBEPAVCScriptBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E5DE40, 4 bytes, mov eax,[ecx+14h] ; ret.
// Identity: slot 3 of the class table 0x012E701C. The class: registration 0x00E5D53C "BodyGuard" in 0x00E5D4F0 with Alloc 0x00E5DD60, which stores this table; CV_BodyGuardScript::CBodyGuard in Ego_r.pdb / FableWin.pdb.
//   The slot: every NScript entity table is 0 deleting destructor, 1 Main, 2 Init, 3 GetParentScript, 4 OnPersist, 5 OnPredicateFail, 6 OnInterrupted
//   (CEntityScriptBase; landed rows of the sibling tables). FableWin.pdb has this spelling. No code calls the address, only the table holds it.
// Naming (GEN5, 2026-12-22): the self was the generated link-only name ?GetIntMember_00e5de40@T@@QAEHXZ.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CV_BODYGUARDSCRIPT_CBODYGUARD_MAIN
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#define FABLE_RETAIL_CV_BODYGUARDSCRIPT_CBODYGUARD_ALLOC_INCLASS
#include "engine/CV_BodyGuardScript.h"
CScriptBase* NScript::CV_BodyGuardScript::CBodyGuard::GetParentScript() const
{
    return &ParentClass;
}
