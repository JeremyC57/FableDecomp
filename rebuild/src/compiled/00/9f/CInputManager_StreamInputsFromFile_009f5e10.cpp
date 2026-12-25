// CInputManager::StreamInputsFromFile(const CVersion& version, const CWideString& fileName) -- open the file read-only (access 1, flags 2) in a stack CDiskFileWin32, load every event package from it, raise Loading (+0x38); the file closes with the scope
// Leaf: ?StreamInputsFromFile@CInputManager@@QAEXABVCVersion@@ABVCWideString@@@Z
// Naming (PLAN5 agent A, P4A_B2A): the callee 0x009F5D70 binds its self spelling ?LoadAllEventPackages@CInputManager@@IAEXABVCVersion@@AAVCAFile@@@Z (the callee row's own leaf; was ?LoadAllEventPackages@CInputManager@@QAEXABVCVersion@@AAVCDiskFileWin32@@@Z).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F5E10, length 87 bytes.
// Callees: CDiskFileWin32::CDiskFileWin32(const CWideString&, FileAccessType, unsigned long) @ 0x0099AD80,
// CInputManager::LoadAllEventPackages(const CVersion&, CAFile&) @ 0x009F5D70, CDiskFileWin32::Close @ 0x0099A920 (devirtualised in the
// inlined destructor after the vtable 0x0122D06C store), CWideString::~CWideString @ 0x0099B510 (Pathname at +0x18 of the file),
// CBaseClassNonCopyable::~CBaseClassNonCopyable @ 0x0099A300 (the root base).
// Shape: a 0x1c-byte frame for the file; the file name is read before the constructor pushes, the version after it; the Loading
// byte is stored between the load call and the inlined `~CDiskFileWin32() { Close(); }` sequence.
// Table (kit C_DISKFILE_2): CDiskFileWin32 comes from engine/CDiskFileWin32.h and the strings from fable_string.h; the class table 0x0122D06C is whole.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDISKFILEWIN32
#include "fable_string.h"
#include "engine/CDiskFileWin32.h"
class CVersion;

class CInputManager { public:
    virtual void v00();
    unsigned char _pad04[0x34];                     // +0x04 vectors, counters, devices
    bool          Loading;                          // +0x38
    bool          Saving;                           // +0x39
protected:
    void LoadAllEventPackages(const CVersion& version, CAFile& file);   // 0x009F5D70 (Ego_r.pdb + FableWin.pdb, protected)
public:
    void StreamInputsFromFile(const CVersion& version, const CWideString& fileName);
};

void CInputManager::StreamInputsFromFile(const CVersion& version, const CWideString& fileName)
{
    CDiskFileWin32 file(fileName, FILE_ACCESS_READ, 2);
    LoadAllEventPackages(version, (CAFile&)file);
    Loading = true;
}