// Test for 0x007F7EF0 std::__find_if<CThing**, std::unary_negate<CIsTriggerActivated>> (C32X port of the Codex test).
// The row's own explicit instantiations are declared below as explicit specializations without a body, so this test links with the
// row object and calls its /O2 code: __find_if (0x007F7EF0), find_if (its dispatcher) and unary_negate<CIsTriggerActivated>::operator()
// (0x007F7E70's spelling, which the row object also emits). The CThing inputs are fixtures laid out as the inlined
// PeekTC<const CTCActivationTrigger> chain reads them (Codex's layout): interface-presence bitset byte at +0x2C (bit 6 = type 102),
// the CVectorMap<ETCInterfaceType, CTCBase*> begin / end / capacity at +0x44 / +0x48 / +0x4C, CTCActivationTrigger::Activated at +0x18.
#define FABLE_TEST_LINK_SUBJECT   // the row is linked, not included: its functions above resolve to the row object
#include <cstdio>
#include <cstdlib>
#include <cstring>
#define FABLE_RETAIL_CTCACTIVATIONTRIGGER_PASS32
#define FABLE_RETAIL_CBASEOBJECT_ORIGINAL_ACCESS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_PEEKTC_ORIGINAL_CHAIN
#define FABLE_RETAIL_CVECTORMAP_INLINE_CONST_LOWERBOUND
#define FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#include "engine/CIsTriggerActivated.h"
#include "stlport/targeting_algorithms.h"

namespace std {
template<> CThing** FABLE_FASTCALL __find_if(CThing**, CThing**, unary_negate<CIsTriggerActivated>, const random_access_iterator_tag&);
template<> CThing** FABLE_FASTCALL find_if(CThing**, CThing**, unary_negate<CIsTriggerActivated>);
template<> bool unary_negate<CIsTriggerActivated>::operator()(const CThing* const&) const;
}

struct ComponentEntry { int key; void* value; };
struct FixtureThing {
    unsigned char prefix[0x2c];
    unsigned char presence;
    unsigned char suffix[0x17];
    ComponentEntry* begin;
    ComponentEntry* end;
    ComponentEntry* capacity;
};
struct FixtureTrigger {
    unsigned char prefix[0x18];
    bool activated;
};

static unsigned checks;
static void require(bool ok) {
    if (!ok) { std::printf("failed at check %u\n", checks); std::exit(1); }
    ++checks;
}

int main() {
    FixtureThing things[16];
    FixtureTrigger triggers[16];
    ComponentEntry entries[16][7];
    FixtureThing* pointers[16];
    const std::unary_negate<CIsTriggerActivated> not_activated((CIsTriggerActivated()));
    const std::random_access_iterator_tag tag = std::random_access_iterator_tag();
    unsigned ranges = 0;
    for (unsigned seed = 0; seed < 128; ++seed) {
        unsigned rng = seed + 1;
        for (unsigned i = 0; i < 16; ++i) {
            rng = 1664525 * rng + 1013904223;
            std::memset(things + i, 0, sizeof(things[i]));
            std::memset(triggers + i, 0, sizeof(triggers[i]));
            things[i].presence = 0x40;
            const unsigned triggerIndex = (rng >> 12) % 7;
            const unsigned size = triggerIndex + 1 + (rng >> 8) % (7 - triggerIndex);
            for (unsigned j = 0; j < size; ++j) {
                entries[i][j].key = 102 + (int(j) - int(triggerIndex)) * 3;
                entries[i][j].value = j == triggerIndex ? triggers + i : 0;
            }
            things[i].begin = entries[i];
            things[i].end = entries[i] + size;
            things[i].capacity = entries[i] + 7;
            pointers[i] = things + i;
            triggers[i].activated = seed < 2 ? seed != 0 : (rng >> 29) % 2 != 0;
            const CThing* const thing = reinterpret_cast<const CThing*>(pointers[i]);
            require(not_activated(thing) == !triggers[i].activated);
        }
        for (unsigned first = 0; first < 4; ++first) for (unsigned n = 0; n <= 12; ++n) {
            CThing** begin = reinterpret_cast<CThing**>(pointers + first);
            CThing** end = begin + n;
            CThing** off = end;
            for (unsigned i = 0; i < n; ++i)
                if (!triggers[first + i].activated) { off = begin + i; break; }
            require(std::__find_if(begin, end, not_activated, tag) == off);
            require(std::find_if(begin, end, not_activated) == off);
            ++ranges;
        }
    }
    std::printf("%u ranges, %u checks\n007f7ef0_TEST PASS\n", ranges, checks);
    return 0;
}