// CStreamedSample::CopyData(void* buffer): reads the blocks of the sample and waits for them.
// Leaf: ?CopyData@CStreamedSample@@UAEJPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1D950, 76 bytes.
// Identity: slot 2 of table 0x012B32A0, the sample that stays in the bank file and is read block by block; the name is that of the slot in CSample (table 0x012B3404), descriptive: libpk has no PDB or RTTI.
// Naming (kit C_BANK_CLASS_1, 2026-12-23): the self was ?DispatchTimes@CScriptModuleTimer@@UAEJPAX@Z.
#define FABLE_RETAIL_BANK_CLASS
#include "libpk/CStreamSoundBank.h"

struct CAIStateGroup_00c1df70 {                                         // the waiting read; its own row still has this name
    CStreamBlockReader* m_pStream;
    bool InitializeAndDispatch(void* a, void* b, void* c, void* d);     // 0x00C1DF70
};

long CStreamedSample::CopyData(void* buffer)
{
    CStreamBlockReader* stream = m_pHost->m_pStream;
    if (!stream)
        return -1;
    CAIStateGroup_00c1df70 read;
    read.m_pStream = stream;
    return read.InitializeAndDispatch((void*)GetFirstBlock(), (void*)GetBlockCount(), (void*)GetReadLength(), buffer) ? 0 : -1;
}
