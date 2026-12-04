#include <cstdio>
#include <cstring>
#include <new>
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "engine/CEnvironmentThemeResourcePallette.h"

using NEnvironmentInternal::CBlendedEnvironmentTheme;
using NEnvironmentInternal::CEnvironmentThemeSetDay;

namespace {
// Fidelity: scaffolding, not retail. The arrays are only the typed range storage used during the test.
union ThemeStorage {
    double Alignment;
    unsigned char Bytes[sizeof(CBlendedEnvironmentTheme)];
} themes[2];
long textures[2];
const void* released[4];
unsigned int releaseCount;
}

extern "C" void __cdecl free(void* pointer)
{
    for (unsigned int j = 0; j < 2; ++j) {
        if (pointer == themes[j].Bytes || pointer == &textures[j]) {
            if (releaseCount < 4)
                released[releaseCount] = pointer;
            ++releaseCount;
            return;
        }
    }
}

CBlendedEnvironmentTheme::CBlendedEnvironmentTheme() : TimeOfDay(0.0f) {}

int main()
{
    union { double Alignment; unsigned char Bytes[3 * sizeof(CEnvironmentThemeSetDay)]; } storage;
    CEnvironmentThemeSetDay* first = reinterpret_cast<CEnvironmentThemeSetDay*>(storage.Bytes);
    for (unsigned int i = 0; i < 3; ++i)
        new (first+i) CEnvironmentThemeSetDay;
    for (unsigned int i = 0; i < 2; ++i) {
        CBlendedEnvironmentTheme* value = new (themes[i].Bytes) CBlendedEnvironmentTheme;
        long* texture = &textures[i];
        long* textureBounds[] = {texture, texture + 1, texture + 1};
        memcpy(&value->TextureSets[0].Textures, textureBounds, sizeof textureBounds);
        CBlendedEnvironmentTheme* themeBounds[] = {value, value + 1, value + 1};
        memcpy(first + i, themeBounds, sizeof themeBounds);
    }
    std::__destroy_aux(first, first, std::__false_type());
    bool pass = releaseCount == 0;
    std::__destroy_aux(first, first + 3, std::__false_type());
    pass = pass && releaseCount == 4 && released[0] == &textures[0] && released[1] == themes[0].Bytes &&
        released[2] == &textures[1] && released[3] == themes[1].Bytes;
    printf("006b6ff0_TEST %s\n", pass ? "PASS" : "FAIL");
    return !pass;
}
