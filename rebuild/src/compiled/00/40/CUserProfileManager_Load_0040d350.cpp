// CUserProfileManager::Load() -- when the profile's file name is set, exists and passes the signature check, open it and read the game state from it
// Leaf: ?Load@CUserProfileManager@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0040D350, length 164 bytes (176 with padding).
// Callees: the profile path builder @ 0x004082D0 (CWideString by hidden pointer; manifest "GetDefaultVal<...>" is
// propagated), CWideString::operator!=(const wchar_t*) @ 0x0099B150, PathExists @ 0x00999230 and VerifySignature
// @ 0x00409730 (`__fastcall`), CDiskFileWin32::CDiskFileWin32(const CWideString&, FileAccessType, unsigned long)
// @ 0x0099AD80 (landed), CUserProfileManager::LoadGameState(CAFile&) @ 0x0040BCA0, CDiskFileWin32::Close @ 0x0099A920
// (landed), ~CWideString @ 0x0099B510, CBaseClassNonCopyable::~CBaseClassNonCopyable @ 0x0099A300. Literal L"" @ 0x0122D70C.
// Layout: Ego_r.pdb CUserProfileManager ProfileName (CWideString) +0x08; CDiskFileWin32 (0x1c bytes, vtable 0x0122D06C)
// Opened +0x14, Pathname +0x18 (as the landed constructor 0x0099AD80).
// Shape: the three tests chain in one `if`; the file is a block-scoped local whose inline virtual destructor stores the
// vtable, calls Close directly and destroys the pathname before the base.
typedef unsigned short wchar16;                             // wchar_t under the era defaults
// Table (kit C_DISKFILE_2): CDiskFileWin32 comes from engine/CDiskFileWin32.h and the strings from fable_string.h; the class table 0x0122D06C is whole.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CDISKFILEWIN32_ISOPEN_INLINE
#include "fable_string.h"
#include "engine/CDiskFileWin32.h"
  // 0x00409730

// Naming (NF481 gen): 0x00409730 ?VerifySignature@CUserProfileManager@@SI_NABVCWideString@@@Z (was ?VerifySignature@@YI_NABVCWideString@@@Z, STATIC)
class CUserProfileManager { public:
    void*       m_vtable;                                   // +0x00
    unsigned char _pad04[4];
    CWideString ProfileName;                                // +0x08
    bool        UseNewProfileValues;                        // +0x0c
    CWideString GetProfilePathname(const CWideString& name, bool forSaving);   // 0x004082D0 (descriptive)
protected: void LoadGameState(CAFile& file); public:      // 0x0040BCA0 (Ego_r / FableWin ?LoadGameState@CUserProfileManager@@IAEXAAVCAFile@@@Z)
    void Load();
public: static bool __fastcall VerifySignature(CWideString const &);  /* NF481: PDB member added to the row's model */ };

void CUserProfileManager::Load()
{
    CWideString path = GetProfilePathname(ProfileName, false);
    if (path != (const wchar16*)L"" && CAFile::PathExists(path) && CUserProfileManager::VerifySignature(path)) {
        CDiskFileWin32 file(path, FILE_ACCESS_READ, 2);
        if (file.IsOpen()) {
            LoadGameState(file);
            file.Close();
        }
    }
}