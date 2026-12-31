// CThing::IsSameScriptName(CCharString name) const -- the find_if predicate of the holy-site searches: is the thing's script name this name?
// Leaf: ?IsSameScriptName@CThing@@QBE_NVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0048BC70, 65 bytes, thiscall (the CCharString by value on the stack, destroyed by the
//   callee: ~CCharString 0x0099EAE0), `ret 4`. _stricmp 0x00BFEBA8 (the MSVCR71 import thunk) of the two texts (each from GetAsCharArray: NullChar 0x0129AAF4 for a null string);
//   the script name is CThing::ScriptName +0x74 (GetScriptName, inline).
// Name: Ego_r.pdb 0x004961D0 and FableWin.pdb 0x01ACFBC0, in both next to ??RCFillListIfPlayerStart / the _Find_if over CThingHolySite* whose predicate is
//   binder2nd<const_mem_fun1_t<bool, CThing, CCharString> >. CPlayer::LocateCharacterStartHolySite 0x00488B20 and CWorld::TeleportHeroToHSP 0x004A0940 bind it with
//   mem_fun; 0x0048CC60 is that find_if instance. Was IsThingScriptNamed, a free `__fastcall` function (descriptive).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_GETSCRIPTNAME
#define FABLE_RETAIL_CTHING_ISSAMESCRIPTNAME
#include "engine/CThing.h"
extern "C" int __cdecl _stricmp(const char* a, const char* b);   // 0x00BFEBA8, the MSVCR71.DLL import thunk

bool CThing::IsSameScriptName(CCharString name) const
{
    return _stricmp(GetScriptName().GetAsCharArray(), name.GetAsCharArray()) == 0;
}
