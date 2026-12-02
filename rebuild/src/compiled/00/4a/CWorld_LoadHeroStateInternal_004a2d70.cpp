// CWorld::LoadHeroStateInternal(const CWideString& name) -- load "<name>.hs" from the profile directory (a missing file is fine) with SerialisingHeroState latched for the load; a loaded region-leaving autosave companion is then deleted from the drive
// Leaf: ?LoadHeroStateInternal@CWorld@@IAE_NABVCWideString@@@Z (Ego_r.pdb, protected)
// Retail: Fable.exe @ 0x004A2D70, 277 bytes, `ret 4`.
// Body: file = name + L".hs" (__fastcall operator+ 0x0099BF30, L".hs" 0x01236A74); path = CUserProfileManager::Get()
// (0x0040D2A0).GetPathNameFromFileName(file, false) (0x00408120); !PathExists(path) (__fastcall 0x00999230) -> true.
// Else SerialisingHeroState = true; loaded = LoadGameStateInternal(path, false) (0x004A21F0); latch false; if loaded:
// autosave = Get().GetAutoSaveRegionLeavingPathName() (0x004080B0, builds "AutoSave" + ".rl") + L".hs"; inline
// CWideString == (same block, null tests, STLport size compare, __char_traits_base<wchar_t, wint_t>::compare 0x00403C60); equal ->
// CTBaseSingletonNoDefaultAlloc<CDriveManager>::Get().DeleteFileW(autosave) (0x009E4BC0, static counted pointer 0x013CAA28). ~CWideString 0x0099B510.
// Layout: CWorld SerialisingHeroState +0x102 (PDB +0x10E), as the landed SaveHeroStateInternal 0x004A00E0.
// Names: 0x004080B0 is GetAutoSaveRegionLeavingPathName (".rl" literal 0x0122DEC0); the landed 0x004A00E0 header calls it
// GetAutoSaveCheckPointPathName (wrong).
// Shape: the inline == is the STLport `size() == size() && compare(..., size())` form (a named length or a
// separate size test rotates esi/ecx); path reuses the dead `name` argument slot; the load result stays in bl across the three destructors; the
// missing-file exit (nested success path) returns true with its own destructor pair at the end.
// Opt: /O2 (16-aligned entry).
// Layout (supersedes any local-model note above): engine/CWorld.h now has the retail STLport 4.6 offsets, so the data
//   members come from the shared header; the class below keeps only the declarations this body needs.
#include "fable_compiler.h"
#define CWorld CWorldDonor
#include "engine/CWorld.h"
#undef CWorld
#include <stddef.h>   // wchar_t = unsigned short under VC7.1 without /Zc:wchar_t

namespace std {
template <class _CharT, class _IntT> class __char_traits_base { public:   // STLport 4.6 char_traits.h; wint_t == unsigned short
    static int __cdecl compare(const _CharT* __s1, const _CharT* __s2, unsigned int __n);   // 0x00403C60
};
}
class CWideStringData { public:                                // STLport basic_string<wchar_t> + NoRefs
    unsigned short* _M_start;
    unsigned short* _M_finish;
    unsigned short* _M_end_of_storage;
    long            NoRefs;
    unsigned long size() const { return (unsigned long)(_M_finish - _M_start); }
};
class CWideString { public:
    CWideStringData* PStringData;
    ~CWideString();                                     // 0x0099B510
    FABLE_FORCEINLINE bool operator==(const CWideString& other) const
    {
        if (PStringData == other.PStringData)
            return true;
        if (PStringData == 0 || other.PStringData == 0)
            return false;
        return PStringData->size() == other.PStringData->size()
            && std::__char_traits_base<unsigned short, unsigned short>::compare(PStringData->_M_start, other.PStringData->_M_start, PStringData->size()) == 0;
    }
};
CWideString __fastcall operator+(const CWideString& left, const wchar_t* right);   // 0x0099BF30
class CAFile {
public:
    static bool __fastcall PathExists(const CWideString&);   // 0x00999230
};   // 0x00999230

class CUserProfileManager { public:
    static CUserProfileManager& __fastcall Get();       // 0x0040D2A0 CTBaseSingleton<CUserProfileManager>::Get
    CWideString GetPathNameFromFileName(const CWideString& file, bool b) const;   // 0x00408120
    CWideString GetAutoSaveRegionLeavingPathName() const;   // 0x004080B0
};
// C15 (wfr3, HEADER_QUEUE F-WH2A-1): the drive manager comes from engine/CDriveManager.h under FABLE_RETAIL_CDRIVEMANAGER, which declares the
// PDB ?DeleteFileW@CDriveManager@@QAE?AW4EDriveReturn@@ABVCWideString@@@Z (Ego_r.pdb / FableWin.pdb; <windows.h>'s DeleteFile macro); the
// result is dropped, so the long -> EDriveReturn return type changes no byte.
#define FABLE_RETAIL_CDRIVEMANAGER
#include "engine/CDriveManager.h"
// NF510 (F508-9, P4 form): the drive manager is CTBaseSingletonNoDefaultAlloc<CDriveManager>'s private static PClass (0x013CAA28;
// datum_witnesses: the initializer row 0x0122A830 binds it), read through the header's public inline Get (`return *PClass;`), which this TU expands.
#include "engine/CTBaseSingletonNoDefaultAlloc.h"

class CWorld : public CWorldDonor {
 public:
    protected: bool LoadGameStateInternal(const CWideString& path, bool b); public:   // 0x004A21F0
 protected:
    bool LoadHeroStateInternal(const CWideString& name);
};

bool CWorld::LoadHeroStateInternal(const CWideString& name)
{
    CWideString file = name + L".hs";
    CWideString path = CUserProfileManager::Get().GetPathNameFromFileName(file, false);
    if (CAFile::PathExists(path))
    {
        SerialisingHeroState = true;
        bool loaded = LoadGameStateInternal(path, false);
        SerialisingHeroState = false;
        if (loaded)
        {
            CWideString autosave = CUserProfileManager::Get().GetAutoSaveRegionLeavingPathName() + L".hs";
            if (path == autosave)
                CTBaseSingletonNoDefaultAlloc<CDriveManager>::Get().DeleteFileW(autosave);
        }
        return loaded;
    }
    return true;
}