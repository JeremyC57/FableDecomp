#define FABLE_TEST_LINK_SUBJECT
#define FABLE_TEST_SKELETAL_SET_DECLARATIONS
#include "00a3c350.cpp"
#include <assert.h>
#include <stdio.h>
struct Count {unsigned refs;void (__fastcall *deleter)(void*);void* token;};
struct Handle {void* value;Count* count;};
static unsigned blend[2],shared[2][8],tokens[5],calls,deleted,selected;
static Handle& morph(unsigned index){return *reinterpret_cast<Handle*>(shared[index]+6);}
inline void C3DAnimationBlendState::MakeOwnCopyOfData(){
    assert(this==reinterpret_cast<C3DAnimationBlendState*>(blend));++calls;blend[1]=reinterpret_cast<unsigned>(shared[selected]);
}
static void __fastcall dispose(void* value){assert(value==tokens+4);++deleted;}
// Explicit template instantiation takes the private fixture method address.
// This keeps the standalone callee available as a pick-any definition.
template<void (C3DAnimationBlendState::*Method)()> struct FixtureMethod {
    static void Run(C3DAnimationBlendState& object) { (object.*Method)(); }
};
template struct FixtureMethod<&C3DAnimationBlendState::MakeOwnCopyOfData>;
int main(){
    unsigned cases=0;
    for(unsigned n=0;n<8192;++n){
        Count retained={9,dispose,tokens+4},newRef={7,dispose,tokens+4};
        Count* oldCount=n&1?new Count:0;
        if(oldCount){oldCount->refs=1+(n%3);oldCount->deleter=dispose;oldCount->token=tokens+4;}
        unsigned oldRefs=oldCount?oldCount->refs:0;selected=(n>>1)&1;calls=deleted=0;
        Handle old={n&4?tokens:0,oldCount};Handle other={tokens+3,&retained};morph(selected)=old;morph(1-selected)=other;
        Handle input={n&8?old.value:n&16?tokens+1:0,(n&32)?oldCount:((n&64)?&newRef:0)};
        if(n&128)input=old;
        blend[1]=reinterpret_cast<unsigned>(shared[1-selected]);
        const Handle& arg=(n&256)?morph(selected):input;
        bool changes=arg.count!=old.count;bool freeOld=changes&&oldRefs==1;
        Count* requested=arg.count;void* value=changes?arg.value:old.value;
        reinterpret_cast<C3DAnimationBlendState*>(blend)->SetSkeletalMorph(reinterpret_cast<const CCountedPointer<const C3DSkeletalMorph>&>(arg));
        assert(calls==1&&blend[1]==reinterpret_cast<unsigned>(shared[selected])&&morph(selected).value==value);
        assert(morph(selected).count==(changes?requested:oldCount)&&deleted==unsigned(freeOld));
        assert(newRef.refs==7+unsigned(changes&&requested==&newRef)&&retained.refs==9&&morph(1-selected).count==&retained);
        if(oldCount&&!freeOld){assert(oldCount->refs==oldRefs-unsigned(changes)+unsigned(changes&&requested==oldCount));delete oldCount;}
        ++cases;
    }
    printf("%u native copy-on-write dispatch, aliasing, replacement and final-release cases\n00a3c350_TEST PASS\n",cases);return 0;
}
