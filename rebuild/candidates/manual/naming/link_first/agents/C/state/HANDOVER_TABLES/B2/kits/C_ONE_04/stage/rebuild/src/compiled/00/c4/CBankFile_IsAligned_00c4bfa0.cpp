// CRACBuffer::IsAligned(unsigned long value)  @ 0x00c4bfa0 -- is the value a multiple of the alignment
// Leaf: ?IsAligned@CRACBuffer@@QAE_NK@Z
// mov eax,[esp+4]; xor edx,edx; div [ecx+0xc]; mov eax,edx; neg;sbb;inc; ret 4
#include "libpk/CRACBuffer.h"

bool CRACBuffer::IsAligned(unsigned long value)
{
    return (value % m_alignment) == 0;
}
