// NScript::CV_SingingStonesScript::Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- level-script factory: new CV_SingingStonesScript(data, game)
// Leaf: ?Alloc@CV_SingingStonesScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00ED39A0, 40 bytes, static __fastcall (data ecx, game edx): operator new 0x00BFEA1A (0x9C =
//   sizeof), the landed ctor 0x00ED0E60 on success, else null.
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CV_SingingStonesScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z; in the full-link probe's 109 unresolved symbols (the script registration references it).
// Header: engine/CV_SingingStonesScript.h add-only opt-in FABLE_RETAIL_CV_SINGINGSTONESSCRIPT_ALLOC (ctor + Alloc declarations).
//   New manifest row (missing-code round, kit MC3_ENTITY_1).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CV_SINGINGSTONESSCRIPT_ALLOC
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CV_SingingStonesScript.h"
CScriptBase* FABLE_FASTCALL NScript::CV_SingingStonesScript::Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game)
{
    return new CV_SingingStonesScript(data, game);
}
