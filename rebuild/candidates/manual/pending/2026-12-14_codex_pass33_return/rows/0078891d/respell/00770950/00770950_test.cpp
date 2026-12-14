#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>
class C3DVector { public: float x,y,z; };
namespace std {
template<class T,class U> struct pair {T first;U second;};
struct __false_type {};
template<class T>class allocator;
template<class T,class A=allocator<T> >class vector {
protected: void _M_clear();
public: T* first; T* last; T* limit;
};
template<class I,class O>O __fastcall __uninitialized_copy(I,I,O,const __false_type&);
}
typedef std::pair<C3DVector,C3DVector> PointPair;

typedef std::vector<PointPair> Trail;
typedef std::vector<Trail> Trails;
struct Exposed : Trails {using Trails::_M_clear;};
static Trail trails[8];static PointPair points[8][9];
static unsigned num,cases,errors;static void* freed[12];
extern "C" void __cdecl free(void* ptr){if(num<12)freed[num++]=ptr;else ++errors;}
int main(){
    for(unsigned seed=0;seed!=8;++seed)for(unsigned n=0;n<=8;++n)for(unsigned mask=0;mask<(1u<<n);++mask){
        for(unsigned allocated=(n?1:0);allocated<=1;++allocated){
            Exposed outer;num=0;
            outer.first=allocated?trails:0;outer.last=allocated?trails+n:0;outer.limit=allocated?trails+8:0;
            for(unsigned j=0;j<n;++j){
                bool live=(mask&(1u<<j))!=0;trails[j].first=live?points[j]:0;
                trails[j].last=live?points[j]+((seed+j)%9):0;trails[j].limit=live?points[j]+9:0;
            }
            outer._M_clear();
            unsigned count=0;
            for(unsigned j=0;j<n;++j)if(mask&(1u<<j)){if(freed[count++]!=points[j])++errors;}
            if(allocated && freed[count++]!=trails)++errors;
            if(count!=num)++errors;
            ++cases;
        }
    }
    printf("00770950_TEST %s cases=%u errors=%u\n",errors?"FAIL":"PASS",cases,errors);return errors!=0;
}
