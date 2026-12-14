#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_CTCPERCEIVETHING
#define FABLE_RETAIL_CTCPERCEIVETHING_AWARENESS
#define FABLE_RETAIL_CTCPERCEIVETHING_AWARE_CALLED
#define private public
#define protected public
#include "engine/CTCPerceiveThing.h"
#undef private
#undef protected
int main()
{
    union { double alignment; unsigned char bytes[sizeof(CTCPerceiveThing)]; } frame;
    CTCPerceiveThing* tc = reinterpret_cast<CTCPerceiveThing*>(&frame);
    const unsigned int values[] = {0, 0x80000000u, 0x3f800000u, 0xbf800000u,
        0x7f800000u, 0xff800000u, 0x7fc00000u, 0x00800000u};
    for(unsigned i=0;i<4096;++i) {
        memset(frame.bytes,i&255,sizeof frame.bytes);
        unsigned word=values[i%8];
        memcpy(&tc->AwarenessTimer,&word,4);
        unsigned char before[sizeof frame.bytes];
        memcpy(before,frame.bytes,sizeof before);
        if(tc->IsAwareOfThing() != (i%8>=2)) return 1;
        if(memcmp(before,frame.bytes,sizeof before)) return 2;
    }
    puts("00643b3b_TEST PASS 4096 timer and unchanged-state checks");
    return 0;
}
