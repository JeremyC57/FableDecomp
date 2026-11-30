// CWorld::DeleteCheckPointSave() -- delete the check-point auto-save: when the profile's check-point save path exists, delete it through the drive manager, then delete its ".hs" companion file when that exists too (static)
// Leaf: ?DeleteCheckPointSave@CWorld@@SIXXZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0049E740, 114 bytes, plain `ret` (static __fastcall, no arguments).
//   PDB name ?DeleteCheckPointSave@CWorld@@SIXXZ.
// Callees: 0x0040D2A0 CTBaseSingleton<CUserProfileManager>::Get (static, returns the manager reference), 0x00408040
//   CUserProfileManager::GetAutoSaveCheckPointPathName() const (hidden CWideString result pushed first), 0x00999230
//   CAFile::PathExists(const CWideString&) (static __fastcall), 0x009E4BC0 CDriveManager::DeleteFileW(const CWideString&)
//   (__fastcall, result dropped), 0x0099BF30 operator+(const CWideString&, const wchar_t*) (__fastcall, hidden result in
//   ecx), 0x0099B510 ~CWideString. String L".hs" 0x01236A74. Global 0x013CAA28 the system drive manager counted
//   pointer (object word +0, as the landed CSystemManager::Uninitialise 0x009A60D0 models it).
// NF511 (F510-1, P4 / P5 form): the drive manager is CTBaseSingletonNoDefaultAlloc<CDriveManager>'s private static PClass
//   (0x013CAA28; datum_witnesses: the initializer row 0x0122A830 binds it), read through the header's public inline Get
//   (`return *PClass;`), which this TU expands; the stand-in extern g_DriveManager is gone.
// Shape: two named CWideString locals (the path, then path + L".hs" in the inner scope, destroyed before the path);
//   the counted pointer's object is read per call (`mov ecx,[13CAA28h]`), the path argument pushed around it.
// Label correction: catalogued as `_global::DeleteCheckPointSave`; the PDB places it on CWorld (static).
// NF512 (F511-1): the self is defined on the shared header's CWorld (the retail branch's landed PASS26 opt-in declares
//   `static void FABLE_FASTCALL DeleteCheckPointSave();`, Ego_r.pdb / FableWin.pdb ?DeleteCheckPointSave@CWorld@@SIXXZ), so the
//   stand-in CWorld_Methods scope goes; that branch brings fable_string.h, whose CWideString / operator+(const CWideString&,
//   const wchar_t*) replace the row's local copies (the same out-of-line 0x0099B510 / 0x0099BF30 spellings).
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_QUEST_COMPLETION_SAVE_PASS26
#include "engine/CWorld.h"

class CAFile { public:
    static bool __fastcall PathExists(const CWideString& path);                        // 0x00999230
};

class CUserProfileManager { public:
    CWideString GetAutoSaveCheckPointPathName() const;                                 // 0x00408040
public:
    static CUserProfileManager& __fastcall Get();   // 0x0040D2A0
};

template <class T>
struct CTBaseSingleton {
    static T& __fastcall Get();                                                        // 0x0040D2A0 (CUserProfileManager)
};

enum EDriveReturn { DRIVE_OK };
class CDriveManager { public:
    EDriveReturn DeleteFileW(const CWideString& path);                                  // 0x009E4BC0
};

#include "engine/CTBaseSingletonNoDefaultAlloc.h"   // CTBaseSingletonNoDefaultAlloc<CDriveManager>::PClass 0x013CAA28

void FABLE_FASTCALL CWorld::DeleteCheckPointSave()
{
    CWideString path = CUserProfileManager::Get().GetAutoSaveCheckPointPathName();
    if (CAFile::PathExists(path)) {
        CTBaseSingletonNoDefaultAlloc<CDriveManager>::Get().DeleteFileW(path);
        CWideString hsPath = path + L".hs";
        if (CAFile::PathExists(hsPath))
            CTBaseSingletonNoDefaultAlloc<CDriveManager>::Get().DeleteFileW(hsPath);
    }
}