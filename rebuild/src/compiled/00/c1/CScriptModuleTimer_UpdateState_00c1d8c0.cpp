// CStreamedSample::ReadIntoBuffer(manager, buffer): asks for the blocks of the sample; the reader answers when they are in the buffer.
// Leaf: ?ReadIntoBuffer@CStreamedSample@@UAEJPAUCSoundEventManager@@PAUCStreamBuffer@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1D8C0, 101 bytes.
// Identity: slot 1 of table 0x012B32A0, the sample that stays in the bank file and is read block by block; the name is that of the slot in CSample (table 0x012B3404), descriptive: libpk has no PDB or RTTI.
// Naming (kit C_BANK_CLASS_1, 2026-12-23): the self was ?UpdateState@CScriptModuleTimer@@UAEJPAUCSoundEventManager@@PAUCStreamBuffer@@@Z.
#define FABLE_RETAIL_BANK_CLASS
#include "libpk/CStreamSoundBank.h"
#include "libpk/CSoundSystemOwner.h"
#include "libpk/CStreamBuffer.h"

long CStreamedSample::ReadIntoBuffer(CSoundEventManager* manager, CStreamBuffer* buffer)
{
    if (!m_pHost->m_pStream)
        return -1;
    bool asked = m_pHost->m_pStream->Read(GetFirstBlock(), GetBlockCount(), GetReadLength(), buffer->GetPoolData(manager), reinterpret_cast<CPooledResource*>(buffer), (long)m_pHost->m_pSystem->EventManager->HelperA);
    return asked ? 0 : -1;
}
