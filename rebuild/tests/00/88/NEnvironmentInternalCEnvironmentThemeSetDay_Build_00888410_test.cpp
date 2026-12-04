#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#include <cstdio>
#include <cstring>
#define FABLE_RETAIL_PALETTE_BUILD_PASS30
#define FABLE_RETAIL_PALETTE_DAY_ASSIGNMENT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CENVIRONMENTDEF_PARENT
#define FABLE_RETAIL_CENVIRONMENTTHEMEDAYSETDEF
#define FABLE_RETAIL_CARRAY
#include "fable_string.h"
#include "engine/CEnvironmentDef.h"
#include "engine/CEnvironmentThemeDaySetDef.h"
#include "engine/CEnvironmentThemeResourcePallette.h"
#include "engine/CEnvironmentLookupTexture.h"
#include "engine/CGameDefinitionManager.h"

using namespace NEnvironmentInternal;

namespace {
// Fidelity: scaffolding, not retail. These are references to read-only data in the function under test.
template<class T> union FixtureStorage {
    double Alignment;
    unsigned char Bytes[sizeof(T)];
};
const CEnvironmentDef* expectedEnvironment;
const CEnvironmentLookupTexture* expectedLookup;
const CEnvironmentThemeDaySetDef* expectedDay;
const CEnvironmentThemeDef* firstTheme;
const CBlendedEnvironmentTheme* firstOutput;
unsigned int calls;
bool pass = true;
}

CBlendedEnvironmentTheme::CBlendedEnvironmentTheme() : TimeOfDay(-17.0f) {}
CBlendedEnvironmentTheme::~CBlendedEnvironmentTheme() {}

void CBlendedEnvironmentTheme::BuildFromSource(const CEnvironmentDef& environment,
    const CEnvironmentLookupTexture& lookup, const CEnvironmentThemeDaySetDef& day,
    const CEnvironmentThemeDef& theme, long column)
{
    if (calls == 0)
        firstOutput = this;
    pass = pass && &environment == expectedEnvironment && &lookup == expectedLookup && &day == expectedDay &&
        &theme == firstTheme + calls && column == expectedDay->ColourLookupColumn + (long)calls &&
        this == firstOutput + calls;
    TimeOfDay = (float)column;
    ++calls;
}

int main()
{
    FixtureStorage<CGameDefinitionManager> manager;
    FixtureStorage<CEnvironmentDef> environment;
    FixtureStorage<CEnvironmentThemeDaySetDef> dayStorage;
    union { double Alignment; unsigned char Bytes[8 * sizeof(CEnvironmentThemeDef)]; } themes;
    CEnvironmentThemeDaySetDef& day = *reinterpret_cast<CEnvironmentThemeDaySetDef*>(dayStorage.Bytes);
    CEnvironmentThemeDef* inputs = reinterpret_cast<CEnvironmentThemeDef*>(themes.Bytes);
    const CEnvironmentLookupTexture lookup = {0, 0, 0, 0};
    expectedEnvironment = reinterpret_cast<const CEnvironmentDef*>(environment.Bytes);
    expectedLookup = &lookup;
    expectedDay = &day;
    firstTheme = inputs;
    CEnvironmentThemeSetDay result;
    const unsigned int counts[] = {0, 1, 4, 8, 3, 1, 0, 7, 2, 0};
    for (unsigned int i = 0; i < sizeof counts / sizeof counts[0]; ++i) {
        CEnvironmentThemeDef* bounds[] = {inputs, inputs + counts[i], inputs + 8};
        memcpy(&day.TimeTheme, bounds, sizeof bounds);
        day.ColourLookupColumn = 11 - (long)i;
        calls = 0;
        result.Build(*reinterpret_cast<const CGameDefinitionManager*>(manager.Bytes),
                     *expectedEnvironment, lookup, day);
        pass = pass && calls == counts[i];
    }
    printf("00888410_TEST %s\n", pass ? "PASS" : "FAIL");
    return !pass;
}

// Instantiate the shared resize companion used by the linked Build body.
template void std::vector<CBlendedEnvironmentTheme>::resize(unsigned int, const CBlendedEnvironmentTheme&);
