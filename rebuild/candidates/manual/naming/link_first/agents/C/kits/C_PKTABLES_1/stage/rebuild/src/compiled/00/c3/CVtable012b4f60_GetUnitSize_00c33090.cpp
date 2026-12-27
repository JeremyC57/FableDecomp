// CForwardingAudioFile::GetUnitSize: hands the call to the file (table 0x012B4F60). Descriptive.
// Leaf: ?GetUnitSize@CForwardingAudioFile@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C33090, 8 bytes, thiscall (no arguments), a tail call: `mov ecx, [ecx+4] ; mov eax, [ecx] ; jmp [eax+8]`;
#include "libpk/CForwardingAudioFile.h"

unsigned long CForwardingAudioFile::GetUnitSize()
{
    return m_pFile->GetUnitSize();
}
