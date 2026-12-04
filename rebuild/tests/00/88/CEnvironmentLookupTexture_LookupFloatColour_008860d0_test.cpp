#include <cstdio>
#include <cstring>
#include "engine/CEnvironmentLookupTexture.h"

int main()
{
    unsigned char bytes[50];
    memset(bytes, 251, sizeof bytes);
    const NEnvironmentInternal::CEnvironmentLookupTexture lookup = {3, 3, 17, bytes};
    unsigned int cases = 0;
    unsigned int differences = 0;
    for (int row = 0; row < 3; ++row) {
        for (int column = 0; column < 3; ++column) {
            unsigned char* pixel = bytes + 17 * row + 4 * column;
            for (int shift = 0; shift < 256; ++shift) {
                for (int channel = 0; channel < 4; ++channel)
                    pixel[channel] = static_cast<unsigned char>(shift + 19 * channel);
                const CRGBFloatColour result = lookup.LookupFloatColour(column, row);
                const float expected[] = { (float)((pixel[2] + 0.5) / 255.0),
                                           (float)((pixel[1] + 0.5) / 255.0),
                                           (float)((pixel[0] + 0.5) / 255.0),
                                           (float)((pixel[3] + 0.5) / 255.0) };
                differences += (memcmp(&result, expected, sizeof expected) != 0);
                ++cases;
            }
        }
    }
    printf("008860d0_TEST %s (%u cases)\n", differences ? "FAIL" : "PASS", cases);
    return differences != 0;
}
