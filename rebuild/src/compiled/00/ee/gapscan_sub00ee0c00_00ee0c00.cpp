// NScript::CV_TravellingHeroesScript::CTH_Trigger_Bowerstone::GetParentScript() const -- the parent level script (ParentClass, +0x14)
// Leaf: ?GetParentScript@CTH_Trigger_Bowerstone@CV_TravellingHeroesScript@NScript@@UBEPAVCScriptBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EE0C00, 4 bytes, mov eax,[ecx+14h] ; ret.
// Identity: slot 3 of the class table 0x012F439C. The class: registration 0x00EDEFB1 "TH_Trigger_Bowerstone" in 0x00EDED10 with Alloc 0x00EE0B60, which stores this table; CV_TravellingHeroesScript::CTH_Trigger_Bowerstone in Ego_r.pdb / FableWin.pdb.
//   The slot: every NScript entity table is 0 deleting destructor, 1 Main, 2 Init, 3 GetParentScript, 4 OnPersist, 5 OnPredicateFail, 6 OnInterrupted
//   (CEntityScriptBase; landed rows of the sibling tables). FableWin.pdb has this spelling. No code calls the address, only the table holds it.
// Naming (GEN5, 2026-12-22): the self was the generated link-only name ?GetIntMember_00ee0c00@T@@QAEHXZ.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_NSCRIPT
#include "engine/CV_TravellingHeroesScript.h"
CScriptBase* NScript::CV_TravellingHeroesScript::CTH_Trigger_Bowerstone::GetParentScript() const
{
    return &ParentClass;
}
