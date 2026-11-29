// Leaf: ?GetPitch@CAudioParamBlock@@QBEMMG@Z
#include "libpk/CAudioParamBlock.h"

float FABLE_FASTCALL MultiplyMaskedFactors(float value, const float* factors, unsigned long mask, unsigned long count);

float CAudioParamBlock::GetPitch(float value, unsigned short mask) const
{
    float pitch = MultiplyMaskedFactors(value, m_pitchFactors, mask, 8);
    if (pitch < 0.25f)
        return 0.25f;
    if (pitch > 4.0f)
        return 4.0f;
    return pitch;
}
