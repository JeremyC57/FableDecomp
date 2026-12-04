#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_PALETTE_BUILD_PASS30
#define FABLE_RETAIL_PALETTE_DAY_ASSIGNMENT
#define FABLE_RETAIL_PALETTE_THEME_DTOR_IMPLICIT_PASS30
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_NOINSTANTIATED
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CENVIRONMENTTHEMEDAYSETDEF
#define FABLE_RETAIL_CBLENDEDENVIRONMENTTHEME_ASSIGN
#define FABLE_RETAIL_CENVIRONMENTTHEMERESOURCEPALLETTE_GETCOUNT
#define FABLE_RETAIL_CARRAY
#include "fable_string.h"
#include "engine/CEnvironmentThemeDaySetDef.h"
#include "engine/CEnvironmentThemeResourcePallette.h"
#include "engine/CGameDefinitionManager.h"
#include <stdlib.h>
// Retail 0x006B5DF0 (CBlendedEnvironmentTheme::operator=) is not a landed row; Build's tested paths never assign a theme,
// so the test links an aborting stand-in.
NEnvironmentInternal::CBlendedEnvironmentTheme& NEnvironmentInternal::CBlendedEnvironmentTheme::operator=(const CBlendedEnvironmentTheme&) { abort(); return *this; }

using namespace NEnvironmentInternal;

namespace {
// Fidelity: scaffolding, not retail. The reference-only input blocks are aligned for the shared types.
union FixtureBlock { unsigned long Words[128]; unsigned char Bytes[512]; };
static FixtureBlock manager, environment, lookup, definitions[32];
static const CCharString* active_name;
static unsigned int characters_created;
static long definition_count, query_count, requested, built;
static unsigned int cases, failures;
static CEnvironmentThemeSetDay* first_day;

void check(bool value, unsigned int line)
{
    if (!value && failures++ < 16)
        printf("case %u line %u\n", cases, line);
}
#define CHECK(value) check((value), __LINE__)
}

CCharString::CCharString(const char* text, long length)
{
    CHECK(!active_name);
    CHECK(length == -1 && strcmp(text, "ENVIRONMENT_THEME_DAY") == 0);
    active_name = this;
    ++characters_created;
}
CCharString::~CCharString()
{
    CHECK(active_name == this);
    active_name = 0;
}

long CDefinitionManager::GetNoInstantiatedDefsOfType(const CCharString& name) const
{
    CHECK(static_cast<const void*>(this) == &manager && &name == active_name);
    ++query_count;
    return definition_count;
}

CDefPointer<const CDefClassBase> CDefinitionManager::GetPDefFromClassIndex(
    const CCharString& name, long index) const
{
    CHECK(static_cast<const void*>(this) == &manager && &name == active_name);
    CHECK(query_count == 1 && requested == built && index == requested + 1);
    CHECK(index > 0 && index < definition_count);
    ++requested;
    for (long n = 0; n < definition_count; ++n)
        CHECK(definitions[n].Words[1] == 1);
    CDefPointer<const CDefClassBase> result;
    if (index > 0 && index < 32) {
        ++definitions[index].Words[1];
        *reinterpret_cast<const void**>(&result) = &definitions[index];
    }
    return result;
}

void CEnvironmentThemeSetDay::Build(const CGameDefinitionManager& definitions_manager,
    const CEnvironmentDef& environment_def, const CEnvironmentLookupTexture& lookup_texture,
    const CEnvironmentThemeDaySetDef& definition)
{
    CHECK(static_cast<const void*>(&definitions_manager) == &manager);
    CHECK(static_cast<const void*>(&environment_def) == &environment);
    CHECK(static_cast<const void*>(&lookup_texture) == &lookup);
    CHECK(requested == built + 1 && requested < definition_count);
    CHECK(static_cast<const void*>(&definition) == &definitions[requested]);
    CHECK(definitions[requested].Words[1] == 2);
    if (!first_day)
        first_day = this;
    CHECK(this == first_day + built);
    ++built;
}

int main()
{
    CEnvironmentThemeResourcePallette palette;
    for (long n = 0; n < 32; ++n)
        definitions[n].Words[1] = 1;
    for (cases = 0; cases < 1024; ++cases) {
        definition_count = 1 + ((cases * 11 + cases / 29) % 31);
        query_count = requested = built = characters_created = 0;
        first_day = 0;
        palette.Build(*reinterpret_cast<const CGameDefinitionManager*>(&manager),
                      *reinterpret_cast<const CEnvironmentDef*>(&environment),
                      *reinterpret_cast<const CEnvironmentLookupTexture*>(&lookup));
        CHECK(!active_name && query_count == 1);
        CHECK(requested == definition_count - 1 && built == requested);
        CHECK(characters_created == static_cast<unsigned long>(definition_count));
        CHECK(palette.GetCount() == built);
        for (long n = 0; n < 32; ++n)
            CHECK(definitions[n].Words[1] == 1);
    }
    printf("00888a60_TEST %s (%u native cases)\n", failures ? "FAIL" : "PASS", cases);
    return failures ? 1 : 0;
}