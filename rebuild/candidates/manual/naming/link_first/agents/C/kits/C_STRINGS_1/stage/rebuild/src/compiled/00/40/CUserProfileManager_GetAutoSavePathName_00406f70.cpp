// CUserProfileManager::GetAutoSavePathName() const -- the full path of the auto save: create or open the profile's save directory, then add "AutoSave"
// Leaf: ?GetAutoSavePathName@CUserProfileManager@@QBE?AVCWideString@@XZ
// Flags: /O2 /Oy /W3 /GS
// Name: Ego_r.pdb and FableWin.pdb.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00406F70, built with /GS.
// Callees: CCharString(const char*, long) 0x0099EBF0, CreateSaveGame 0x00406E30, ~CCharString 0x0099EAE0, CWideString(const wchar_t*) 0x0099B6B0,
//   operator+(const wchar_t*, const CWideString&) 0x0099BFF0, ~CWideString 0x0099B510.
// Texts (retail's bytes): narrow "U:\\" 0x0122E05C, wide L"AutoSave" 0x0122DE9C, wide L"" 0x0122D70C.
// Shape: both strings are named locals in their own block; a temporary in the call gives another order of the pushes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CUSERPROFILEMANAGER_PROFILENAME_MEMBER
#define FABLE_RETAIL_CUSERPROFILEMANAGER_AUTOSAVEPATHNAME
#include "fable_string.h"
#include "engine/CUserProfileManager.h"

long __fastcall CreateSaveGame(const CCharString& root, const CWideString& name, long mode, long type, unsigned short* path, long length);   // 0x00406E30

// The size build with global optimisation, as the row had it.
#pragma optimize("g",on)
CWideString CUserProfileManager::GetAutoSavePathName() const
{
    wchar_t buf[0x104];
    bool ok;
    {
        CCharString root("U:\\");
        ok = CreateSaveGame(root, ProfileName, 3, 0, buf, 0x104) == 0;
    }
    if (ok)
    {
        CWideString name(L"AutoSave");
        return buf + name;
    }
    return CWideString(L"");
}
