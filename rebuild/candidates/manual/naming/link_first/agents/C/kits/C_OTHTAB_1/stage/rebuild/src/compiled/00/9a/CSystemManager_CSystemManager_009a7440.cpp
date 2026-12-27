// CSystemManager::CSystemManager() -- CInitBaseClass base, own vtable, then the member constructors: seven empty counted pointers, the two wide strings, the profile-manager counted pointer and the application-name string
// Leaf: ??0CSystemManager@@QAE@XZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009A7440, length 118 bytes.
// Callees: CInitBaseClass::CInitBaseClass @ 0x0099A310, CWideString::CWideString() @ 0x0099AED0 (twice; catalog label says
// CCharString), CCharString::CCharString() @ 0x0099E4B0. Vtable 0x0129AFFC.
// Shape: every zero store is an inline CCountedPointer ctor (one shared `xor edi,edi` after the vtable store), the string
// members are out-of-line ctors in declaration order; nothing else is initialised.
// Class: engine/CSystemManager.h with the retail layout: one counted pointer more than the PDB (0x178) at +0x7c, then PFontManager +0x84 (retail is 8 bytes larger from
// there on: WinAppName +0xA0, ProfileManager +0xF8, TempPath +0x164, ApplicationName +0x168).
#define FABLE_RETAIL_CSYSTEMMANAGER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CINITBASECLASS_VALIDATE
#define FABLE_RETAIL_CSYSTEMMANAGER_LIFETIME_PASS23
#define FABLE_RETAIL_CSYSTEMMANAGER_FONTMANAGER
#define FABLE_RETAIL_MOVIE_PARSE_PASS29
#define FABLE_RETAIL_CSYSTEMMANAGER_APPLICATIONNAME
#include "fable_string.h"
#include "engine/CSystemManager.h"

CSystemManager::CSystemManager()
{
}
