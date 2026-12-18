// GConsoleEnableCodeSectionLoading(const std::vector<CGenericVar>& args) -- the console command: switch code-section loading on or off from its bool argument
// Leaf: ?GConsoleEnableCodeSectionLoading@@YIXABV?$vector@VCGenericVar@@V?$allocator@VCGenericVar@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00413880, 71 bytes, __fastcall (args in ecx), plain `ret`.
// Identity: Ego_r.pdb + FableWin.pdb name sets (the spelling above); registered by the landed InitialiseConsoleVariables 0x00413C50 as a
//   CConsoleClasslessCommand with one bool parameter (its only reference).
// Callees: CTBaseSingleton<CCodeSectionManager>::Get() inline (create-on-first-use into the static counted pointer 0x013CAA68: operator new
//   0x00BFEA1A of 0x2C bytes, CCodeSectionManager() 0x009F0320, CCountedPointer<CCodeSectionManager>::Reset 0x00413590), then
//   CCodeSectionManager::SetEnableSectionLoading(bool) 0x009F0140 (Ego_r.pdb + FableWin.pdb; the landed row there carries a placeholder
//   spelling: NAME_FIXES.tsv). The argument is read first (CGenericVar::GetBool, FableWin.pdb one PDB, inline: ValBool +0x14).
// Opt-ins: the landed CCodeSectionManagerSingleton::Get row 0x00414CE0's, plus this kit's add-only declarations
//   FABLE_RETAIL_CGENERICVAR_GETBOOL and FABLE_RETAIL_CCODESECTIONMANAGER_SETENABLESECTIONLOADING.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_CGENERICVAR_GETBOOL
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL
#define FABLE_RETAIL_CCODESECTIONMANAGER_SETENABLESECTIONLOADING
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CGenericVar.h"
#include "engine/CCodeSectionManager.h"

void __fastcall GConsoleEnableCodeSectionLoading(const std::vector<CGenericVar>& args)
{
    bool enable = args[0].GetBool();
    CTBaseSingleton<CCodeSectionManager>::Get().SetEnableSectionLoading(enable);
}
