#define PEEK_ALONE
#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <assert.h>
#include <string.h>
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CLOOKDEF
#define FABLE_RETAIL_C3DVECTOR_NOT_EQUAL
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCANIMATIONCOMPLEX_FULL
#define FABLE_RETAIL_CANIMATETHING_MAINANIM
#define FABLE_RETAIL_CANIMSET_TYPE
#define FABLE_RETAIL_CANIMSET_STRAFE_ACCESSORS_PASS24
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_COMPONENT_QUERY_PASS27
#include "engine/CTCAnimationComplex.h"
#include "engine/CTCLook.h"
#ifndef REAL_PEEK
#ifndef PEEK_ALONE
static const CTCAnimationComplex* expected;
const CAnimateThing& CTCAnimationComplex::PeekAnimation() const {
    assert(this==expected);
    return *PAnimation;
}
#endif
#endif

int main() {
    unsigned long state[(sizeof(CAnimateThing)+3)/4]={0};
    unsigned long complex[(sizeof(CTCAnimationComplex)+3)/4]={0};
    const CTCAnimationComplex* component=reinterpret_cast<CTCAnimationComplex*>(complex);
#ifdef PEEK_ALONE
    for (unsigned i=0;i<4096;++i) {
        const CAnimateThing* p=reinterpret_cast<CAnimateThing*>(state+(i%8));
        complex[3]=reinterpret_cast<unsigned long>(p);
        assert(&component->PeekAnimation()==p);
    }
    puts("PASS 4096 animation owner reads");
#else
#ifndef REAL_PEEK
    expected=component;
#endif
    unsigned long look[(sizeof(CTCLook)+3)/4]={0};
    unsigned long thing[(sizeof(CThing)+3)/4]={0};
    unsigned long entries[16]={0};
    short animations[4]={0};
    look[1]=reinterpret_cast<unsigned long>(thing);
    thing[10]=1u<<26;
    thing[17]=reinterpret_cast<unsigned long>(entries);
    complex[3]=reinterpret_cast<unsigned long>(state);
    for (unsigned i=0;i<8192;++i) {
        unsigned pos=(i>>5)&7;
        for (unsigned j=0;j<8;++j) {
            entries[j*2]=90+j-pos;
            entries[j*2+1]=j==pos?reinterpret_cast<unsigned long>(complex):0;
        }
        thing[18]=thing[19]=reinterpret_cast<unsigned long>(entries+2*(pos+1+(i>>8)%(8-pos)));
        unsigned kind=i&15;
        unsigned flags=(i>>8)&31;
        state[1]=reinterpret_cast<unsigned long>(animations);
        state[2]=reinterpret_cast<unsigned long>(animations+((i>>4)&1));
        state[20]=kind|(flags<<8);
        bool yes=reinterpret_cast<const CTCLook*>(look)->IsCurrentlyTurningViaAnimation();
        assert(yes==(kind==7 && (i&16) && !(flags&2)));
    }
    puts("PASS 8192 turning animation states");
#endif
}
