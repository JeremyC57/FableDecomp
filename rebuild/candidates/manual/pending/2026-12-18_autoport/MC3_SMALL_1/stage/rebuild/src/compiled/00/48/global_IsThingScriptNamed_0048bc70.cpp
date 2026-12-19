// IsThingScriptNamed(CThing* thing, CCharString name) -- the find_if predicate of the holy-site searches: is the thing's script name this name?
// Leaf: ?IsThingScriptNamed@@YI_NPAVCThing@@VCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0048BC70, 65 bytes, `__fastcall` (thing in ecx, the CCharString by value on the stack, destroyed by the
//   callee: ~CCharString 0x0099EAE0), `ret 4`. _stricmp 0x00BFEBA8 (the MSVCR71 import thunk) of the two texts (each from GetAsCharArray: NullChar 0x0129AAF4 for a null string);
//   the script name is CThing::ScriptName +0x74 (GetScriptName, inline).
// New manifest row (missing-code inventory, kit MC3_SMALL_1): no manifest line held it; the landed CPlayer::LocateCharacterStartHolySite 0x00488B20 and
//   CWorld::TeleportHeroToHSP 0x004A0940 bind it through std::ptr_fun / bind2nd (the find_if instance 0x0048CC60 calls it). Name: the spelling those
//   callers bind (descriptive: no PDB names it).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_GETSCRIPTNAME
#include "engine/CThing.h"
extern "C" int __cdecl _stricmp(const char* a, const char* b);   // 0x00BFEBA8, the MSVCR71.DLL import thunk

bool __fastcall IsThingScriptNamed(CThing* thing, CCharString name)
{
    return _stricmp(thing->GetScriptName().GetAsCharArray(), name.GetAsCharArray()) == 0;
}
