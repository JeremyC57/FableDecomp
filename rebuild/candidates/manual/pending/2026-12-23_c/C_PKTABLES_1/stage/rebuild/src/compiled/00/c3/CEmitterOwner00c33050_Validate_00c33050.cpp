// CForwardingAudioFile::Close: closes the file and gives this object back to its manager (table 0x012B4F60, slot 3). Descriptive.
// Leaf: ?Close@CForwardingAudioFile@@UAEXXZ
// Naming (R1, 2026-12-24): the self was ?Validate@CEmitterOwner_00c33050@@QAEXXZ.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C33050, length 32 bytes.
#include "libpk/CForwardingAudioFile.h"

void CForwardingAudioFile::Close()
{
    m_pFile->Close();
    m_pOwner->ReleaseFileObject(this);
}
