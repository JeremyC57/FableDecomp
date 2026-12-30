// CInstance::IsFinished() -- state 6 of the decoder states at +0xF8.
// Leaf: ?IsFinished@CInstance@@QBE_NXZ
// Naming (R1, 2026-12-24): the self was ?IsMemberEqualConstant_00c38830@@YI_NPAUS@@PAX@Z.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C38830.
#define FABLE_RETAIL_CINSTANCE_PLAYBACK
#include "libpk/CInstance.h"

bool CInstance::IsFinished() const
{
    return m_state == 6;
}
