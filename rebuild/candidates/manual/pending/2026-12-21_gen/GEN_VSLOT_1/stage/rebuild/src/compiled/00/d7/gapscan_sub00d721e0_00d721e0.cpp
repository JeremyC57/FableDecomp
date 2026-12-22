// NScript::CQ_HangingTreeGoodScript::CHTG_Audience::GetParentScript() const -- the parent level script (ParentClass, +0x14)
// Leaf: ?GetParentScript@CHTG_Audience@CQ_HangingTreeGoodScript@NScript@@UBEPAVCScriptBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D721E0, 4 bytes, mov eax,[ecx+14h] ; ret.
// Identity: slot 3 of the class table 0x012D292C. The class: registration 0x00D6F856 "HTG_Audience" in 0x00D6F4B0 with Alloc 0x00D720E0, which stores this table; CQ_HangingTreeGoodScript::CHTG_Audience in Ego_r.pdb / FableWin.pdb.
//   The slot: every NScript entity table is 0 deleting destructor, 1 Main, 2 Init, 3 GetParentScript, 4 OnPersist, 5 OnPredicateFail, 6 OnInterrupted
//   (CEntityScriptBase; landed rows of the sibling tables). FableWin.pdb has this spelling. No code calls the address, only the table holds it.
// Naming (GEN5, 2026-12-22): the self was the generated link-only name ?GetIntMember_00d721e0@T@@QAEHXZ.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#define FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT
#define FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT_AUDIENCE_INCLASS
#include "engine/CQ_HangingTreeGoodScript.h"
CScriptBase* NScript::CQ_HangingTreeGoodScript::CHTG_Audience::GetParentScript() const
{
    return ParentClass;
}
