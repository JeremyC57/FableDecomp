// CLHFile::GetSize(unsigned long* size) -- when the counted file data (+4) exists and is open (+0x19) write its size (+0x10) to the out-pointer and return true
// Leaf: ?GetLength@CLHFile@@UAE_NPAI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00ADD160, length 48 bytes.
// Vtable 0x0129F094 slot 0 (labelled vfunc_0). No callees. Shape: the data object in eax, the open byte in cl, `mov al,1` / `xor al,al`, `ret 4`.
// Naming (kit C_SOUNDMGR_1, 2026-12-25): slot of LHA::CFile in Ego_r.pdb and FableWin.pdb, class table 0x0129F094 (engine/CLHFile.h). The self was ?GetSize@CLHFile@@UAE_NPAK@Z.
#include "engine/CLHFile.h"
class CWideString;
enum EThreadedFileDeviceID { };
class CThreadedFile {                                       // FableWin.pdb, 0x1C bytes
public:
    virtual ~CThreadedFile();
    EThreadedFileDeviceID DeviceID;                         // +0x04
    void*         FileHandle;                               // +0x08
    void*         Filename;                                 // +0x0C CWideString
    unsigned long Length;                                   // +0x10
    unsigned long PhysicalSortKey;                          // +0x14
    bool          OpenedForWrite;                           // +0x18
    bool          OpenFlag;                                 // +0x19
};

bool CLHFile::GetLength(unsigned int* length)
{
    CThreadedFile* file = File.Data;
    if (file && file->OpenFlag) {
        *length = file->Length;
        return true;
    }
    return false;
}
