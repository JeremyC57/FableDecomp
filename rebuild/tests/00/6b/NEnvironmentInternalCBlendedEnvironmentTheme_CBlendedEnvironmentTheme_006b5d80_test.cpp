#include <cstdio>
#include <cstring>
#include <new>
#include "engine/CBlendedEnvironmentTheme.h"

using NEnvironmentInternal::CBlendedEnvironmentTheme;

namespace {
// Fidelity: scaffolding, not retail. Record actual releases on fixture buffer addresses.
long textures[3];
float blends[3];
const void* released[6];
unsigned int releaseCount;
}

extern "C" void __cdecl free(void* pointer)
{
    for (unsigned int j = 0; j < 3; ++j) {
        if (pointer == &textures[j] || pointer == &blends[j]) {
            if (releaseCount < 6)
                released[releaseCount] = pointer;
            ++releaseCount;
            return;
        }
    }
}

CBlendedEnvironmentTheme::CBlendedEnvironmentTheme() : TimeOfDay(0.0f) {}

int main()
{
    union { double Alignment; unsigned char Bytes[sizeof(CBlendedEnvironmentTheme)]; } storage;
    CBlendedEnvironmentTheme* value = new (storage.Bytes) CBlendedEnvironmentTheme;
    for (unsigned int set = 0; set < 3; ++set) {
        long* texture = &textures[set];
        long* textureBounds[] = {texture, texture + 1, texture + 1};
        float* blend = &blends[set];
        float* blendBounds[] = {blend, blend + 1, blend + 1};
        memcpy(&value->TextureSets[set].Textures, textureBounds, sizeof textureBounds);
        if (set != 1)
            memcpy(&value->TextureSets[set].Blends, blendBounds, sizeof blendBounds);
    }
    value->~CBlendedEnvironmentTheme();
    const bool pass = releaseCount == 5 && released[0] == &blends[2] && released[1] == &textures[2] &&
        released[2] == &textures[1] && released[3] == &blends[0] && released[4] == &textures[0];
    printf("006b5d80_TEST %s\n", pass ? "PASS" : "FAIL");
    return !pass;
}
