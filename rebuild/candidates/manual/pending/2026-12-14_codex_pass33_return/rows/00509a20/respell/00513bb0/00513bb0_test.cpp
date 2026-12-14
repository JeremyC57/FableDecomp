#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_C2DVECTOR
#include "stlport/fable_containers.h"
#include "engine/C2DLineF.h"
#include <stdio.h>
#include <assert.h>
namespace std {template<> C2DLineF* __fastcall __uninitialized_copy(const C2DLineF*,const C2DLineF*,C2DLineF*,const __false_type&);}
int main() {
    for(unsigned n=0;n<8192;++n) {
        C2DLineF input[12],out[12];unsigned start=n%5,count=(n/5)%8;
        for(unsigned i=0;i<12;++i) {input[i].Point1.X=float(i);input[i].Point1.Y=float(n);input[i].Point2.X=float(i+3);input[i].Point2.Y=float(n/2);out[i].Point1.X=-7;}
        const C2DLineF* src=input;
        assert(std::__uninitialized_copy(src+start,src+start+count,out+start,std::__false_type())==out+start+count);
        for(i=0;i<12;++i) {
            if(i<start||i>=start+count)assert(out[i].Point1.X==-7);
            else assert(out[i].Point1.X==float(i)&&out[i].Point1.Y==float(n)&&out[i].Point2.X==float(i+3)&&out[i].Point2.Y==float(n/2));
        }
    } puts("8192 const-line construction ranges");puts("00513bb0_TEST PASS");return 0;
}
