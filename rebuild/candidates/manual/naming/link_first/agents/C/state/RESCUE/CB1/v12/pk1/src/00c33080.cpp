// CForwardingAudioFile::Read: hands the call to the file (table 0x012B4F60). Descriptive.
// Leaf: ?Read@CForwardingAudioFile@@UAE_NKJPAX000@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C33080, 8 bytes, thiscall (`ret 18h` in the callee), a tail call: `mov ecx, [ecx+4] ; mov eax, [ecx] ; jmp [eax+4]`;
#include "libpk/CForwardingAudioFile.h"

bool CForwardingAudioFile::Read(unsigned long count, long unused, void* a, void* b, void* c, void* d)
{
    return m_pFile->Read(count, unused, a, b, c, d);
}
