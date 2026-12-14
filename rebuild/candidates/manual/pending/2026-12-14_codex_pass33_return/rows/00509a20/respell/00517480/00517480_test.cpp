#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_STLP_BACK_INSERTER
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_DISPATCH_PASS22
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_STLP_COPY_GENERIC_INLINE
#define FABLE_RETAIL_C2DVECTOR
#include "stlport/fable_containers.h"
#include "engine/C2DLineF.h"
typedef std::list<C2DLineF> Lines;
typedef std::back_insert_iterator<Lines> Inserter;
#include <stdio.h>
#include <assert.h>
namespace std {template<> Inserter __fastcall __copy(C2DLineF*,C2DLineF*,Inserter,const random_access_iterator_tag&,int*);}
int main(){
    for(unsigned k=0;k<8192;++k){
        Lines dst;C2DLineF source[8];unsigned f=k%4,n=(k/4)%5;
        for(unsigned i=0;i<8;++i){source[i].Point1.X=float(i);source[i].Point1.Y=float(k);source[i].Point2=source[i].Point1;}
        dst.push_back(source[6]);
        Inserter out=std::__copy(source+f,source+f+n,Inserter(dst),std::random_access_iterator_tag(),(int*)0);
        *out=source[7];
        Lines::const_iterator it=dst.begin();assert(it->Point1.X==6);++it;
        for(i=0;i<n;++i,++it)assert(it->Point1.X==float(f+i)&&it->Point1.Y==float(k));
        assert(it->Point2.X==7);++it;assert(it==dst.end());
    } puts("8192 native list-appending range copies");puts("00517480_TEST PASS");return 0;
}
