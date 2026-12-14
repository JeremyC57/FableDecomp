#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdlib>
#include <cstdio>
class CEngineTextureMorph{public:unsigned words[5];};
namespace std {
struct __false_type{};struct random_access_iterator_tag{};
template<class T>class allocator{};
template<class T,class A>class vector{public:T* first;T* last;T* cap;vector&operator=(const vector&);protected:void _M_clear();};
template<class T,class A>inline void vector<T,A>::_M_clear(){free(first);first=last=cap=0;}
template<class I,class O>inline O __fastcall __uninitialized_copy(I first,I last,O result,const __false_type&){while(first!=last)*result++=*first++;return result;}
template<class I,class O,class D>inline O __fastcall __copy(I first,I last,O result,const random_access_iterator_tag&,D*){while(first!=last)*result++=*first++;return result;}
template<class I>inline void __fastcall _Destroy(I first,I last){while(first!=last){first->~CEngineTextureMorph();++first;}}
}
typedef std::vector<CEngineTextureMorph,std::allocator<CEngineTextureMorph> > MorphVector;
struct FixtureAccess:MorphVector{using MorphVector::_M_clear;};
static void fill(CEngineTextureMorph* p,unsigned n,unsigned seed){
    for(unsigned i=0;i<n;++i)for(unsigned j=0;j<5;++j)p[i].words[j]=seed+11*i+j;
}
int main(){
    const CEngineTextureMorph original={{1,2,3,4,5}};CEngineTextureMorph tmp;
    std::__false_type plain;std::random_access_iterator_tag random;
    assert(std::__uninitialized_copy(&original,&original+1,&tmp,plain)==&tmp+1);
    assert(std::__copy(&original,&original+1,&tmp,random,(int*)0)==&tmp+1);
    std::_Destroy(&tmp,&tmp+1);
    for(unsigned i=0;i<16384;++i){
        const unsigned cap=i%12,old=(i/12)%(cap+1),requested=(i/7)%14;
        CEngineTextureMorph sourceData[14];fill(sourceData,requested,i+499);
        MorphVector source;source.first=sourceData;source.last=source.cap=sourceData+requested;
        FixtureAccess dest;dest.first=cap?static_cast<CEngineTextureMorph*>(malloc(sizeof(CEngineTextureMorph)*cap)):0;
        dest.last=dest.first+old;dest.cap=dest.first+cap;fill(dest.first,old,i);
        CEngineTextureMorph* previous=dest.first;MorphVector& v=dest;
        if(i&16){assert(&(v=v)==&v && v.first==previous && v.last==v.first+old);}
        assert(&(v=source)==&v && v.last==v.first+requested);
        if(requested<=cap)assert(v.first==previous && v.cap==v.first+cap);
        else assert(v.first!=previous && v.cap==v.last);
        for(unsigned k=0;k<requested;++k)for(unsigned j=0;j<5;++j)assert(v.first[k].words[j]==sourceData[k].words[j]);
        dest._M_clear();
    }
    puts("00728830_TEST PASS 16384 grow, shrink, reuse and self-assignment cases");
}
