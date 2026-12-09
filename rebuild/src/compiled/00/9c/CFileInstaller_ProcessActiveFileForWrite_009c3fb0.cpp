// CFileInstaller::ProcessActiveFileForWrite(CActiveFile& active_file) -- take the file's first pending write, copy its chunk (rounded up to the file's minimum write size) into the installer's write buffer, release the chunk and start an overlapped WriteFileEx; on success drop the pending entry and count the active write, on failure raise the dirty-disc error and delete the write record
// Grade: RELOCATION_MATCH (fg.py s1, 2 grades: the 2026-10-31 local-model draft was DIFFER(358v359), 9 hunks)
// Leaf: ?ProcessActiveFileForWrite@CFileInstaller@@IAEXAAVCActiveFile@1@@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x009C3FB0, 359 bytes, `ret 4`, no frame pointer (`sub esp, 0Ch`), no EH frame, two exits
//   plus the empty-list early exit.
// Identity: Ego_r.pdb ?ProcessActiveFileForWrite@CFileInstaller@@IAEXAAVCActiveFile@1@@Z (the shared header's protected
//   declaration); FableWin.pdb 0x030493B0 the same symbol (fw_pw.txt in the row directory).
// Shape: FableWin's statement order (/Od listing 0x030493B0): the empty test and return; the CPendingWrite copied by value from
//   front(); new CActiveWrite(this, file, chunk); memset of OverlappedInfo, then Offset and hEvent; the length through
//   GFAlign(WriteLength, MinWriteSize) (?GFAlign@@YIKKK@Z, FableWin 0x01CCA800: `lea eax,[ecx+eax-1] ; div ; imul`, defined
//   below as that body); memcpy into PWriteBuffer from the record's chunk; FreeBuffer(record's chunk) then the chunk cleared;
//   WriteFileEx then pop_front and ++NoActiveWrites, else SetDirtyDiscError(true) and delete.
// Inline helpers expanded by retail: the CActiveWrite constructor (NEW overlay opt-in FABLE_RETAIL_CFILEINSTALLER_CACTIVEWRITE_CTOR,
//   FableWin 0x030495B0 body; retail stores 0x009C3FEA..0x009C3FEF under new's null test), CFileInstaller::FreeBuffer (out-of-line
//   copy 0x009C3330, landed; expanded at 0x009C4039..0x009C4076), GFAlign (0x009C4015..0x009C4026), the intrinsic memset / memcpy
//   (five stores; rep movsd / movsb), STLport list empty / front / pop_front (0x009C40A3..0x009C40B6 unlink and free the node),
//   CFileInstaller::SetDirtyDiscError (out-of-line copy 0x009C3530; its FableWin text is defined below as in every sibling row).
// Retail-volatile: 0x009C40F0 `mov al, byte ptr [eax+7Ah]` -- the discarded read of ExitThread in the inline SetDirtyDiscError(true)
//   (the shared header's volatile member, as in the landed siblings 0x009C3C20 / 0x009C53A0). The local-model draft lacked it.
// Callees: 0x00BFEA1A operator new (0x20), KERNEL32 SetEvent (IAT 0x0143FDE0, twice through esi), KERNEL32 WriteFileEx (IAT
//   0x0143FDD8) with the completion routine 0x009C3820 CFileInstaller::OnFileWriteCompletion, 0x00BFEA14 free (the list node),
//   0x00404440 CTBaseSingleton<CFileInstaller>::Get (three calls), 0x00A62920 / 0x00A629A0 CCriticalSectionLock constructor /
//   destructor, 0x00BFE9BC operator delete (the write record).
// Globals: 0x013CA814 CFileInstaller::DirtyDisc.
// Names: GFAlign and the CActiveWrite constructor are FableWin.pdb names (one PDB set, used as proven); the parameter names of the
//   constructor (pinstaller, file, pchunk) and the locals (write, pwrite, write_length) are descriptive.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCOMPRESSORZLIB
#define FABLE_RETAIL_CACOMPRESSOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CCRITICALSECTIONLOCK
#define FABLE_RETAIL_CTBASESINGLETON_GET_DECL
#define FABLE_RETAIL_CFILEINSTALLER_CACTIVEWRITE_CTOR
#define FABLE_RETAIL_WIN32_OVERLAPPED_FILE_API_PASS27
#include <string.h>
#include "engine/CFileInstaller.h"
#include "engine/CCriticalSectionLock.h"

inline unsigned long FABLE_FASTCALL GFAlign(unsigned long value, unsigned long alignment)
{
    return (value + alignment - 1) / alignment * alignment;
}

inline void CFileInstaller::FreeBuffer(CBufferChunk* pchunk)
{
    if (pchunk->Used)
    {
        pchunk->Used = false;
        ++AvailableBuffers;
        AllocatedInputBuffers -= (pchunk->IsInput ? 1 : 0);
        SetEvent(Event);
        SetEvent(DecompressionEvent);
    }
}

inline void FABLE_FASTCALL CFileInstaller::SetDirtyDiscError(bool on)
{
    CCriticalSectionLock cs(CTBaseSingleton<CFileInstaller>::Get().CriticalSection, false);
    DirtyDisc = on;
    CTBaseSingleton<CFileInstaller>::Get().ExitThread = CTBaseSingleton<CFileInstaller>::Get().ExitThread || on;
}

void CFileInstaller::ProcessActiveFileForWrite(CActiveFile& active_file)
{
    if (active_file.PendingWrites.empty())
        return;
    CPendingWrite write = active_file.PendingWrites.front();
    CActiveWrite* pwrite = new CActiveWrite(this, active_file, write.PBufferChunk);
    memset(&pwrite->OverlappedInfo, 0, sizeof(pwrite->OverlappedInfo));
    pwrite->OverlappedInfo.Offset = write.FilePos;
    pwrite->OverlappedInfo.hEvent = pwrite;
    unsigned long write_length = GFAlign(write.WriteLength, active_file.MinWriteSize);
    memcpy(PWriteBuffer, pwrite->PBufferChunk->Mem, write_length);
    FreeBuffer(pwrite->PBufferChunk);
    pwrite->PBufferChunk = 0;
    if (WriteFileEx(active_file.DstFileHandle, PWriteBuffer, write_length, &pwrite->OverlappedInfo, OnFileWriteCompletion))
    {
        active_file.PendingWrites.pop_front();
        ++NoActiveWrites;
    }
    else
    {
        SetDirtyDiscError(true);
        delete pwrite;
    }
}