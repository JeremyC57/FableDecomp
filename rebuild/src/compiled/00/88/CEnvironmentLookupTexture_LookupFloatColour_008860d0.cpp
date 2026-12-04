// Leaf: ?LookupFloatColour@CEnvironmentLookupTexture@NEnvironmentInternal@@QBE?AVCRGBFloatColour@@JJ@Z
// Flags: /O2 /Oy /W3
#include "engine/CEnvironmentLookupTexture.h"

namespace {
float ByteToFloat(unsigned char value)
{
    return (float)((value + 0.5) * (1.0 / 255.0));
}
}

CRGBFloatColour NEnvironmentInternal::CEnvironmentLookupTexture::LookupFloatColour(long column, long row) const
{
    const unsigned char* texel = Data + (Pitch * row + column * 4);
    return CRGBFloatColour(ByteToFloat(texel[2]), ByteToFloat(texel[1]), ByteToFloat(texel[0]), ByteToFloat(texel[3]));
}
