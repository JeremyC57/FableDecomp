// CFileInstaller::CActiveFile::OnReadFinished() -- close the source file handle and mark it closed
// Leaf: ?OnReadFinished@CActiveFile@CFileInstaller@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009C3510, 25 bytes, thiscall.
// Name: Ego_r.pdb 0x00B119D0 (25 bytes, the retail size) + FableWin.pdb 0x0304C970; SrcFileHandle is +0x00 of the class.
// Pick-any: the landed 0x009C53A0 CFileInstaller::ProcessReads defines the member inline, with this text, and its object holds the same copy.
// Callee: KERNEL32!CloseHandle, IAT 0x0143FE30.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_FILE_INSTALLER_PROCESS_READS
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCOMPRESSORZLIB
#define FABLE_RETAIL_CACOMPRESSOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#include "engine/CFileInstaller.h"
inline void CFileInstaller::CActiveFile::OnReadFinished()
{
    if (SrcFileHandle != (void*)-1) {
        CloseHandle(SrcFileHandle);
        SrcFileHandle = (void*)-1;
    }
}
namespace {
// Fidelity: scaffolding, not retail: taking the address makes VC7.1 emit the inline member as its COMDAT. Never called.
void (CFileInstaller::CActiveFile::*AddressOfOnReadFinished())()
{
    return &CFileInstaller::CActiveFile::OnReadFinished;
}
}
