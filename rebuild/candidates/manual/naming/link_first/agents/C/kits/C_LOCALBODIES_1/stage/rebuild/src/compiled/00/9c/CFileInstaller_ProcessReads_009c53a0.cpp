#define FABLE_RETAIL_CTBASESINGLETON_GET_DECL   // only declared here: CTBaseSingleton::Get 0x00404440
#define FABLE_RETAIL_STLP_TREE_DEC_OUTOFLINE
// Leaf: ?ProcessReads@CFileInstaller@@IAEXXZ
// Flags: /O2 /Oy /W3 /d2inlT120
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_FILE_INSTALLER_PROCESS_READS
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCOMPRESSORZLIB
#define FABLE_RETAIL_CACOMPRESSOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CCHARSTRING_GETASLOWERCASE
#define FABLE_RETAIL_CAFILE_SPLITPATH_WIDE
#define FABLE_RETAIL_CAFILE_MODIFIEDTIME_WACKY
#define FABLE_RETAIL_CCRITICALSECTIONLOCK
#define FABLE_RETAIL_STLP_TREE_MFIND_DECL
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_BODY
#include "engine/CFileInstaller.h"
#include "engine/CAFile.h"
#include "engine/CCriticalSectionLock.h"
#include <string.h>
#ifdef _MSC_VER
#pragma intrinsic(memcmp)
#endif


inline void FABLE_FASTCALL CFileInstaller::SetDirtyDiscError(bool on)
{
    CCriticalSectionLock cs(CTBaseSingleton<CFileInstaller>::Get().CriticalSection, false);
    DirtyDisc = on;
    CTBaseSingleton<CFileInstaller>::Get().ExitThread = CTBaseSingleton<CFileInstaller>::Get().ExitThread || on;
}

bool CFileInstaller::IsFileCopyNecessary(CCountedPointer<CFileInfo const>& file) const
{
    const CWideString& source = file->SrcPath;
    const CWideString& dest = file->DstPath;
    if (!CAFile::PathExists(source) || !CAFile::PathExists(dest))
        return true;
    void* sourceFile = CreateFileW(source, 0x80000000, 1, 0, 3, 0x8000001, 0);
    void* destFile = CreateFileW(dest, 0x80000000, 1, 0, 3, 0x8000001, 0);
    if (sourceFile == (void*)-1) {
        SetDirtyDiscError(true);
        if (destFile != (void*)-1)
            CloseHandle(destFile);
        return false;
    }
    if (destFile == (void*)-1) {
        CloseHandle(sourceFile);
        return true;
    }
    CWideString ext;
    CAFile::SplitPath(source, 0, 0, 0, &ext);
    std::map<CCharString,CCharString>::const_iterator found = CompressedFileTypes.find(ext.ToCharString().GetAsLowerCase());
    if (found == CompressedFileTypes.end()) {
        LARGE_INTEGER sourceSize;
        if (!GetFileSizeEx(sourceFile, &sourceSize)) {
            CloseHandle(sourceFile);
            CloseHandle(destFile);
            SetDirtyDiscError(true);
            return false;
        }
        LARGE_INTEGER destSize;
        if (!GetFileSizeEx(destFile, &destSize)) {
            CloseHandle(sourceFile);
            CloseHandle(destFile);
            return true;
        }
        if (memcmp(&sourceSize, &destSize, sizeof(LARGE_INTEGER)) != 0) {
            CloseHandle(sourceFile);
            CloseHandle(destFile);
            return true;
        }
    }
    CloseHandle(sourceFile);
    CloseHandle(destFile);
    if (IgnoreTimeStampWhenCopying)
        return false;
    ULONGLONG sourceTime = CAFile::GetFileModifiedTimeAsSomeWackyWin32BigNumber(source);
    ULONGLONG destTime = CAFile::GetFileModifiedTimeAsSomeWackyWin32BigNumber(dest);
    if (destTime >= sourceTime && destTime - sourceTime > 30000000)
        return true;
    if (sourceTime > destTime && sourceTime - destTime > 30000000)
        return true;
    return false;
}
CFileInstaller::CActiveFile::CActiveFile(CCountedPointer<const CFileInfo>& fileInfo)
    : CurrentSrcOffset(0)
    , NoBytesRead(0)
    , NoBytesWritten(0)
    , InputSize(0)
    , OutputSize(0)
    , PFileInfo(fileInfo)
    , MinWriteSize(0)
    , MinReadSize(0)
    , Decompressor()
    , PendingWrites()
    , PendingDecompression()
    , DecompressSrcPos(0)
    , DecompressDstPos(0)
    , PDecompressSrcBuffer(0)
    , PDecompressDstBuffer(0)
    , DecompressDstUsed(0)
    , DecompressFinish(false)
{
}
inline void CFileInstaller::CActiveFile::OnReadFinished()
{
    if (SrcFileHandle != (void*)-1) {
        CloseHandle(SrcFileHandle);
        SrcFileHandle = (void*)-1;
    }
}
void CFileInstaller::ProcessReads()
{
    if (NoActiveWrites + NoActiveReads >= 1)
        return;
    if (PCurrentReadFile && PCurrentReadFile->IsReadFinished()) {
        PCurrentReadFile->OnReadFinished();
        PCurrentReadFile = 0;
    }
    while (PCurrentReadFile == 0 && !FilesToCopy.empty()) {
        CCountedPointer<const CFileInfo> info = FilesToCopy.front();
        if (IsFileCopyNecessary(info)) {
            ActiveFiles.push_back(CActiveFile(info));
            StartReadingFile(ActiveFiles.back());
            PCurrentReadFile = &ActiveFiles.back();
            FilesToFinish.push_back(info);
        } else {
            CompletedFiles.insert(info->SrcPath.ToCharString());
        }
        FilesToCopy.pop_front();
        if (FilesToFinish.empty() && FilesToCopy.empty())
            Completed = true;
    }
    if (PCurrentReadFile)
        ProcessActiveFileForRead(*PCurrentReadFile);
}