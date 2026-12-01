// CUserProfileManager::DeleteProfile(const CWideString& profileName) -- delete every entry of the profile's save directory that exists and is a file, then delete the directory itself
// Leaf: ?DeleteProfile@CUserProfileManager@@QAEXABVCWideString@@@Z
// Flags: /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x00407040, 384 bytes, /GS cookie frame (0x230), `ret 4`.
// Callees: GetValidProfileName(const CWideString&) @ 0x00406350 and NResourceDirectoryNames::GetSaveDir() @ 0x0041A540
//          (both `__fastcall`, hidden result in ecx), operator+(CWideString, CWideString) @ 0x0099BE70 / (CWideString,
//          const wchar_t*) @ 0x0099BF30, CWideString(const wchar_t*) @ 0x0099B6B0, ~CWideString @ 0x0099B510, the CAFile
//          find-first @ 0x00999760 / find-next @ 0x00999850, PathExists @ 0x00999230, IsPathFile @ 0x00999A30 (all
//          `__fastcall`), CDriveManager::DeleteFileW @ 0x009E4BC0 and DeleteDirectory @ 0x009E4B70 on the drive manager held
//          by the static counted pointer @ 0x013CAA28, __security_check_cookie @ 0x00BFE9F9. Signatures from FableWin.pdb.
// Layout: the find handle is 8 bytes and the find data 0x20C (MAX_PATH wide name + a dword), as the landed
//          CMainGameComponent::GenerateMetFilesFromLugFiles (0x00418C3B); wchar_t is `unsigned short` in this lane.
// Shape: the directory name is one expression `GetSaveDir() + GetValidProfileName(name) + L"\\"` (right operand first);
//          the file tests are a named bool built from implicit-conversion temporaries (construction flags in ebx); the
//          entry and the directory are passed as implicit conversions too.
class CWideStringData;
class CWideString { public:
    CWideStringData* PStringData;
    CWideString(const unsigned short* text);    // 0x0099B6B0
    ~CWideString();                             // 0x0099B510
};
CWideString __fastcall operator+(const CWideString& a, const CWideString& b);         // 0x0099BE70
CWideString __fastcall operator+(const CWideString& a, const unsigned short* b);      // 0x0099BF30
CWideString __fastcall GetValidProfileName(const CWideString& name);                 // 0x00406350
namespace NResourceDirectoryNames {
    CWideString __fastcall GetSaveDir();                                              // 0x0041A540
}
struct CFindFileData {
    unsigned short FileName[260];
    unsigned long  Attributes;
};
class CAFile {
public:
    class CFileScanInfo {
    public:
        bool Stopped;                                   // +0x00
        long SearchHandle;                              // +0x04
    };
    static bool __fastcall PathExists(const CWideString&);   // 0x00999230
    static bool __fastcall StartFileScan(const CWideString& pattern, CFileScanInfo& info, unsigned short* firstFile);   // 0x00999760
    static bool __fastcall ScanNextFile(const CWideString& pattern, CFileScanInfo& info, unsigned short* nextFile);     // 0x00999850
    // NF75 (round 7, land1117fu q10940): IsPathFile is CAFile's static member (engine/CAFile.h; ?IsPathFile@CAFile@@SI_NABVCWideString@@@Z, as
    //   the landed 0x0049EF50 / 0x005955AB bind it); was a namespace-level free function.
    static bool __fastcall IsPathFile(const CWideString& path);                       // 0x00999A30
};                                 // 0x00999230

// F571-2 (WH2A): the drive manager is engine/CDriveManager.h's flat class (FABLE_RETAIL_CDRIVEMANAGER: Ego_r.pdb / FableWin.pdb
//   ?DeleteFileW@CDriveManager@@QAE?AW4EDriveReturn@@ABVCWideString@@@Z, the self of 0x009E4BC0; FABLE_RETAIL_CDRIVEMANAGER_DELETEDIRECTORY:
//   ?DeleteDirectory@CDriveManager@@QAE?AW4EDriveReturn@@ABVCWideString@@@Z, the self of 0x009E4B70). Same two words as the old model.
#define FABLE_RETAIL_CDRIVEMANAGER
#define FABLE_RETAIL_CDRIVEMANAGER_DELETEDIRECTORY
#include "engine/CDriveManager.h"
// NF510 (F508-9, P4 form): the drive manager is CTBaseSingletonNoDefaultAlloc<CDriveManager>'s private static PClass (0x013CAA28;
// datum_witnesses: the initializer row 0x0122A830 binds it), read through the header's public inline Get (`return *PClass;`), which this TU expands.
#include "engine/CTBaseSingletonNoDefaultAlloc.h"

class CUserProfileManager {
public:
    void DeleteProfile(const CWideString& profileName);
};

void CUserProfileManager::DeleteProfile(const CWideString& profileName)
{
    CWideString directory = NResourceDirectoryNames::GetSaveDir() + GetValidProfileName(profileName) + (const unsigned short*)L"\\";
    CWideString pattern = directory + (const unsigned short*)L"*";
    CAFile::CFileScanInfo handle;
    CFindFileData data;
    if (CAFile::StartFileScan(pattern, handle, data.FileName)) {
        do {
            bool isFile = CAFile::PathExists(data.FileName) && CAFile::IsPathFile(data.FileName);
            if (isFile)
                CTBaseSingletonNoDefaultAlloc<CDriveManager>::Get().DeleteFileW(data.FileName);
        } while (CAFile::ScanNextFile(pattern, handle, data.FileName));
    }
    CTBaseSingletonNoDefaultAlloc<CDriveManager>::Get().DeleteDirectory(directory);
}