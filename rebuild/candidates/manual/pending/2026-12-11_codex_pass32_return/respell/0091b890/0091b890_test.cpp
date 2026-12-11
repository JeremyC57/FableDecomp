#include <assert.h>
#include <stdio.h>
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MEM_FUN_PTR
#ifndef FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_STLP_FOR_EACH_BODY
#endif
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
class CTCPerceiveThing {
public:
    unsigned Id;
    void Notify() const;
    void SetAsIndirectlyAwareOfPerceivedThing();
    void Other();
};
static unsigned sequence[32], used;
void CTCPerceiveThing::SetAsIndirectlyAwareOfPerceivedThing() { sequence[used++]=Id; }
void CTCPerceiveThing::Other() { sequence[used++]=20+Id; }
int main() {
    CTCPerceiveThing entries[3]={{1},{2},{3}};
    typedef std::list<CTCPerceiveThing*> Things;
    for(unsigned which=0;which<2;++which) for(unsigned count=0;count<=9;++count) for(unsigned skip=0;skip<=count;++skip) {
        Things list;
        for(unsigned i=0;i<count;++i) list.push_back(&entries[(2*i)%3]);
        Things::iterator first=list.begin();for(i=0;i<skip;++i) ++first;
        used=0;
        std::mem_fun_t<void,CTCPerceiveThing> fn(which?&CTCPerceiveThing::Other:&CTCPerceiveThing::SetAsIndirectlyAwareOfPerceivedThing);
        std::mem_fun_t<void,CTCPerceiveThing> returned=std::for_each(first,list.end(),fn);
        assert(used==count-skip);
        for(i=skip;i<count;++i) assert(sequence[i-skip]==20*which+entries[(2*i)%3].Id);
        returned(&entries[0]);assert(sequence[used-1]==20*which+entries[0].Id);
    }
    puts("0091b890_TEST PASS");
}
