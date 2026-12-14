#define FABLE_TEST_LINK_SUBJECT
#include <cstdio>
#include <cstring>
namespace std {void* __fastcall __copy_trivial(const void*,const void*,void*);}
int main()
{
    unsigned cases=0;
    for(unsigned seed=0;seed<8;++seed)for(unsigned from=0;from<16;++from)
        for(unsigned to=0;to<16;++to)for(unsigned count=0;count<=32;++count){
            unsigned char data[64],expected[64],saved[64];
            for(unsigned i=0;i<64;++i)data[i]=expected[i]=saved[i]=static_cast<unsigned char>(seed*27+i*11);
            for(unsigned k=0;k<count;++k)expected[to+k]=saved[from+k];
            if(std::__copy_trivial(data+from,data+from+count,data+to)!=data+to+count || std::memcmp(expected,data,64))return 1;
            ++cases;
        }
    std::printf("00405ba0_TEST PASS %u overlapping, disjoint, and empty byte ranges\n",cases);return 0;
}
