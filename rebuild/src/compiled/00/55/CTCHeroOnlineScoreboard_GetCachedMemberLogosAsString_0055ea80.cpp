// CTCHeroOnlineScoreboard::GetCachedMemberLogosAsString() -- "<member count>\r\n" then, per member in ClanMembers, "<id>\r\n<cached logo extension or 0>\r\n" (extension from the first SaveDir\MemberData\<id>\logo.* file)
// Leaf: ?GetCachedMemberLogosAsString@CTCHeroOnlineScoreboard@@AAE?AVCCharString@@XZ
// Flags: /GS
// Retail: Fable.exe @ 0x0055EA80, 560 bytes, `ret 4` (hidden CCharString result), /GS cookie (the file-name buffer is
// wchar_t[262], the sibling 0x0055FC90's form: the frame fixes 524 bytes, the split is inferred). Ego_r.pdb `?GetCachedMemberLogosAsString@CTCHeroOnlineScoreboard@@AAE?AVCCharString@@XZ`
// (the manifest labels this row GetCachedClanLogosAsString, propagated from the 0x0055E850 twin; it walks ClanMembers).
// Callees: CCharString() 0x0099E4B0, GFIntToCharString 0x0099F830 (__fastcall hidden result), CCharString::operator+=
// (const CCharString&) 0x0099F0A0 / (const char*) 0x0099F100, ~CCharString 0x0099EAE0, GetScoreboardImageCacheDir 0x0041A5B0 (__fastcall
// hidden CWideString result), operator+(const CWideString&, const wchar_t*) 0x0099BF30, ~CWideString 0x0099B510,
// CCharString::ToWideString 0x0099E480, CWideString::operator+= 0x0099B8D0 / 0x0099B940, CCharString(const char*, long)
// 0x0099EBF0, CAFile::StartFileScan 0x00999760, CWideString(const wchar_t*) 0x0099B6B0, CWideString::GetLength 0x0099B220,
// CWideString::ToCharString 0x0099B2C0, CCharString::GetSubString 0x0099EC70, CCharString::operator= 0x0099EFB0,
// CCharString(const CCharString&) 0x0099EC30.
// Layout: engine/CTCHeroOnlineScoreboard.h (MyClans +0x38, ClanMembers +0x40: STLport lists, one node pointer; CClanMember::MemberID is
// the node's second value dword, +0x0c).
// Header port (agent DEF72, 2026-12-09, run sbclan; DEF71 DEBT 0055e850 0055ea80): every row-local model is gone (CCharString / CWideString,
//   CAFile, the made-up CList / SListNode list and its out-of-line size(), the class). The list is std::list<CClanMember>
//   (FABLE_RETAIL_STLP_LIST); the member is declared by the new add-only opt-in FABLE_RETAIL_CTCHEROONLINESCOREBOARD_CACHEDLOGOS; 0x0041A5B0
//   comes from fable_resource_directories.h (FABLE_RETAIL_NRESOURCEDIRECTORYNAMES_SCOREBOARDIMAGECACHEDIR). Self and bytes unchanged.
// Shape: list size() is the inline node-count walk; CCharString::GetLength is inline.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_SUBSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTCHEROONLINESCOREBOARD_MEMBERS
#define FABLE_RETAIL_CTCHEROONLINESCOREBOARD_CACHEDLOGOS
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_NRESOURCEDIRECTORYNAMES_SCOREBOARDIMAGECACHEDIR
#include "fable_string.h"
#include "engine/fable_script_text.h"
#include "engine/CAFile.h"
#include "engine/CTCHeroOnlineScoreboard.h"
#include "fable_resource_directories.h"

CCharString CTCHeroOnlineScoreboard::GetCachedMemberLogosAsString()
{
    CCharString result;
    result += GFIntToCharString(ClanMembers.size());
    result += "\r\n";
    for (std::list<CClanMember>::iterator it = ClanMembers.begin(); it != ClanMembers.end(); ++it) {
        result += GFIntToCharString(it->MemberID);
        result += "\r\n";
        CWideString path = NResourceDirectoryNames::GetScoreboardImageCacheDir() + L"MemberData\\";
        path += GFIntToCharString(it->MemberID).ToWideString();
        path += L"\\logo.*";
        CCharString extension("0", -1);
        CAFile::CFileScanInfo handle;
        wchar_t file_name[262];
        if (CAFile::StartFileScan(path, handle, file_name)) {
            CWideString name(file_name);
            long start = path.GetLength() - 1;
            CCharString file = name.ToCharString().GetSubString(start, name.GetLength());
            extension = file.GetSubString(0, file.GetLength() - 4);
        }
        result += extension;
        result += "\r\n";
    }
    return result;
}
