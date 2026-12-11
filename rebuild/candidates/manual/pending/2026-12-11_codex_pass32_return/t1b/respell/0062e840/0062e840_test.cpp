#include <cstdio>
#include <cstring>
#include <list>
#include <vector>

class CClass {};
class CThing : public CClass {
public:
    unsigned long Flags;
    unsigned char State;
    const char* ScriptName;
    bool IsIncludedInThingScans() const {
        return (State & 4) && (State & 8) && !(State & 1) && !(State & 32);
    }
    unsigned long GetTypeFlags() const { return Flags; }
};
class CThingMarker : public CThing {
public:
    static unsigned long StatGetTypeFlags() { return 0x8007; }
};
class CThingFilter_HasScriptName {
public:
    const char* Name;
    bool operator()(const CThing& thing) const { return std::strcmp(thing.ScriptName, Name) == 0; }
};
class CThingSearchTools {
public:
    std::list<CClass*> Classes;
    const std::list<CClass*>& PeekClassList() const { return Classes; }
    template<class T, class Container, class Filter>
    void GetAllThings(const Filter& filter_func, Container& things) const {
        unsigned long flags = T::StatGetTypeFlags();
        const std::list<CClass*>& class_list = PeekClassList();
        for (std::list<CClass*>::const_iterator it = class_list.begin(); it != class_list.end(); ++it) {
            CThing* temp_thing = static_cast<CThing*>(*it);
            if (temp_thing->IsIncludedInThingScans() && (temp_thing->GetTypeFlags() & flags) == flags) {
                T* tthing = static_cast<T*>(*it);
                if (filter_func(*tthing)) {
                    T* jonathans_lovely_safe_variable = tthing;
                    things.push_back(jonathans_lovely_safe_variable);
                }
            }
        }
    }
};
int main()
{
    static const char wanted[] = "ArenaSpawn", other[] = "Other";
    char sameName[] = "ArenaSpawn";
    static const unsigned long masks[] = {0, 7, 0x8000, 0x8007, 0xffff};
    CThingMarker cases[640], sentinel;
    CThingSearchTools search;
    CThingFilter_HasScriptName filter = { wanted };
    std::vector<CThingMarker*> actual, expected;
    actual.push_back(&sentinel);
    expected.push_back(&sentinel);
    search.GetAllThings<CThingMarker>(filter, actual);
    if (actual != expected) return 1;
    unsigned long count = 0;
    for (unsigned int state = 0; state < 64; ++state) {
        for (unsigned int mask = 0; mask < 5; ++mask) {
            for (unsigned int named = 0; named < 2; ++named) {
                CThingMarker& thing = cases[count++];
                thing.Flags = masks[mask];
                thing.State = static_cast<unsigned char>(state);
                thing.ScriptName = named ? ((state & 16) ? sameName : wanted) : other;
                search.Classes.push_back(&thing);
                if ((state & 45) == 12 && mask >= 3 && named)
                    expected.push_back(&thing);
            }
        }
    }
    search.GetAllThings<CThingMarker>(filter, actual);
    if (actual != expected || actual.size() <= 1) return 1;
    std::puts("0062e840_TEST PASS");
    return 0;
}
