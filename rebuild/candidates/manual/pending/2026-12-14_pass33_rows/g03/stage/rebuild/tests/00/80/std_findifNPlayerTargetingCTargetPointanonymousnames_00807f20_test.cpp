#define FABLE_TEST_LINK_SUBJECT
#include "00807f20.cpp"
#include "engine/CBaseObjectPointer.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// All input records are borrowed. The only point mutation a search may make
// is clearing an expired handle while consulting GetPItem.
typedef NPlayerTargeting::CTargetPoint Point;
extern const float DELTA_NOTIONAL_ZERO = 0.0001f;
union ThingImage { unsigned long align; unsigned char data[sizeof(CThing)]; };
union RangeImage { unsigned long align; unsigned char data[16*sizeof(Point)]; };
static unsigned cases, hits, probes;
static ThingImage items[16];
static CBaseObjectPointer records[16];
static void check(bool ok) { if (!ok) { printf("failure at %u\n", cases); exit(1); } }
static ThingImage pivot;
static bool hostile[16];
inline bool FABLE_FASTCALL CTCEnemy::AreThingsEnemies(const CThing& source, const CThing& other)
{
    check(&source == reinterpret_cast<CThing*>(&pivot));
    ++probes;
    for (int j=0; j<16; ++j)
        if (&other == reinterpret_cast<CThing*>(&items[j])) return hostile[j];
    abort();
    return false;
}

int main()
{
    check(sizeof(Point)==28);
    for (unsigned seed=0; seed<192; ++seed)
    for (unsigned lo=0; lo<=2; ++lo)
    for (unsigned n=0; n<=13; ++n) {
        RangeImage image;
        memset(&image,0,sizeof image);
        Point* points = reinterpret_cast<Point*>(image.data);
        std::random_access_iterator_tag category;
        CTargetPointIsNotEnemyOfThing predicate(*reinterpret_cast<CThing*>(&pivot));
        unsigned end=lo+n, expected=end;
        for (unsigned i=0; i<16; ++i) {
            points[i].Index=i;
            points[i].FrameRejected=200+i;
            // Null, expired, dead, alive hostile and alive non-hostile.
            unsigned state = (i * 3 + seed) % 6;
            items[i].data[0x91] = state == 2 ? 1 : 0;
            hostile[i] = state == 3;
            bool matches = state >= 4;
            records[i].object = state == 1 ? 0 : reinterpret_cast<CBaseObject*>(&items[i]);
            records[i].refcount = 2;
            CBaseObjectPointer* handle = state ? &records[i] : 0;
            memcpy(image.data+i*sizeof(Point)+sizeof(void*), &handle, sizeof handle);
            if (seed >= 160) matches = false;
            if (matches && i>=lo && i<expected) expected=i;
        }
        if (seed>=160) memset(hostile,1,sizeof hostile);
        unsigned before=probes;
        Point* actual=std::__find_if(points+lo,points+end,predicate,category);
        check(actual==points+expected);
        if (!n) check(before==probes);
        for (unsigned j=0; j<16; ++j)
            check(points[j].Index==long(j) && points[j].FrameRejected==long(200+j));
        hits += expected!=end;
        ++cases;
    }
    check(probes && hits && hits<cases);
    printf("%u ranges, %u hits, %u predicate probes\n", cases,hits,probes);
    puts("00807f20_TEST PASS");
    return 0;
}
