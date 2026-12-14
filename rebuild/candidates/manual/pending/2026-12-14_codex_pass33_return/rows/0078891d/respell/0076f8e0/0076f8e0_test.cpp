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

int main(){
    unsigned errors=0,cases=0;
    PointPair src[48],dest[48],expected[48];std::__false_type tag;
    for(unsigned i=0;i<48;++i){
        src[i].first.x=float(i);src[i].first.y=float(i*i);src[i].first.z=-float(i)-0.75f;
        src[i].second.x=float(i)+0.25f;src[i].second.y=float(i)*1.5f;src[i].second.z=-float(i*i);
    }
    for(unsigned n=0;n<=32;++n)for(unsigned x=0;x<=16;++x)for(unsigned y=0;y<=16;++y){
        memset(dest,0x5b,sizeof(dest));memcpy(expected,dest,sizeof(dest));
        memcpy(expected+y,src+x,n*sizeof(PointPair));
        const PointPair* base=src+x;
        PointPair* end=std::__uninitialized_copy(base,base+n,dest+y,tag);
        if(end!=dest+y+n || memcmp(expected,dest,sizeof(dest)))++errors;
        ++cases;
    }
    printf("0076f8e0_TEST %s cases=%u errors=%u\n",errors?"FAIL":"PASS",cases,errors);return errors!=0;
}
