#ifndef FABLE_TEST_LINK_SUBJECT
#include "0091b9f0.cpp"
#else
// Non-const game-thing query for a const perception pointer.
// Leaf: ??$GetTC@$$CBVCTCPerceiveThing@@@CThing@@QAE_NPAPBVCTCPerceiveThing@@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCPERCEIVETHING
#define FABLE_RETAIL_CTCPERCEIVETHING_AWARENESS
#define FABLE_RETAIL_OPINIONREACTIONROOT_ISRUNNABLE_PASS27
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCPerceiveThing.h"
#endif
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main() {
    unsigned long thing[32]={0},entries[5][2],tokens[6];
    CThing& c=*reinterpret_cast<CThing*>(thing);
    const CTCPerceiveThing* p;
    for(unsigned at=0;at<5;++at) {
        for(unsigned i=0;i<5;++i) {
            entries[i][0]=52+i-at;entries[i][1]=reinterpret_cast<unsigned long>(tokens+i);
        }
        thing[0x44/4]=reinterpret_cast<unsigned long>(entries);thing[0x48/4]=reinterpret_cast<unsigned long>(entries+5);
        p=reinterpret_cast<CTCPerceiveThing*>(tokens+5);
        thing[0x24/4]=0;assert(!c.GetTC(&p) && p==reinterpret_cast<CTCPerceiveThing*>(tokens+5));
        thing[0x24/4]=1U<<20;assert(c.GetTC(&p) && p==reinterpret_cast<CTCPerceiveThing*>(tokens+at));
    }
    puts("0091b9f0_TEST PASS");
}
