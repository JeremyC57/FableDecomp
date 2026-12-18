// GConsoleSetLevel(const std::vector<CGenericVar>& args) -- the console command: store its string argument, widened, as the forced level (GForceLevel)
// Leaf: ?GConsoleSetLevel@@YIXABV?$vector@VCGenericVar@@V?$allocator@VCGenericVar@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00413800, 64 bytes, __fastcall (args in ecx), plain `ret`.
// Identity: Ego_r.pdb + FableWin.pdb name sets (the spelling above); registered by the landed InitialiseConsoleVariables 0x00413C50 as a
//   CConsoleClasslessCommand with one string parameter (its only reference, the declaration that row already carries).
// Callees: CGenericVar::GetString() const (inline, ValString +8: `add eax,8 ; push eax ; call CCharString::CCharString(const CCharString&)
//   0x0099EC30`), CCharString::ToWideString() const 0x0099E480, CWideString::operator= 0x0099B7D0 on GForceLevel (0x013B8668, dynamic initializer
//   0x01219FC0 landed), ~CWideString 0x0099B510, ~CCharString 0x0099EAE0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_CGENERICVAR_GETSTRING
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CGenericVar.h"

extern CWideString GForceLevel;                                           // 0x013B8668

void __fastcall GConsoleSetLevel(const std::vector<CGenericVar>& args)
{
    GForceLevel = args[0].GetString().ToWideString();
}
