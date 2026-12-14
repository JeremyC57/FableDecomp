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
#include <new>
int main(){
    unsigned cases=0,growths=0;
    for(unsigned n=0;n<16;++n)for(unsigned cap=n;cap<=18;++cap)for(unsigned seed=0;seed<64;++seed){
        C3DAnimationTransitionState events[5];Handle next,before[24];std::vector<Handle> r;
        Handle* old=cap?static_cast<Handle*>(::operator new(cap*sizeof(Handle))):0;
        unsigned expectedRefs[5];
        for(unsigned k=0;k<5;++k){expectedRefs[k]=events[k].refs=7+k;events[k].releases=0;}
        for(unsigned i=0;i<n;++i){old[i].object=(i%3)?events+i%5:0;before[i]=old[i];if(old[i].object)++events[i%5].refs,++expectedRefs[i%5];}
        r.first=old;r.last=old+n;r.limit=old+cap;next.object=seed%6<5?events+seed%6:0;
        Handle* input=(n&&seed%2)?old+seed%n:&next;
        before[n]=*input;if(input->object)++expectedRefs[input->object-events];
        r.push_back(*input);
        if(r.last-r.first!=n+1||r.limit<r.last||memcmp(r.first,before,(n+1)*sizeof(Handle)))return 1;
        if(n==cap){if(r.first==old) return 1;++growths;}else if(r.first!=old||r.limit!=old+cap)return 1;
        for(unsigned k=0;k<5;++k)if(events[k].refs!=expectedRefs[k]||events[k].releases)return 1;
        ::operator delete(r.first);++cases;
    }
    printf("00711c50_TEST PASS %u intrusive appends, %u native growths\n",cases,growths);return 0;
}
