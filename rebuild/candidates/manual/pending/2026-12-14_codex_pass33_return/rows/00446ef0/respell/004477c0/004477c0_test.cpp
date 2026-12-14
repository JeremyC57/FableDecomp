#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>
class CInputTypeBase {};
template<class T>class CCountedPointer {public:T* data;unsigned* count;};
namespace std {
struct __false_type {};
template<class Input,class Output>
Output __fastcall __uninitialized_copy(Input,Input,Output,const __false_type&);
}
typedef CCountedPointer<const CInputTypeBase> Handle;
int main() {
    CInputTypeBase values[9];
    unsigned errors=0,cases=0;
    for (unsigned seed=0;seed<32;++seed) for (unsigned n=0;n<=32;++n)
        for (unsigned start=0;start<8;++start) for (unsigned out=0;out<8;++out) {
            Handle src[40],before[40],dst[40],wanted[40];
            unsigned refs[9],expected[9];
            for (unsigned k=0;k<9;++k) refs[k]=expected[k]=7+k;
            for (unsigned i=0;i<40;++i) {
                unsigned group=(seed+i*(seed%7+1))%13;
                src[i].data=group<9?values+group:0;
                src[i].count=group<9?refs+group:0;
            }
            memcpy(before,src,sizeof(src));
            memset(dst,0x5a,sizeof(dst));
            memcpy(wanted,dst,sizeof(dst));
            for (unsigned j=0;j<n;++j) {
                wanted[out+j]=src[start+j];
                if (src[start+j].count) ++expected[src[start+j].count-refs];
            }
            std::__false_type tag;
            if (std::__uninitialized_copy(src+start,src+start+n,dst+out,tag)!=dst+out+n) ++errors;
            if (memcmp(before,src,sizeof(src)) || memcmp(dst,wanted,sizeof(dst)) ||
                memcmp(refs,expected,sizeof(refs))) ++errors;
            ++cases;
        }
    printf("004477c0_TEST %s %u uninitialized counted-handle range copies\n",errors?"FAIL":"PASS",cases);
    return errors!=0;
}
