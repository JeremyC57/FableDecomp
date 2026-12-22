// NScript::CQR_EscortTraderScript::CM_BanditTrigger::GetParentScript() const -- the parent level script (ParentClass, +0x14)
// Leaf: ?GetParentScript@CM_BanditTrigger@CQR_EscortTraderScript@NScript@@UBEPAVCScriptBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E1E920, 4 bytes, mov eax,[ecx+14h] ; ret.
// Identity: slot 3 of the class table 0x012E1538. The class: registration 0x00E1E159 "M_BanditTrigger" in 0x00E1E110 with Alloc 0x00E1E880, which stores this table; CQR_EscortTraderScript::CM_BanditTrigger in Ego_r.pdb / FableWin.pdb.
//   The slot: every NScript entity table is 0 deleting destructor, 1 Main, 2 Init, 3 GetParentScript, 4 OnPersist, 5 OnPredicateFail, 6 OnInterrupted
//   (CEntityScriptBase; landed rows of the sibling tables). FableWin.pdb has this spelling. No code calls the address, only the table holds it.
// Naming (GEN5, 2026-12-22): the self was the generated link-only name ?GetIntMember_00e1e920@T@@QAEHXZ.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#define FABLE_RETAIL_ESCORT_BANDIT_TRIGGER
#include "engine/NScript_CQR_EscortTraderScript.h"
CScriptBase* NScript::CQR_EscortTraderScript::CM_BanditTrigger::GetParentScript() const
{
    return &ParentClass;
}
