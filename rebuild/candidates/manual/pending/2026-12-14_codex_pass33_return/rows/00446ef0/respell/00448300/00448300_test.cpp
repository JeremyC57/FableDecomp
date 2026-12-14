#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>

#include <new>
class CInputTypeBase {};
struct Info {unsigned refs;void(__fastcall* release)(void*);void* object;};
template<class T>class CCountedPointer{public:T* data;Info* info;};
namespace std{struct random_access_iterator_tag{};template<class A,class B,class D>B __fastcall __copy(A,A,B,const random_access_iterator_tag&,D*);}
typedef CCountedPointer<const CInputTypeBase> Ptr;
static CInputTypeBase values[10];static unsigned deletes[10],errors;
static void __fastcall release(void* object){CInputTypeBase* p=static_cast<CInputTypeBase*>(object);if(p<values || p>=values+10)++errors;else ++deletes[p-values];}
int main(){
    unsigned cases=0;
    for(unsigned seed=0;seed<256;++seed)for(unsigned n=0;n<=9;++n)for(unsigned order=0;order<3;++order){
        Info* groups[10];unsigned counts[10],expectDelete[10];Ptr src[10],dst[10],wanted[10];
        for(unsigned k=0;k<10;++k){groups[k]=new Info;groups[k]->refs=counts[k]=(seed>>k%8)&1;
            groups[k]->release=release;groups[k]->object=values+k;deletes[k]=expectDelete[k]=0;}
        unsigned from[10],to[10];
        for(unsigned i=0;i<10;++i){
            from[i]=(seed+i*3)%12;to[i]=order==0?from[i]:order==1?(seed+i*7)%12:((i&1)?11:from[i]);
            src[i].info=from[i]<10?groups[from[i]]:0;src[i].data=from[i]<10?values+from[i]:0;
            dst[i].info=to[i]<10?groups[to[i]]:0;dst[i].data=to[i]<10?values+to[i]:0;
            if(src[i].info)++counts[from[i]];if(dst[i].info)++counts[to[i]];wanted[i]=i<n?src[i]:dst[i];
        }
        for(unsigned k=0;k<10;++k)groups[k]->refs=counts[k];
        for(unsigned i=0;i<n;++i)if(src[i].info!=dst[i].info){
            if(dst[i].info && !--counts[to[i]])++expectDelete[to[i]];
            if(src[i].info)++counts[from[i]];
        }
        std::random_access_iterator_tag tag;
        if(std::__copy(src,src+n,dst,tag,(int*)0)!=dst+n)++errors;
        for(unsigned i=0;i<10;++i){if(memcmp(dst+i,wanted+i,sizeof(Ptr)))++errors;
            if(deletes[i]!=expectDelete[i])++errors;
            if(!deletes[i]){if(groups[i]->refs!=counts[i])++errors;delete groups[i];}}
        ++cases;
    }
    printf("00448300_TEST %s %u counted-pointer range copies\n",errors?"FAIL":"PASS",cases);return errors!=0;
}
