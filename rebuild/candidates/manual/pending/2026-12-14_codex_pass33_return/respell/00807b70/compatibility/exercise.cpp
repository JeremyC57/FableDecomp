#define FABLE_TEST_LINK_SUBJECT
#include "../00807b70.cpp"
#include "engine/CBaseObjectPointer.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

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
__declspec(noinline) inline bool FABLE_FASTCALL CTCEnemy::AreThingsEnemies(const CThing& source, const CThing& other)
{
    check(&source == reinterpret_cast<CThing*>(&pivot));
    ++probes;
    for (int j=0; j<16; ++j)
        if (&other == reinterpret_cast<CThing*>(&items[j])) return hostile[j];
    abort();
    return false;
}


static CBaseObjectPointer*& handle(void* p)
{
    return *reinterpret_cast<CBaseObjectPointer**>(static_cast<unsigned char*>(p)+4);
}
#ifndef FABLE_PASS33_LINK_POINTER_OWNER
inline void CBaseIntelligentPointer::SetPItem(CBaseObject* object)
{
    if (handle(this)) --handle(this)->refcount;
    handle(this) = object ? handle(object) : 0;
    if (handle(this)) ++handle(this)->refcount;
}
#endif

typedef Point* (__fastcall *Filter)(Point*,Point*,Point*,std::Condition);
__declspec(noinline) int run(Filter filter)
{
    check(sizeof(Point)==28);
    for (unsigned seed=0; seed<128; ++seed)
    for (unsigned lo=0; lo<=2; ++lo)
    for (unsigned n=0; n<=13; ++n)
    for (unsigned inplace=0; inplace<2; ++inplace) {
        RangeImage image, target;
        memset(&image,0,sizeof image);
        memset(&target,0,sizeof target);
        Point* points = reinterpret_cast<Point*>(image.data);
        Point* output = inplace ? points+lo : reinterpret_cast<Point*>(target.data)+1;
        unsigned expected[16], count=0;

        CTargetPointIsNotEnemyOfThing predicate(*reinterpret_cast<CThing*>(&pivot));

        for (unsigned i=0; i<16; ++i) {
            points[i].Index=i+10;
            points[i].FrameRejected=i+200;
            records[i].refcount=4;
            records[i].object=reinterpret_cast<CBaseObject*>(&items[i]);
            handle(&items[i])=handle(points+i)=records+i;
            float x=(seed+i)%2 ? 1.0f : -1.0f;
            points[i].TargetingPosition=C3DVector(x,float(i),float(i+1));

            unsigned state=seed>119 ? 4 : (i+seed)%6;
            items[i].data[0x91]=state==2 ? 1 : 0;
            hostile[i]=state==3;
            if (state==0) handle(points+i)=0;
            if (state==1) records[i].object=0;
            bool remove=state>=4;

            if (!remove && i>=lo && i<lo+n) expected[count++]=i;
        }
        Point* result=filter(points+lo,points+lo+n,output,predicate);
        check(result==output+count);
        for (unsigned j=0;j<count;++j) {
            unsigned id=expected[j];
            check(output[j].Index==long(id+10) && output[j].FrameRejected==long(id+200));
            check(output[j].TargetingPosition.X==((seed+id)%2 ? 1.0f : -1.0f));
            CBaseObjectPointer* record=records+id;

            if (seed<=119 && (id+seed)%6<2) record=0;

            check(handle(output+j)==record);
        }
        for (unsigned k=0;k<16;++k)
            if (!inplace || k<lo || k>=lo+count) check(points[k].Index==long(k+10));
        hits+=count<n;
        ++cases;
    }
    check(hits && hits<cases);
    printf("%u ranges, %u filtered\n",cases,hits);
    puts("00807b70_TEST PASS");
    return 0;
}

int main() { return run(&std::remove_copy_if<Point*,Point*,std::Condition>); }
