// CMusicManager::RegisterMusic() -- for every music entry of the sound definition builds the source and destination names ("Data\\Sound\\" + the
//   file name), swaps ".wma" for ".ogg" in each, inserts (ID, entry) into the registered-music map, then sorts the map once if it is dirty
// Leaf: ?RegisterMusic@CMusicManager@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006BE080, 628 bytes (plain `ret`). Caller: CMusicManager::CMusicManager 0x006BE300 (landed).
// Callees: CDefStringTable::GetString 0x009D49B0 on the global table 0x013CA828, CCharString::ToWideString 0x0099E480,
//   ~CCharString 0x0099EAE0, NResourceDirectoryNames::GetDVDMusicDir 0x0041A3F0 / GetHDMusicDir 0x0041A3D0 (byte-identical `__fastcall` bodies
//   that return L"Data\\Sound\\" 0x0122F4EC), operator+(const CWideString&, const CWideString&) 0x0099BE70, CWideString(const wchar_t*) 0x0099B6B0
//   (L".ogg" 0x01230C48, L".wma" 0x01230C3C), the CWideString copy 0x0099B720, ~CWideString 0x0099B510, CWideString::Replace 0x0099C1E0,
//   vector<pair<long, CRegisteredMusicEntry> >::push_back 0x006BF410 and std::sort of the pair range 0x006BF6A0 (both landed).
// Layout (retail): CSoundDef::MusicEntries is a 12-byte STLport vector at +0x54; CMusicManager::PSoundDef +0x18, RegisteredMusic +0x1C
//   (vector +0x1C, Compare +0x28, Dirty +0x29), as in the landed constructor.
// Shape: CDefString::ToWideString (inline in lib_definition_string.hpp, FableWin.pdb; home 0x00415D90) is expanded at both places: its CCharString
//   dies before the directory call; CVectorMap::Insert sets Dirty between the pair and entry destructors.
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CSOUNDDEF_ENTRY_VECTORS
#define FABLE_RETAIL_CSOUNDDEF_MUSICSETENTRIES
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CMUSICMANAGER_REGISTEREDMUSICENTRY_CTOR
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_TOWIDESTRING_INLINE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CDefPointer.h"
#include "engine/CVectorMap.h"
#include "engine/CSoundDef.h"
#include "engine/CMusicManager.h"

namespace NResourceDirectoryNames {
CWideString FABLE_FASTCALL GetDVDMusicDir();    // 0x0041A3F0
CWideString FABLE_FASTCALL GetHDMusicDir();     // 0x0041A3D0
}

void CMusicManager::RegisterMusic()
{
    for (unsigned long i = 0; i < PSoundDef->MusicEntries.size(); ++i) {
        const CMusicEntry& entry = PSoundDef->MusicEntries[i];
        CWideString src = NResourceDirectoryNames::GetDVDMusicDir() + entry.Filename.ToWideString();
        CWideString dst = NResourceDirectoryNames::GetHDMusicDir() + entry.Filename.ToWideString();
        src.Replace(L".wma", L".ogg");
        dst.Replace(L".wma", L".ogg");
        RegisteredMusic.Insert(entry.ID, CRegisteredMusicEntry(src, dst, entry.Gain, entry.CacheToHD));
    }
    RegisteredMusic.Update();
}
