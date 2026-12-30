// CInstance::IsIdle() -- state 0 of the decoder states at +0xF8.
// Leaf: ?IsIdle@CInstance@@QBE_NXZ
// Naming (R1, 2026-12-24): the self was ?IsMemberNull_00c38840@@YI_NPAUS@@PAX@Z.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C38840.
#define FABLE_RETAIL_CINSTANCE_PLAYBACK
#include "libpk/CInstance.h"

bool CInstance::IsIdle() const
{
    return m_state == 0;
}
