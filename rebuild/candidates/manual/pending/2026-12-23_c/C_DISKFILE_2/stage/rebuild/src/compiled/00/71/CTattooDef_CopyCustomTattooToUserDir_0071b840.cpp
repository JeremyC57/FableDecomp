// CTattooDef::CopyCustomTattooToUserDir() const -- copy a custom tattoo's base file from the custom-tattoo directory into the profile's save directory unless it is already there; false when the base file is missing or the disk has no room
// Leaf: ?CopyCustomTattooToUserDir@CTattooDef@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0071B840, length 439 bytes (`ret`). Mangled (Ego_r.pdb):
//   ?CopyCustomTattooToUserDir@CTattooDef@@QBE_NXZ.
// Callees: CTBaseSingleton<CUserProfileManager>::Get 0x0040D2A0; GetValidProfileName 0x00406350, the save directory 0x0041A650, the
//   custom-tattoo directory 0x0041A6A0 (__fastcall, hidden CWideString result); operator+ 0x0099BE70 / 0x0099BF30 (__fastcall);
//   CCharString::ToWideString 0x0099E480; PathExists 0x00999230; IsRoomForFile 0x00999AB0 (__fastcall, the source length by value);
//   CDiskFileWin32 ctor 0x0099AD80 and its inlined dtor (vtable 0x0122D06C, Close 0x0099A920, ~CWideString 0x0099B510, ~CBase
//   0x0099A300; landed SaveBinary 0x006F92A0 model); CopyFile(W) 0x00998E70 (__fastcall).
// Data: L"\\" 0x0122DE78.
// Layout: CTattooDef CustomFileName +0x4c, CustomFileNameBase +0x50 (shared header CTattooDef.h offsets; local projection because the
//   generated header flattens the strings and declares no member functions).
// Shape: the singleton pointer is a named local; the two path strings share the outer scope (their frame words stay apart from the
//   first expression's five temporaries); the copy is the one nested block, with `return true` inside it and `return false` after.
#include <stddef.h>
class CWideStringData;
// Table (kit C_DISKFILE_2): CDiskFileWin32 comes from engine/CDiskFileWin32.h and the strings from fable_string.h; the class table 0x0122D06C is whole.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CAFILE_COPYFILE
#define FABLE_RETAIL_CAFILE_ISROOMFORFILE
#include "fable_string.h"
#include "engine/CDiskFileWin32.h"
CWideString __fastcall operator+(const CWideString& a, const CWideString& b);        // 0x0099BE70
CWideString __fastcall operator+(const CWideString& a, const unsigned short* b);     // 0x0099BF30
CWideString __fastcall GetValidProfileName(const CWideString& name);   // 0x00406350
namespace NResourceDirectoryNames {
CWideString __fastcall GetTattooUserDir();                       // 0x0041A650 Ego_r.pdb (body: GetMyDocumentsDir + "My Games\\Fable\\Tattoos\\"; was GetSaveDir_0041a650)
CWideString __fastcall GetTattooDataDir();                       // 0x0041A6A0 Ego_r.pdb (body: L"Data\\Tattoos\\"; was GetCustomTattooDir)
}
class CCharStringData;
class CUserProfileManager { public:
    unsigned char _pad00[8];
    CWideString ProfileName;                                // +0x08
    static CUserProfileManager& __fastcall Get();                      // 0x0040D2A0
};
class CTattooDef { public:
    void* __vftable;
    unsigned char _pad04[0x30];
    long BankIndex;                                         // +0x34
    unsigned char _pad38[0x14];
    CCharString CustomFileName;                             // +0x4c
    CCharString CustomFileNameBase;                         // +0x50
    bool CopyCustomTattooToUserDir() const;
};

bool CTattooDef::CopyCustomTattooToUserDir() const
{
    CUserProfileManager* profiles = &CUserProfileManager::Get();
    CWideString destination = NResourceDirectoryNames::GetTattooUserDir() + GetValidProfileName(profiles->ProfileName) + L"\\" + CustomFileName.ToWideString();
    if (CAFile::PathExists(destination))
        return true;
    CWideString source = NResourceDirectoryNames::GetTattooDataDir() + CustomFileNameBase.ToWideString();
    if (!CAFile::PathExists(source))
        return false;
    CDiskFileWin32 from(source, FILE_ACCESS_READ, 2);
    if (CAFile::IsRoomForFile(from.GetLength(), destination)) {
        CDiskFileWin32 to(destination, FILE_ACCESS_CREATE, 2);
        CAFile::CopyFileW(from, to);
        return true;
    }
    return false;
}