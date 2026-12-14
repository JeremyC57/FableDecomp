#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include <new>
#include <cstring>
namespace NUISystem {
class CUIStateDef {
public:
    unsigned data[31];
    CUIStateDef() {}
    CUIStateDef(const CUIStateDef&);
};
}
namespace std {
struct __false_type {};
template<class I,class O> O __fastcall __uninitialized_copy(I,I,O,const __false_type&);
}
using NUISystem::CUIStateDef;
static const CUIStateDef* current;
static unsigned count;
CUIStateDef::CUIStateDef(const CUIStateDef& other)
{
    assert(&other==current+count);
    ++count;
    memcpy(data,other.data,sizeof data);
}
int main()
{
    CUIStateDef input[19];
    unsigned storage[21*31];
    CUIStateDef* out=reinterpret_cast<CUIStateDef*>(storage)+1;
    for (unsigned seed=0;seed<8192;++seed) {
        unsigned n=seed%20;
        memset(storage,0x75,sizeof storage);
        for (unsigned i=0;i<n;++i)
            for (unsigned k=0;k<31;++k) input[i].data[k]=seed*781+i*1023+k;
        current=input;count=0;
        CUIStateDef* end=std::__uninitialized_copy(current,current+n,out,std::__false_type());
        assert(end==out+n && count==n);
        assert(!memcmp(input,out,n*sizeof(CUIStateDef)));
        for (unsigned j=0;j<31;++j) assert(storage[j]==0x75757575 && storage[(n+1)*31+j]==0x75757575);
    }
    puts("00631560_TEST PASS 8192 UI state range copy lengths, order, sentinels and returns");
}
