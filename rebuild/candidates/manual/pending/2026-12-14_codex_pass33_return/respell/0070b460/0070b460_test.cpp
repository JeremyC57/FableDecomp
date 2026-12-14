#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCANIMATIONCOMPLEX_FULL
#define FABLE_RETAIL_CTCANIMATIONCOMPLEX_GETANIMATION_PASS26
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/CTCAnimationComplex.h"

#include <stdio.h>
#include <string.h>
int main() {
    union { double align; unsigned char data[sizeof(CTCAnimationComplex)]; } owner;
    union { double align; unsigned char data[sizeof(CAnimateThing)]; } storage[16];
    for(unsigned i=0;i<4096;++i) {
        memset(owner.data,i&255,sizeof owner.data);
        CAnimateThing* item=reinterpret_cast<CAnimateThing*>(&storage[i%16]);
        memcpy(owner.data+12,&item,4);
        unsigned char saved[sizeof owner.data];
        memcpy(saved,owner.data,sizeof saved);
        if(&reinterpret_cast<CTCAnimationComplex*>(&owner)->GetAnimation()!=item) return 1;
        if(memcmp(saved,owner.data,sizeof saved)) return 2;
    }
    puts("0070b460_TEST PASS 4096 owner reads");
    return 0;
}
