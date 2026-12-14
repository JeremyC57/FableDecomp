#define FABLE_TEST_LINK_SUBJECT
#include "00807c30.cpp"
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
static unsigned cases, hits;
static ThingImage items[16];
static CBaseObjectPointer records[16];
static void check(bool ok) { if (!ok) { printf("failure at %u\n", cases); exit(1); } }
// The overload forwards to the same shared three-vector test as the engine.
inline bool CThingFilter_IsInFOV::operator()(const Point& point) const
{
    return (*this)(point.TargetingPosition);
}
unsigned long GFastOneOverSqrtTable[128];
int main()
{
    for (unsigned bucket=0;bucket<128;++bucket) {
        double midpoint=1.0+(double(bucket%64)+0.5)/64;
        double estimate=sqrt((bucket<64?2.0:4.0)/midpoint);
        unsigned long mantissa=(unsigned long)((estimate-1)*256.0+0.5);
        GFastOneOverSqrtTable[bucket]=mantissa<256?mantissa:255;
    }
    check(sizeof(Point)==28);
    for (unsigned seed=0; seed<192; ++seed)
    for (unsigned lo=0; lo<=2; ++lo)
    for (unsigned n=0; n<=13; ++n) {
        RangeImage image;
        memset(&image,0,sizeof image);
        Point* points = reinterpret_cast<Point*>(image.data);
        std::random_access_iterator_tag category;
        C3DVector origin(0,0,0);
        C3DVector axis(seed%2 ? 1.0f : -1.0f,0,0);
        CThingFilter_IsInFOV field(origin,axis,0.25f,0.0f,true);
        float radius = float((seed / 3) % 6);
        CTargetPointFilter_FurtherFromPosThan distance(origin, radius);
        const CThing* locked = seed % 5 ? reinterpret_cast<CThing*>(&items[seed % 16]) : 0;
        CTargetPointFilter_IsLockedTarget isLocked(locked);
        std::unary_negate<CTargetPointFilter_IsLockedTarget> unlocked(isLocked);
        std::CTargetFilter predicate(field, distance, unlocked);
        unsigned end=lo+n, expected=end;
        for (unsigned i=0; i<16; ++i) {
            points[i].Index=i;
            points[i].FrameRejected=200+i;
            unsigned state = (i + seed) % 5;

            float x = float(int((i+seed)%9)-4);
            float z = float((seed/5+i)%4);
            if(seed>=160)x=0;
            if (seed>=160)z=0;
            points[i].TargetingPosition = C3DVector(x,0,z);
            const CThing* selected = state < 2 ? 0 : reinterpret_cast<CThing*>(&items[i]);
            bool visible=(x==0 && z==0) || (x*axis.X>0 && x*x>z*z);
            if (x*x==z*z && z!=0) {z+=0.25f;points[i].TargetingPosition.Z=z;}
            bool matches = visible && x*x+z*z > radius*radius && selected != locked;
            records[i].object = state == 1 ? 0 : reinterpret_cast<CBaseObject*>(&items[i]);
            records[i].refcount = 2;
            CBaseObjectPointer* handle = state ? &records[i] : 0;
            memcpy(image.data+i*sizeof(Point)+sizeof(void*), &handle, sizeof handle);
            if (seed >= 160) matches = false;
            if (matches && i>=lo && i<expected) expected=i;
        }


        Point* actual=std::__find_if(points+lo,points+end,predicate,category);
        check(actual==points+expected);

        for (unsigned j=0; j<16; ++j)
            check(points[j].Index==long(j) && points[j].FrameRejected==long(200+j));
        hits += expected!=end;
        ++cases;
    }
    check(hits && hits<cases);
    printf("%u ranges, %u hits\n", cases,hits);
    puts("00807c30_TEST PASS");
    return 0;
}
