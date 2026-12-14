#define FABLE_TEST_LINK_SUBJECT
#include "../00809d60.cpp"
#include "engine/CBaseObjectPointer.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef NPlayerTargeting::CTargetPoint Point;
extern const float DELTA_NOTIONAL_ZERO = 0.0001f;
union ThingImage { unsigned long align; unsigned char data[sizeof(CThing)]; };
union RangeImage { unsigned long align; unsigned char data[16*sizeof(Point)]; };
static unsigned cases, hits;
static ThingImage items[16];
static CBaseObjectPointer records[16];
static void check(bool ok) { if (!ok) { printf("failure at %u\n", cases); exit(1); } }
// The overload forwards to the same shared three-vector test as the engine.
__declspec(noinline) inline bool CThingFilter_IsInFOV::operator()(const Point& point) const
{
    return (*this)(point.TargetingPosition);
}
unsigned long GFastOneOverSqrtTable[128];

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

union StockImage { unsigned long align; unsigned char data[sizeof(CTCStockItem)]; };
static StockImage stock[16];
static bool shop[16];
__declspec(noinline) inline CTCShop* CTCStockItem::GetShopTC() const
{
    for (unsigned i=0; i<16; ++i)
        if (this==reinterpret_cast<const CTCStockItem*>(&stock[i]))
            return shop[i] ? reinterpret_cast<CTCShop*>(&stock[i]) : 0;
    abort();
    return 0;
}

typedef Point* (__fastcall *Filter)(Point*,Point*,Point*,std::Condition);
__declspec(noinline) int run(Filter filter)
{
    for (unsigned bucket=0;bucket<128;++bucket) {
        double midpoint=1.0+(double(bucket%64)+0.5)/64;
        double estimate=sqrt((bucket<64?2.0:4.0)/midpoint);
        unsigned long mantissa=(unsigned long)((estimate-1)*256.0+0.5);
        GFastOneOverSqrtTable[bucket]=mantissa<256?mantissa:255;
    }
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

        C3DVector origin(0,0,0);
        C3DVector axis(seed%2 ? 1.0f : -1.0f,0,0);
        CThingFilter_IsInFOV field(origin,axis,0.25f,0.0f,true);
        CTargetPointFilter_IsStealableStockItem item;
        std::Condition predicate(field,item);
        unsigned long pairs[16][2];

        for (unsigned i=0; i<16; ++i) {
            points[i].Index=i+10;
            points[i].FrameRejected=i+200;
            records[i].refcount=4;
            records[i].object=reinterpret_cast<CBaseObject*>(&items[i]);
            handle(&items[i])=handle(points+i)=records+i;
            float x=(seed+i)%2 ? 1.0f : -1.0f;
            points[i].TargetingPosition=C3DVector(x,float(i),float(i+1));

            points[i].TargetingPosition=C3DVector(x,0,0);
            unsigned state=((seed/2)+i)%5;
            unsigned long* thing=reinterpret_cast<unsigned long*>(&items[i]);
            thing[0x28/4]=state ? 1UL<<20 : 0;
            pairs[i][0]=TCI_STOCK_ITEM;
            pairs[i][1]=reinterpret_cast<unsigned long>(&stock[i]);
            thing[0x44/4]=reinterpret_cast<unsigned long>(pairs[i]);
            thing[0x48/4]=reinterpret_cast<unsigned long>(pairs[i]+2);
            shop[i]=state>=2;
            stock[i].data[13]=(state==1 || state==3);
            bool remove=x*axis.X>0 && state==3;

            if (!remove && i>=lo && i<lo+n) expected[count++]=i;
        }
        Point* result=filter(points+lo,points+lo+n,output,predicate);
        check(result==output+count);
        for (unsigned j=0;j<count;++j) {
            unsigned id=expected[j];
            check(output[j].Index==long(id+10) && output[j].FrameRejected==long(id+200));
            check(output[j].TargetingPosition.X==((seed+id)%2 ? 1.0f : -1.0f));
            CBaseObjectPointer* record=records+id;

            check(handle(output+j)==record);
        }
        for (unsigned k=0;k<16;++k)
            if (!inplace || k<lo || k>=lo+count) check(points[k].Index==long(k+10));
        hits+=count<n;
        ++cases;
    }
    check(hits && hits<cases);
    printf("%u ranges, %u filtered\n",cases,hits);
    puts("00809d60_TEST PASS");
    return 0;
}

int main() { return run(&std::remove_copy_if<Point*,Point*,std::Condition>); }
