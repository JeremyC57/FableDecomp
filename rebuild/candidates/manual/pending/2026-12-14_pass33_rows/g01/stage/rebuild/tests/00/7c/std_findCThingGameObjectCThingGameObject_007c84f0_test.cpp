#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include "rebuild_abi.h"
class CThingGameObject;
namespace std {
template<class I,class T> I FABLE_FASTCALL find(I first,I last,const T& value);
}
int main()
{
    unsigned long cells[13]={0};
    CThingGameObject* keys[14]={0};
    CThingGameObject* range[24];
    for(int k=1;k<14;++k)keys[k]=reinterpret_cast<CThingGameObject*>(cells+k-1);
    unsigned count=0;
    for(int shift=0;shift<12;++shift) {
        for(int i=0;i<24;++i)range[i]=keys[(i*5+shift)%13];
        for(int left=0;left<5;++left)
            for(int right=left;right<=24;++right)
                for(int which=0;which<14;++which) {
                    CThingGameObject** expected=range+left;
                    while(expected!=range+right && *expected!=keys[which])++expected;
                    if(std::find(range+left,range+right,keys[which])!=expected)return 1;
                    ++count;
                }
    }
    printf("%u ranges\n007c84f0_TEST PASS\n",count);
    return 0;
}
