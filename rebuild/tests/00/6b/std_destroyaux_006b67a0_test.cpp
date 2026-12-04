#include <cstdio>
#include <cstring>
#include <new>
#define FABLE_RETAIL_PALETTE_BUILD_PASS30
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "engine/CBlendedEnvironmentTheme.h"

using NEnvironmentInternal::CBlendedEnvironmentTheme;

namespace {
// Fidelity: scaffolding, not retail. The fixture records release calls on owned sentinel storage.
long textures[3][3];
float blends[3][3];
const void* released[18];
unsigned int releaseCount;
}

extern "C" void __cdecl free(void* pointer)
{
    for (unsigned int element = 0; element < 3; ++element) {
        for (unsigned int set = 0; set < 3; ++set) {
            if (pointer == &textures[element][set] || pointer == &blends[element][set]) {
                if (releaseCount < 18)
                    released[releaseCount] = pointer;
                ++releaseCount;
                return;
            }
        }
    }
}

CBlendedEnvironmentTheme::CBlendedEnvironmentTheme() : TimeOfDay(0.0f) {}

int main()
{
    union { double Alignment; unsigned char Bytes[3 * sizeof(CBlendedEnvironmentTheme)]; } storage;
    CBlendedEnvironmentTheme* first = reinterpret_cast<CBlendedEnvironmentTheme*>(storage.Bytes);
    for (unsigned int i = 0; i < 3; ++i) {
        new (first + i) CBlendedEnvironmentTheme;
        for (unsigned int set = 0; set < 3; ++set) {
            long* texture = &textures[i][set];
            long* textureBounds[] = {texture, texture + 1, texture + 1};
            float* blend = &blends[i][set];
            float* blendBounds[] = {blend, blend + 1, blend + 1};
            memcpy(&first[i].TextureSets[set].Textures, textureBounds, sizeof textureBounds);
            memcpy(&first[i].TextureSets[set].Blends, blendBounds, sizeof blendBounds);
        }
    }
    std::__destroy_aux(first, first, std::__false_type());
    bool pass = releaseCount == 0;
    std::__destroy_aux(first, first + 3, std::__false_type());
    pass = pass && releaseCount == 18;
    for (unsigned int i = 0; i < 3; ++i) {
        for (unsigned int set = 0; set < 3; ++set) {
            pass = pass && released[i * 6 + set * 2] == &blends[i][2 - set] &&
                released[i * 6 + set * 2 + 1] == &textures[i][2 - set];
        }
    }
    printf("006b67a0_TEST %s\n", pass ? "PASS" : "FAIL");
    return !pass;
}
