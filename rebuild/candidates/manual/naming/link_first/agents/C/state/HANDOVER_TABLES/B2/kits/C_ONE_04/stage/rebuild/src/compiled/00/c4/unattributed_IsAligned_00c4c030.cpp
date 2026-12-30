// CRACBuffer::IsAligned() const -- is (base - offset % alignment) a multiple of 4
// Leaf: ?IsAligned@CRACBuffer@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C4C030, 20 bytes.
// Shape: unsigned remainder (`xor edx,edx ; div`), subtraction from the first dword, and a test of the two low bits
// whose result is materialised as 0/1 in eax (`neg al ; sbb ; inc`).
#include "libpk/CRACBuffer.h"

bool CRACBuffer::IsAligned() const
{
    return (((unsigned long)m_pBase - m_offset % m_alignment) & 3) == 0;
}
