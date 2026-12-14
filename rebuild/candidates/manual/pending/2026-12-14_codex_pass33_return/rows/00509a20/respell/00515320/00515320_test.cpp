#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_C2DVECTOR
#include "stlport/fable_containers.h"
#include "engine/C2DLineF.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
struct Lines {C2DLineF *first,*last,*end;};
static void prepare(std::vector<C2DLineF>& v,unsigned count,unsigned capacity,int salt) {
    Lines& x=reinterpret_cast<Lines&>(v);
    x.first=capacity?(C2DLineF*)malloc(capacity*sizeof(C2DLineF)):0;
    x.last=x.first+count; x.end=x.first+capacity;
    for(unsigned i=0;i<count;++i) {
        new (x.first+i) C2DLineF;
        x.first[i].Point1.X=float(int(i)+salt);x.first[i].Point1.Y=float(salt);
        x.first[i].Point2.X=float(salt-2);x.first[i].Point2.Y=float(i);
    }
}
int main() {
    for(unsigned n=0;n<8192;++n) {
        unsigned count=n%9, capacity=(n/9)%12, oldcount=(n/108)%(capacity+1);
        std::vector<C2DLineF> src,dst;prepare(src,count,count+2,int(n));prepare(dst,oldcount,capacity,-1);
        Lines& from=reinterpret_cast<Lines&>(src);Lines& to=reinterpret_cast<Lines&>(dst);C2DLineF* prior=to.first;
        assert(&(dst=src)==&dst && dst.size()==count);
        assert((count>capacity) || to.first==prior);
        assert(count==0 || to.first!=from.first);
        assert(to.end-to.first==int(count>capacity?count:capacity));
        for(unsigned i=0;i<count;++i) {assert(dst[i].Point1.X==src[i].Point1.X && dst[i].Point2.Y==float(i));dst[i].Point1.X+=31;assert(src[i].Point1.X!=dst[i].Point1.X);}
        C2DLineF* saved=to.first;assert(&(dst=dst)==&dst && to.first==saved && dst.size()==count);
    }
    puts("8192 vector assignments through growth, overwrite, shrink and self-assignment");puts("00515320_TEST PASS");return 0;
}
