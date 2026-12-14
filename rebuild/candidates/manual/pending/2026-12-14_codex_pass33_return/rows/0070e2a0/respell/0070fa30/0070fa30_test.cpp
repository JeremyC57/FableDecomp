#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>
class C3DAnimationStateBase {
public:
    virtual void Reserved(){++errors;}
    virtual void Release(){++releases;}
    unsigned refs,releases;
    static unsigned errors;
};
unsigned C3DAnimationStateBase::errors=0;
class C3DAnimationTransitionState;
template<class T>class CIVCountedPointer {public:T* object;};
typedef CIVCountedPointer<C3DAnimationStateBase> State;
typedef CIVCountedPointer<C3DAnimationTransitionState> Handle;
class C3DAnimationTransitionState {
public:
    virtual void Reserved(){++C3DAnimationStateBase::errors;}
    virtual void Release(){++releases;}
    unsigned refs;
    State start,end;
    float progress;
    unsigned releases;
    void SetEndState(const State&);
};
namespace std {
struct __false_type{};
template<class T>class allocator{};
template<class I>void __fastcall __destroy_aux(I,I,const __false_type&);
template<class I,class O>O __fastcall __uninitialized_copy(I,I,O,const __false_type&);
template<class T,class A=allocator<T> >class vector {
protected:void _M_insert_overflow(T*,const T&,const __false_type&,unsigned,bool);
public:T* first;T* last;T* limit;
    void push_back(const T&);
};
}
int main(){
    unsigned cases=0;
    for(unsigned seed=0;seed<64;++seed)for(unsigned start=0;start<4;++start)for(unsigned out=0;out<4;++out)for(unsigned count=0;count<=16;++count){
        C3DAnimationTransitionState events[7];Handle range[23],dst[23],before[23],expected[23];unsigned refs[7];
        for(unsigned k=0;k<7;++k){events[k].refs=refs[k]=7+k;events[k].releases=0;}
        for(unsigned i=0;i<23;++i){unsigned key=(seed+i*(seed%7+1))%11;range[i].object=key<7?events+key:0;}
        memcpy(before,range,sizeof(range));memset(dst,0x5a,sizeof(dst));memcpy(expected,dst,sizeof(dst));
        for(unsigned i=0;i<count;++i){expected[i+out]=range[i+start];if(range[i+start].object)++refs[range[i+start].object-events];}
        std::__false_type tag;
        if(std::__uninitialized_copy(range+start,range+start+count,dst+out,tag)!=dst+out+count) return 1;
        if(memcmp(before,range,sizeof(range))||memcmp(expected,dst,sizeof(dst)))return 1;
        for(unsigned k=0;k<7;++k)if(events[k].refs!=refs[k]||events[k].releases)return 1;
        ++cases;
    }printf("0070fa30_TEST PASS %u intrusive uninitialized range copies\n",cases);return C3DAnimationStateBase::errors!=0;
}
