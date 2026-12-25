// CForwardingAudioFile::GetSize: hands the call to the file (table 0x012B4F60). Descriptive.
// Leaf: ?GetSize@CForwardingAudioFile@@UAE_NPAK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C33070, 7 bytes, thiscall (`ret 4` in the callee), a tail call: `mov ecx, [ecx+4] ; mov eax, [ecx] ; jmp [eax]`;
#include "libpk/CForwardingAudioFile.h"

bool CForwardingAudioFile::GetSize(unsigned long* size)
{
    return m_pFile->GetSize(size);
}
