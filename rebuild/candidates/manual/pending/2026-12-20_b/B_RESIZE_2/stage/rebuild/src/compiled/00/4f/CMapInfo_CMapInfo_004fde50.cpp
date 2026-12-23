// CMapInfo::CMapInfo() -- the two dwords at +0x10 / +0x14 cleared, the three CCharStrings at +0x18 / +0x1c / +0x2c default-constructed (0x0099E4B0), then Clear (0x004FDDE0)
// Leaf: ??0CMapInfo@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004FDE50, length 48 bytes.
// Callees: CCharString::CCharString @ 0x0099E4B0, CMapInfo::Clear @ 0x004FDDE0. Shape: no vtable, `this` in esi, one zero register, `ret`.
// Name: Ego_r.pdb ??0CMapInfo@@QAE@XZ. PMap (+0x10) is a CCountedPointer<CMap>; the strings are LevelName, LevelScriptName and SerialiseScript.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CMAPINFO_CLEAR_CTOR                   // 0x004FDE50 expanded, 0x004FDDE0 called
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CMapInfo.h"
#include <new>
void Fable_Use_004fde50(void* p) { new (p) CMapInfo; }     // scaffolding: makes the compiler emit the inline constructor
