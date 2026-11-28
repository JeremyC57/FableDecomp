// CTattooDef::IsInvalidCustomTattoo() const -- a custom tattoo (BankIndex -1) is invalid when its file is missing from the profile's save directory, when the base file is missing from the custom-tattoo directory, or when the two files compare equal; banked tattoos are never invalid
// Leaf: IsInvalidCustomTattoo
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00581765, length 428 bytes (`ret`). Mangled (Ego_r.pdb): ?IsInvalidCustomTattoo@CTattooDef@@QBE_NXZ.
// Callees: CTBaseSingleton<CUserProfileManager>::Get 0x0040D2A0; GetValidProfileName 0x00406350, the save directory 0x0041A650 and
//   the custom-tattoo directory 0x0041A6A0 (all __fastcall, hidden CWideString result in ecx); operator+(CWideString, CWideString)
//   0x0099BE70 / (CWideString, const wchar_t*) 0x0099BF30 (__fastcall); CCharString::ToWideString 0x0099E480; PathExists 0x00999230;
//   CDiskFileWin32 ctor 0x0099AD80 and its out-of-line dtor copy 0x00401630 (manifest "~CAIStateGroup_CreatureUseCoverBase",
//   COMDAT-folded); the two-file compare 0x00998F60 (__fastcall; manifest "IsInvalidCustomTattoo _global" is propagated).
// Data: L"\\" 0x0122DE78.
// Layout: CTattooDef BankIndex +0x34, CustomFileName +0x4c, CustomFileNameBase +0x50 (shared header CTattooDef.h offsets; the header
//   flattens the strings to PStringData pointers and declares no member functions, so `this` is a local projection).
// Shape: the singleton pointer is a named local (Get() runs before the L"\\" push, `lea edx,[eax+8]`); the two existence tests
//   nest (the first result parks in a frame byte across the temporaries' destructors, the second in bl); every path ends in one
//   `return true`, except the files-differ exit.
// Opt: odd catalog address, frame pointer: `#pragma optimize("y", off)` + `#pragma optimize("s", on)`.
#pragma optimize("y", off)
#pragma optimize("s", on)
#include <stddef.h>                                         // wchar_t
class CWideStringData;
class CWideString { public:
    CWideStringData* PStringData;
    ~CWideString();                                         // 0x0099B510
};
CWideString __fastcall operator+(const CWideString& a, const CWideString& b);        // 0x0099BE70
CWideString __fastcall operator+(const CWideString& a, const unsigned short* b);     // 0x0099BF30
// Naming (NF481 gen): 0x00998F60 ?CompareFiles@CAFile@@SI_NAAV1@0@Z (was ?FilesAreIdentical@@YI_NAAVCDiskFileWin32@@0@Z, STATIC)
class CAFile {
public:
    static bool __fastcall PathExists(const CWideString&);   // 0x00999230
public: static bool __fastcall CompareFiles(CAFile &, CAFile &);  /* NF481: PDB member added to the row's model */ };        // 0x00999230
CWideString __fastcall GetValidProfileName(const CWideString& name);   // 0x00406350
namespace NResourceDirectoryNames {
CWideString __fastcall GetTattooUserDir();                       // 0x0041A650 Ego_r.pdb (body: GetMyDocumentsDir + "My Games\\Fable\\Tattoos\\"; was GetSaveDir_0041a650)
CWideString __fastcall GetTattooDataDir();                       // 0x0041A6A0 Ego_r.pdb (body: L"Data\\Tattoos\\"; was GetCustomTattooDir)
}
class CCharStringData;
class CCharString { public:
    CCharStringData* PStringData;
    CWideString ToWideString() const;                       // 0x0099E480
};
class CUserProfileManager { public:
    unsigned char _pad00[8];
    CWideString ProfileName;                                // +0x08
    static CUserProfileManager& __fastcall Get();                      // 0x0040D2A0
};
enum FileAccessType { FILE_ACCESS_READ = 1, FILE_ACCESS_WRITE = 4 };
class CDiskFileWin32 { public:                                     // 0x1c bytes
    // vptr +0x00: the virtual destructor below (Ego_r + FableWin ??1CDiskFileWin32@@UAE@XZ)
    unsigned char _pad04[0x18];
    CDiskFileWin32(const CWideString& pathname, FileAccessType access, unsigned long flags);   // 0x0099AD80
    virtual ~CDiskFileWin32();                              // 0x00401630
};
   // 0x00998F60 (name inferred from use)
class CTattooDef { public:
    void* __vftable;
    unsigned char _pad04[0x30];
    long BankIndex;                                         // +0x34
    unsigned char _pad38[0x14];
    CCharString CustomFileName;                             // +0x4c
    CCharString CustomFileNameBase;                         // +0x50
    bool IsInvalidCustomTattoo() const;
};

bool CTattooDef::IsInvalidCustomTattoo() const
{
    if (BankIndex != -1)
        return false;
    CUserProfileManager* profiles = &CUserProfileManager::Get();
    CWideString profileDir = NResourceDirectoryNames::GetTattooUserDir() + GetValidProfileName(profiles->ProfileName) + L"\\";
    if (CAFile::PathExists(profileDir + CustomFileName.ToWideString())) {
        CWideString baseDir = NResourceDirectoryNames::GetTattooDataDir() + L"\\";
        CDiskFileWin32 file(profileDir + CustomFileName.ToWideString(), FILE_ACCESS_READ, 2);
        if (CAFile::PathExists(baseDir + CustomFileNameBase.ToWideString())) {
            CDiskFileWin32 baseFile(baseDir + CustomFileNameBase.ToWideString(), FILE_ACCESS_READ, 2);
            if (!CAFile::CompareFiles(reinterpret_cast<CAFile &>(file), reinterpret_cast<CAFile &>(baseFile)))
                return false;
        }
    }
    return true;
}