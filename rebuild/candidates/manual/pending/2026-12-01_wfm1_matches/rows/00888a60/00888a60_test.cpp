#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <vector>

struct FixtureEnvironment {};
struct FixtureLookup {};

struct FixtureDayDefinition {
    FixtureDayDefinition() : index(0), references(0) {}
    long index;
    mutable int references;
};

template<class T>
class FixtureDefPointer {
    T* value;
    FixtureDefPointer(const FixtureDefPointer&);
    FixtureDefPointer& operator=(const FixtureDefPointer&);
public:
    FixtureDefPointer() : value(0) {}
    ~FixtureDefPointer() { if (value) --value->references; }
    void Set(T* next)
    {
        assert(!value);
        value = next;
        ++value->references;
    }
    T& operator*() const { return *value; }
};

class FixtureDefinitionManager {
public:
    long total;
    FixtureDayDefinition days[6];
    mutable long count_queries;
    mutable std::vector<long> index_queries;
    mutable std::vector<long> built_indices;

    explicit FixtureDefinitionManager(long count) : total(count), count_queries(0)
    {
        for (long index = 0; index < 6; ++index)
            days[index].index = index;
    }

    long GetNoInstantiatedDefsOfType(const char* name) const
    {
        assert(strcmp(name, "ENVIRONMENT_THEME_DAY") == 0);
        ++count_queries;
        return total;
    }

    template<class T>
    bool GetDef(const char* name, long index, FixtureDefPointer<const T>* out) const
    {
        assert(strcmp(name, "ENVIRONMENT_THEME_DAY") == 0);
        assert(index > 0 && index < total && total <= 6);
        assert(index_queries.size() == built_indices.size());
        for (long n = 0; n < 6; ++n)
            assert(days[n].references == 0);
        index_queries.push_back(index);
        out->Set(&days[index]);
        return true;
    }
};

class FixtureDay {
public:
    FixtureDay() : definition(0), manager(0), environment(0), lookup(0), builds(0) {}
    const FixtureDayDefinition* definition;
    const FixtureDefinitionManager* manager;
    const FixtureEnvironment* environment;
    const FixtureLookup* lookup;
    int builds;

    void Build(const FixtureDefinitionManager& def_manager, const FixtureEnvironment& environment_def,
               const FixtureLookup& lookup_texture, const FixtureDayDefinition& theme_set_def)
    {
        assert(theme_set_def.references == 1);
        assert(&theme_set_def == &def_manager.days[theme_set_def.index]);
        assert(def_manager.index_queries.size() == def_manager.built_indices.size() + 1);
        assert(def_manager.index_queries.back() == theme_set_def.index);
        definition = &theme_set_def;
        manager = &def_manager;
        environment = &environment_def;
        lookup = &lookup_texture;
        ++builds;
        def_manager.built_indices.push_back(theme_set_def.index);
    }
};

class FixturePalette {
public:
    std::vector<FixtureDay> DaySets;
    void Build(const FixtureDefinitionManager&, const FixtureEnvironment&, const FixtureLookup&);
};

void FixturePalette::Build(
    const FixtureDefinitionManager& def_manager, const FixtureEnvironment& environment_def,
    const FixtureLookup& lookup_texture)
{
    long no_theme_day_defs = def_manager.GetNoInstantiatedDefsOfType("ENVIRONMENT_THEME_DAY");
    DaySets.clear();
    DaySets.resize(no_theme_day_defs - 1);
    for (long n = 1; n < no_theme_day_defs; ++n) {
        FixtureDefPointer<const FixtureDayDefinition> theme_set_def;
        def_manager.GetDef<FixtureDayDefinition>("ENVIRONMENT_THEME_DAY", n, &theme_set_def);
        DaySets[n - 1].Build(def_manager, environment_def, lookup_texture, *theme_set_def);
    }
}

static void CheckBuild(FixturePalette& palette, long count,
                       const FixtureEnvironment& environment, const FixtureLookup& lookup)
{
    FixtureDefinitionManager manager(count);
    palette.Build(manager, environment, lookup);
    assert(manager.count_queries == 1);
    assert(palette.DaySets.size() == size_t(count - 1));
    assert(manager.index_queries.size() == palette.DaySets.size());
    assert(manager.built_indices == manager.index_queries);
    for (long n = 1; n < count; ++n) {
        const FixtureDay& actual = palette.DaySets[n - 1];
        assert(manager.index_queries[n - 1] == n);
        assert(actual.builds == 1);
        assert(actual.definition == &manager.days[n]);
        assert(actual.manager == &manager);
        assert(actual.environment == &environment);
        assert(actual.lookup == &lookup);
    }
    for (long n = 0; n < 6; ++n)
        assert(manager.days[n].references == 0);
}

int main()
{
    FixtureEnvironment environment;
    FixtureLookup lookup;
    FixturePalette palette;
    CheckBuild(palette, 1, environment, lookup);
    CheckBuild(palette, 2, environment, lookup);
    CheckBuild(palette, 6, environment, lookup);
    CheckBuild(palette, 6, environment, lookup);
    CheckBuild(palette, 3, environment, lookup);
    CheckBuild(palette, 1, environment, lookup);
    puts("00888a60_TEST PASS");
}
