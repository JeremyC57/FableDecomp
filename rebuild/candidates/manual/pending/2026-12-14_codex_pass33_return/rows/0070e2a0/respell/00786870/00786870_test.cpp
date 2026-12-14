#define FABLE_TEST_LINK_SUBJECT
#define FABLE_TEST_SKELETAL_GETTER_DECLARATIONS
#include "00786870.cpp"
#include <assert.h>
#include <stdio.h>
struct Counter {unsigned count;void* deleter;};
struct Handle {void* object;Counter* info;};
static unsigned object[9],models[4],calls,chosen,refresh; static Counter counts[4];
static Handle& stored(){return *reinterpret_cast<Handle*>(object+7);}
inline void CTCSkeletalMorph::CalculateSkeletalMorph() const {
    assert(this==reinterpret_cast<const CTCSkeletalMorph*>(object) && static_cast<unsigned char>(object[3])!=0);++calls;
    if(refresh){stored().object=(chosen&1)?models+(chosen&3):0;stored().info=(chosen&2)?counts+(chosen&3):0;}
}
// Explicit template instantiation takes the private fixture method address.
// This keeps the standalone callee available as a pick-any definition.
template<void (CTCSkeletalMorph::*Method)() const> struct FixtureMethod {
    static void Run(const CTCSkeletalMorph& object) { (object.*Method)(); }
};
template struct FixtureMethod<&CTCSkeletalMorph::CalculateSkeletalMorph>;
int main(){unsigned cases=0;for(unsigned i=0;i<4096;++i){chosen=(i>>4)&3;refresh=(i>>3)&1;calls=0;unsigned dirty=i&1;object[3]=0xaa358800|dirty;stored().object=(i&2)?models+(i%4):0;stored().info=(i&4)?counts+(i%4):0;
    for(unsigned j=0;j!=4;++j){counts[j].count=10+j+i;counts[j].deleter=0;}
    for(unsigned pass=0;pass<2;++pass){const CCountedPointer<C3DSkeletalMorph> result=reinterpret_cast<const CTCSkeletalMorph*>(object)->GetPSkeletalMorph();const Handle& h=reinterpret_cast<const Handle&>(result);
        assert(calls==dirty&&object[3]==0xaa358800&&h.object==stored().object&&h.info==stored().info);for(unsigned j=0;j!=4;++j)assert(counts[j].count==10+j+i+unsigned(h.info==counts+j));++cases;}
    for(unsigned j=0;j!=4;++j)assert(counts[j].count==10+j+i);
}
printf("%u native dirty, recalculation, cached and counted-return cases\n00786870_TEST PASS\n",cases);return 0;}
