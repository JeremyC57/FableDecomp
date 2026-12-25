// CLHFile::GetBlockSize() (descriptive; CLHFile / LHA::CFile have no PDB symbols) -- vtable 0x0129F094
// Leaf: ?GetBlockSize@CLHFile@@UAEIXZ
// (RTTI .?AVCLHFile@@ : LHA::CFile) slot 2. Maps the open CThreadedFile's device to its block size:
// device 0 -> 0x200, device 1 -> 0x800, anything else (or no / closed file) -> 1. The slot-1 block read
// (0xADD240) multiplies this by its block index and block count to build the byte offset / length.
// CThreadedFile members from Ego_r.pdb (DeviceID +0x04, Length +0x10, OpenFlag +0x19; sizeof 0x1C).
// Naming (kit C_SOUNDMGR_1, 2026-12-25): slot of LHA::CFile in Ego_r.pdb and FableWin.pdb, class table 0x0129F094 (engine/CLHFile.h). The self was ?GetBlockSize@CLHFile@@UAEJXZ.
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

unsigned int CLHFile::GetBlockSize()
{
    CThreadedFile* file = File.Data;
    if (file && file->OpenFlag) {
        if (file->DeviceID == 0)
            return 0x200;
        if (file->DeviceID == 1)
            return 0x800;
    }
    return 1;
}
