// Leaf: ??ACPackedUIntArray@@QBEKK@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CPACKEDUINTARRAY_CALCULATEBIAS
#include "engine/CPackedUIntArray.h"

unsigned long CPackedUIntArray::operator[](unsigned long index) const
{
    unsigned char bits = Bits;
    if (!bits)
        return Bias;

    unsigned long bitIndex = index * Bits;
    unsigned long wordIndex = bitIndex >> 5;
    unsigned long offset = bitIndex - (wordIndex << 5);
    const unsigned long* word = PackedInts + wordIndex;
    unsigned long value = word[0] >> offset;
    if (offset + Bits > 32)
        value |= word[1] << (32 - offset);
    return (value & BitMasks[bits]) + Bias;
}
