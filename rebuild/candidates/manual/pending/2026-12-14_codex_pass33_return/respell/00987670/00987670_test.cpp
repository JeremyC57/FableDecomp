#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_C4DVECTOR_DEFAULT_OUTOFLINE
#include "engine/C4DVector.h"
#include <new>
#include <stdio.h>
#include <string.h>

int main()
{
    unsigned long storage[6], before[6];
    if (sizeof(C4DVector)!=16) return 1;
    for (unsigned i=0;i<8192;++i) {
        for (unsigned j=0;j<6;++j)
            storage[j]=(i+1)*1664525u + j*1013904223u;
        memcpy(before,storage,sizeof(storage));
        C4DVector* v=new (storage+1) C4DVector;
        if (static_cast<void*>(v)!=storage+1 || memcmp(before,storage,sizeof(storage))) return 1;
        v->X=1; v->Y=2; v->Z=3; v->W=4;
        if (v->X!=1 || v->Y!=2 || v->Z!=3 || v->W!=4) return 1;
        v->~C4DVector();
    }
    puts("00987670_TEST PASS 8192 guarded construction cases");
    return 0;
}
