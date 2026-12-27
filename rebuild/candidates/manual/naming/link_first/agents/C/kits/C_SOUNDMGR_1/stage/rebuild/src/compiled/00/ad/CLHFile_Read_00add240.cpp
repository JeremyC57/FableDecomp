// CLHFile::Read(unsigned long block, unsigned long blockCount, unsigned long reserved, void* buffer, void* userData, LHA::CFileReadCallback* callback) -- queue an asynchronous block read of the open threaded file, completing through a one-shot CLHFileCompletionCallback
// Leaf: ?BlockRead@CLHFile@@UAE_NIIIPAX0PAVCCallback@CFile@LHA@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00ADD240, 0xED bytes (+ int3 padding), thiscall, `ret 18h`, returns true when
// the read was queued.
// Identity: CLHFile vtable 0x0129F094 slot 1 (RTTI .?AVCLHFile@@ over LHA::CFile; slots 0 / 2 / 3 / 4 are the landed
// GetSize 0x00ADD160, block-size query 0x00ADD190 (0x200 / 0x800 / 1), Close 0x00ADD330 and the deleting destructor
// 0x00ADD5F0). The slot name is inferred from the body (no symbol). Layout from the constructor 0x00ADD380:
// CCountedPointer<CThreadedFile> m_pFile +4/+8, +0xC, bool m_bIsWMA +0x10 (set when the file name ends ".WMA").
// FableWin.pdb: CThreadedFile.OpenFlag +0x19; CThreadedFileObjectDesc {PDst, FilePos, Size, PCallback,
// QueueWhenFinished +0x10, Priority +0x14} whose constructor gives {0, 0, 0, 0, true, 3}. The two priority words
// 0x0139945C (4) / 0x01399460 (3) are initialised data. Catalog "NHeroInformationScreens_CAnimationEntry_Construct"
// is propagated.
// Callees: scalar operator new @ 0x00BFEA1A (0xC-byte callback), CBaseClassNonCopyable::CBaseClassNonCopyable @
// 0x0099A2F0, this object's block-size virtual (slot 2, twice), CThreadedFile::AddObject(const desc&) @ 0x0098F350.
// Shape: `if (file && file->OpenFlag) { desc; desc.PCallback = new CLHFileCompletionCallback(callback, userData);
// desc.FilePos = GetBlockSize() * block; desc.PDst = buffer; desc.Size = GetBlockSize() * blockCount;
// desc.QueueWhenFinished = false; desc.Priority = m_bIsWMA ? 4-word : 3-word (if/else); m_pFile->AddObject(desc);
// return true; } return false;` -- VC7.1 duplicates the queue-and-return tail into both priority arms.
// Model (2026-12-22, kit B_DELDTOR_3): CThreadedFileCallback is the shared engine/CThreadedFileCallback.h with a compiler-generated destructor, so this copy of its deleting destructor equals 0x009BDC30.
// Naming (kit C_SOUNDMGR_1, 2026-12-25): slot of LHA::CFile in Ego_r.pdb and FableWin.pdb, class table 0x0129F094 (engine/CLHFile.h). The self was ?Read@CLHFile@@UAE_NKKKPAX0PAVCFileReadCallback@LHA@@@Z.
#define FABLE_RETAIL_CTHREADEDFILECALLBACK_COMPGEN_DTOR   // compiler-generated in Ego_r.pdb, FableWin.pdb and Ego_d.pdb
#include "engine/CThreadedFileCallback.h"              // class table 0x0129B388; CBaseClassNonCopyable() 0x0099A2F0, ~CBaseClassNonCopyable 0x0099A300

class CThreadedFileObjectDesc {                             // FableWin.pdb, 0x18 bytes
public:
    void*                  PDst;                            // +0x00
    unsigned long          FilePos;                         // +0x04
    unsigned long          Size;                            // +0x08
    CThreadedFileCallback* PCallback;                       // +0x0C
    bool                   QueueWhenFinished;               // +0x10
    EThreadedFilePriority  Priority;                        // +0x14
    CThreadedFileObjectDesc()
        : PDst(0), FilePos(0), Size(0), PCallback(0), QueueWhenFinished(true), Priority(THREADED_FILE_PRIORITY_NORMAL) { }
};

class CThreadedFile {                                       // FableWin.pdb, 0x1C bytes
public:
    virtual ~CThreadedFile();
    long          DeviceID;                                 // +0x04
    void*         FileHandle;                               // +0x08
    void*         Filename;                                 // +0x0C CWideString
    unsigned long Length;                                   // +0x10
    unsigned long PhysicalSortKey;                          // +0x14
    bool          OpenedForWrite;                           // +0x18
    bool          OpenFlag;                                 // +0x19
    unsigned long AddObject(const CThreadedFileObjectDesc& desc);   // 0x0098F350
};

#include "engine/CLHFile.h"

class CLHFileCompletionCallback : public CThreadedFileCallback {   // vtable 0x0129F084, 0xC bytes
public:
    LHA::CFile::CCallback* m_pClientCallback;              // +0x4
    void*                   m_pUserData;                    // +0x8
    CLHFileCompletionCallback(LHA::CFile::CCallback* callback, void* userData)
        : m_pClientCallback(callback), m_pUserData(userData) { }
    virtual void OnFileReadCompletion(bool success);        // 0x00ADD130
};

extern EThreadedFilePriority g_LHFileStreamedReadPriority;  // 0x0139945C (4)
extern EThreadedFilePriority g_LHFileReadPriority;          // 0x01399460 (3)

bool CLHFile::BlockRead(unsigned int block, unsigned int blockCount, unsigned int, void* buffer, void* userData, CCallback* callback)
{
    CThreadedFile* file = File.Data;
    if (file && file->OpenFlag) {
        CThreadedFileObjectDesc desc;
        desc.PCallback = new CLHFileCompletionCallback(callback, userData);
        desc.FilePos = GetBlockSize() * block;
        desc.PDst = buffer;
        desc.Size = GetBlockSize() * blockCount;
        desc.QueueWhenFinished = false;
        if (IsWMA)
            desc.Priority = g_LHFileStreamedReadPriority;
        else
            desc.Priority = g_LHFileReadPriority;
        File->AddObject(desc);
        return true;
    }
    return false;
}
