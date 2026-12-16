// CDriveManager::DriveExists(wchar_t driveLetter) -- probe a drive by changing into its root ("X:\"): 3 when that fails, else restore the previous working directory and return 1
// Leaf: ?DriveExists@CDriveManager@@QAE?AW4EDriveReturn@@G@Z
// Naming (P4A_C7H, R11 tier B + caller match 0x009E4DA0): Ego_r + FableWin DriveExists returns the enum EDriveReturn (enumerator names are not
//   in the PDB name sets: the values are written as casts, as 0x009E4B70). The name sets spell the parameter `_W` (native wchar_t); retail is
//   built without /Zc:wchar_t (catalog flags /O2 /Oy /W3 /GS), so the emitted spelling is `G`, the one 0x009E4DA0 already binds. Was QAEJG.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009E4AE0, length 138 bytes (+ int3 padding). Flags: /GS (security cookie @ 0x0139C8A8).
// Callees: GetCurrentWorkingDirectory @ 0x00997F80 (`__fastcall`, the CWideString result through the hidden pointer in ecx, no arguments; the
// manifest label "CInputProcessMain_GetCameraPath" is propagated), _wchdir @ 0x00BFEAFE (CRT, __cdecl), CWideString::operator const wchar_t*
// @ 0x0099AF00, CWideString::~CWideString @ 0x0099B510 (once per return path), __security_check_cookie @ 0x00BFE9F9.
// `this` is unused (`ret 4`); the engine header CDriveManager.h declares the two words but no methods, so the class is modelled locally with
// the same layout (as the landed CDriveManager::DeleteFile 0x009E4BC0). wchar_t is `unsigned short` under the era defaults.
// Shape: a 0x10-byte /GS frame -- the saved working directory at +0, the four-character root string at +4, the cookie at +0xc; the letter
// is loaded as a word and the string completed with immediate word stores (':', '\\', 0) after its address is pushed; `jne` on the
// _wchdir result leads to the failure tail (destructor, `mov eax,3`) placed last, the success path (the `if` body) changes back and returns
// 1 first; the `!= 0` early-return form inverts the block order.
// Flags: /GS
typedef unsigned short wchar16;

extern "C" int __cdecl _wchdir(const wchar16* path);   // 0x00BFEAFE

class CWideString { public:
    wchar16* m_pchData;
    operator const wchar16*() const;         // 0x0099AF00
    ~CWideString();                          // 0x0099B510
};
class CAFile {
public:
    static CWideString __fastcall GetCurrentPath();   // 0x00997F80
};   // 0x00997F80

class CSystemManager;
enum EDriveReturn { };                       // enumerator names not in the PDB name sets; 1 / 3 used here

class CDriveManager { public:
    void*           __vftable;               // +0x00
    CSystemManager* SystemManager;           // +0x04
    EDriveReturn DriveExists(wchar16 driveLetter);
};

EDriveReturn CDriveManager::DriveExists(wchar16 driveLetter)
{
    CWideString workingDirectory = CAFile::GetCurrentPath();
    wchar16 root[4];
    root[0] = driveLetter;
    root[1] = 0x3a;                          // ':'
    root[2] = 0x5c;                          // '\\'
    root[3] = 0;
    if (_wchdir(root) == 0) {
        _wchdir(workingDirectory);
        return (EDriveReturn)1;
    }
    return (EDriveReturn)3;
}