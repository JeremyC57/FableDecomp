// StreamReader::Close() -- slot 2 of 0x012B4F9C and 0x012B4FAC.
// Leaf: ?Close@StreamReader@@UAEXXZ
// Naming (R1, 2026-12-24): the self was ?Close@StreamReader@@UAEXXZ.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C426E0.
#include "libpk/CPKRiffReader.h"
void StreamReader::Close()
{
    m_pBuffer = 0;
    m_size = 0;
}
