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
    for(unsigned k=0;k<256;++k)for(unsigned a=0;a<3;++a)for(unsigned b=0;b<3;++b)for(unsigned self=0;self<2;++self){
        C3DAnimationStateBase src[2];C3DAnimationTransitionState t;State next;unsigned refs[2],released[2];
        for(unsigned j=0;j<2;++j){src[j].refs=refs[j]=1+(k>>(3*j))%7;src[j].releases=released[j]=0;}
        t.end.object=a<2?src+a:0;t.start.object=src+1;t.progress=0.375f;next.object=b<2?src+b:0;
        C3DAnimationStateBase* expected=self?t.end.object:next.object;
        if(t.end.object!=expected){if(t.end.object&&!--refs[a])++released[a];if(expected)++refs[expected-src];}
        t.SetEndState(self?t.end:next);
        if(t.end.object!=expected||t.start.object!=src+1||t.progress!=0.375f) return 1;
        for(unsigned j=0;j<2;++j)if(src[j].refs!=refs[j]||src[j].releases!=released[j])return 1;
        ++cases;
    }printf("007105a0_TEST PASS %u transition endpoint replacements\n",cases);return C3DAnimationStateBase::errors!=0;
}
