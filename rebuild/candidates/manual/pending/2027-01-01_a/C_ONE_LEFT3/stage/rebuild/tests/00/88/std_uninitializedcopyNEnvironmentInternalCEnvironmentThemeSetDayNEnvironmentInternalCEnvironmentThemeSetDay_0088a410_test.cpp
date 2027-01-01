#include <cstdio>
#include <new>
#define FABLE_RETAIL_PALETTE_BUILD_PASS30
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR_C
#include "engine/CEnvironmentThemeResourcePallette.h"

using NEnvironmentInternal::CBlendedEnvironmentTheme;
using NEnvironmentInternal::CEnvironmentThemeSetDay;

// The row calls the copy constructor of its themes, 0x008899C0.
template std::vector<CBlendedEnvironmentTheme>::vector(const std::vector<CBlendedEnvironmentTheme>&);

typedef std::vector<CBlendedEnvironmentTheme> Themes;
typedef std::vector<CEnvironmentThemeSetDay> Days;

CBlendedEnvironmentTheme::CBlendedEnvironmentTheme() : TimeOfDay(0.0f) {}

namespace std {
template<> CEnvironmentThemeSetDay* __fastcall __uninitialized_copy<CEnvironmentThemeSetDay*,CEnvironmentThemeSetDay*>(
    CEnvironmentThemeSetDay*, CEnvironmentThemeSetDay*, CEnvironmentThemeSetDay*, const __false_type&);
}

namespace {
// The first and only member of the shared day type is CArray<CBlendedEnvironmentTheme>.
Themes& themes(CEnvironmentThemeSetDay& value)
{
    return *reinterpret_cast<Themes*>(&value);
}

void setKey(CEnvironmentThemeSetDay& day, float value)
{
    themes(day).push_back(CBlendedEnvironmentTheme());
    themes(day).back().TimeOfDay = value;
}

bool hasKey(CEnvironmentThemeSetDay& day, float value)
{
    return themes(day).size() == 1 && themes(day)[0].TimeOfDay == value;
}
}

int main()
{
    bool pass = true;
    CEnvironmentThemeSetDay source[4];
    for (int i = 0; i < 4; ++i)
        setKey(source[i], 41.0f + i);
    union { double Alignment; unsigned char Bytes[4 * sizeof(CEnvironmentThemeSetDay)]; } storage;
    CEnvironmentThemeSetDay* destination = reinterpret_cast<CEnvironmentThemeSetDay*>(storage.Bytes);
    CEnvironmentThemeSetDay* result = std::__uninitialized_copy(source, source + 4, destination, std::__false_type());
    pass = result == destination + 4;
    for (int i = 0; i < 4; ++i) {
        pass = pass && hasKey(destination[i], 41.0f + i) && themes(destination[i]).begin() != themes(source[i]).begin();
        destination[i].~CEnvironmentThemeSetDay();
    }
    printf("0088a410_TEST %s\n", pass ? "PASS" : "FAIL");
    return !pass;
}
