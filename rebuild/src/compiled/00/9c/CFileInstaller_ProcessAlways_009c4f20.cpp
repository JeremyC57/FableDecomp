// CFileInstaller::ProcessAlways() -- process a queued read completion under the lock; bank a finished current write; retire every finished active file at the head of the list; then start writing the next active file
// PCompletedRead keeps its qualifier from engine/CFileInstaller.h: the read-completion thread writes it, and Fable.exe reads it again for the push after the null test (`cmp [ebp+74h],esi ; je ; mov ecx,[ebp+74h]`).
// Leaf: ?ProcessAlways@CFileInstaller@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009C4F20, 490 bytes, thiscall `ret`. Name: Ego_r.pdb ?ProcessAlways@CFileInstaller@@IAEXXZ (protected).
// Callees: CCriticalSectionLock ctor 0x00A62920 / dtor 0x00A629A0; CFileInstaller::PostFileReadCompletion 0x009C4120 (Ego_r IAE);
//   list<CCountedPointer<const CFileInfo> >::remove 0x009C6E50; CActiveFile::OnWriteFinished 0x009C38C0;
//   CWideString::ToCharString() const 0x0099B2C0 (Ego_r QBE; bindings carry ConvertToCharString spellings);
//   _Rb_tree<CCharString,...>::insert_unique 0x004AC380; ~CCharString 0x0099EAE0; ~CCompressorZlib 0x00A3ACC0 (UAE);
//   StartWritingFile(CActiveFile&, unsigned long) 0x009C3660 (Ego_r IAE); free 0x00BFEA14 (STLport nodes); operator delete 0x00BFE9BC.
// Shape: ProcessFileReadCompletion (0x009C42F0) is a same-TU non-inline member that VC7.1 inlines; the head-of-list
//   loop tests `!empty() && front().IsWriteFinished()` and takes front() again in the body (retail's `lea esi,[eax+8]`
//   before the OutputSize read); the implicit ~CActiveFile expands the two STLport list dtors, the decompressor dtor and
//   the CCountedPointer dtor inside list::erase. Layout: engine/CFileInstaller.h.
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCOMPRESSORZLIB
#define FABLE_RETAIL_CACOMPRESSOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_REMOVE_DECL
#define FABLE_RETAIL_CCRITICALSECTIONLOCK
#define FABLE_RETAIL_CFILEINSTALLER_CACTIVEFILE_IMPLICIT_DTOR
#include "engine/CFileInstaller.h"
#include "engine/CCriticalSectionLock.h"
inline bool CFileInstaller::CActiveFile::IsWriteFinished() const { return OutputSize != 0 && NoBytesWritten >= OutputSize; }
void CFileInstaller::ProcessFileReadCompletion()
{
    CCriticalSectionLock lock(CriticalSection, false);
    if (PCompletedRead) {
        PostFileReadCompletion(PCompletedRead);
        PCompletedRead = 0;
    }
}

void CFileInstaller::ProcessAlways()
{
    ProcessFileReadCompletion();
    if (PCurrentWriteFile && PCurrentWriteFile->IsWriteFinished()) {
        NoTotalBytesWritten += PCurrentWriteFile->OutputSize;
        PCurrentWriteFile = 0;
    }
    while (!ActiveFiles.empty() && ActiveFiles.front().IsWriteFinished()) {
        CActiveFile& file = ActiveFiles.front();
        FilesToFinish.remove(file.PFileInfo);
        file.OnWriteFinished();
        CompletedFiles.insert(file.PFileInfo->SrcPath.ToCharString());
        ActiveFiles.pop_front();
        if (FilesToFinish.empty() && FilesToCopy.empty())
            Completed = true;
    }
    if (PCurrentWriteFile == 0 && !ActiveFiles.empty()) {
        CActiveFile& file = ActiveFiles.front();
        if (!file.PFileInfo->Decompress)
            StartWritingFile(file, file.InputSize);
        PCurrentWriteFile = &ActiveFiles.front();
    }
}
