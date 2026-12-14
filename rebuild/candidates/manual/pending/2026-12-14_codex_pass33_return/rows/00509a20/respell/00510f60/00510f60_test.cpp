#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CNAVQUADTREE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CNAVIGATIONTRANSITIONPOINT_CTOR
#include "stlport/fable_containers.h"
#include "engine/CNavQuadTree.h"
typedef CNavigationTransitionPoint Transition;
#include <assert.h>
#include <stdio.h>
namespace std {template<> Transition* __fastcall __uninitialized_copy(Transition*,Transition*,Transition*,const __false_type&);}
int main() {
    Transition in[12],out[12];
    for(unsigned n=0;n<8192;++n) {
        unsigned first=n%5,count=(n/5)%8;
        for(unsigned i=0;i<12;++i) {
            in[i].Position.X=float(n+i);in[i].Position.Y=float(2*n-i);in[i].Layer1=long(i)-8;in[i].Layer2=long(n)-37;
            out[i].Layer1=87;out[i].Layer2=76;
        }
        Transition* end=std::__uninitialized_copy(in+first,in+first+count,out+first,std::__false_type());
        assert(end==out+first+count);
        for(i=0;i<12;++i) {
            if(i>=first && i<first+count) {
                assert(in[i].Position.X==out[i].Position.X && in[i].Position.Y==out[i].Position.Y);
                assert(in[i].Layer1==out[i].Layer1 && in[i].Layer2==out[i].Layer2);
            } else assert(out[i].Layer1==87 && out[i].Layer2==76);
        }
    } 
    puts("8192 guarded transition range copies");
    puts("00510f60_TEST PASS");
    return 0;
}
