// Behaviour test for 0x009C3510 CFileInstaller::CActiveFile::OnReadFinished (NF415: linked): links the row object (the class is the shared
// engine/CFileInstaller.h, which declares the method). A valid handle is closed through KERNEL32!CloseHandle (the import the row calls) and reset to -1; -1 is left alone.
#include <cstdio>

extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void* attributes, int manualReset, int initialState, const char* name);
extern "C" __declspec(dllimport) int __stdcall GetHandleInformation(void* handle, unsigned long* flags);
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

int main()
{
    void* h = CreateEventA(0, 1, 0, 0);
    unsigned long flags = 0;
    bool ok = h != 0 && GetHandleInformation(h, &flags) != 0;          // open before
    static long storage[(sizeof(CFileInstaller::CActiveFile) + 3) / 4];   // SrcFileHandle is +0x00; the row uses nothing else, so no constructor runs
    CFileInstaller::CActiveFile& f = *reinterpret_cast<CFileInstaller::CActiveFile*>(storage); f.SrcFileHandle = h;
    f.OnReadFinished();
    ok = ok && f.SrcFileHandle == (void*)-1 && GetHandleInformation(h, &flags) == 0;   // closed by the row, field reset
    f.OnReadFinished();                                                 // -1: nothing to close
    ok = ok && f.SrcFileHandle == (void*)-1;
    if (!ok && h && GetHandleInformation(h, &flags)) CloseHandle(h);
    std::printf(ok ? "ONREADFINISHED_OK\n" : "ONREADFINISHED_FAIL\n");
    return ok ? 0 : 1;
}
