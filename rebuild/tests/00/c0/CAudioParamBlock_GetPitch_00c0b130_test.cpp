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

#include <stdio.h>
#include <stdlib.h>
static const float* expected_factors;
static unsigned long expected_mask;
static float expected_value;
static unsigned calls;
void CAudioParamBlock::SetSlot(unsigned long, void*, void*) { abort(); }
float FABLE_FASTCALL MultiplyMaskedFactors(float value, const float* factors, unsigned long mask, unsigned long count)
{
    if (factors != expected_factors || mask != expected_mask || value != expected_value || count != 8) abort();
    ++calls;
    for (unsigned i = 0; i < count; ++i)
        if (mask & (1ul << i)) value *= factors[i];
    return value;
}
int main()
{
    CAudioParamBlock block;
    const float base[] = {-1.0f, 0.0f, 0.125f, 0.25f, 0.5f, 1.0f, 2.0f, 4.0f, 16.0f};
    const int exponent[] = {-2, -1, 0, 1, 2, -2, 1, 2};
    for (unsigned i = 0; i < 8; ++i)
        block.m_pitchFactors[i] = (exponent[i] < 0) ? 1.0f / (1 << -exponent[i]) : (float)(1 << exponent[i]);
    expected_factors = block.m_pitchFactors;
    for (unsigned mask = 0; mask < 65536; ++mask) {
        int sum = 0;
        for (unsigned i = 0; i < 8; ++i) if (mask & (1u << i)) sum += exponent[i];
        const float factor = (sum < 0) ? 1.0f / (1 << -sum) : (float)(1 << sum);
        for (unsigned sample = 0; sample < sizeof(base)/sizeof(base[0]); ++sample) {
            expected_mask = mask;
            expected_value = base[sample];
            const float product = base[sample] * factor;
            const float expected = (product < 0.25f) ? 0.25f : ((product > 4.0f) ? 4.0f : product);
            if (block.GetPitch(base[sample], (unsigned short)mask) != expected) return 1;
        }
    }
    if (calls != 65536u * 9u) return 2;
    puts("00c0b130_TEST PASS 589824");
    return 0;
}
