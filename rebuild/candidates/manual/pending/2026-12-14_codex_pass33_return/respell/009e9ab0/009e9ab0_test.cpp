#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CDATEANDTIME_CTOR
#include "engine/CDateAndTime.h"
#include <stdio.h>
#include <string.h>
#include <new>
int main() {
    unsigned long storage[9];
    if (sizeof(CDateAndTime)!=28) return 1;
    for (int i=0; i<256; ++i) {
        memset(storage,i,sizeof(storage));
        CDateAndTime* date=new (storage+1) CDateAndTime;
        if (static_cast<void*>(date)!=static_cast<void*>(storage+1)) return 2;
        for (int j=1;j<8;++j) if (storage[j]!=0) return 3;
        if (storage[0]!=0x01010101UL*i || storage[8]!=storage[0]) return 4;
        date->~CDateAndTime();
    }
    puts("009e9ab0_TEST PASS 256 fills and both guards");
    return 0;
}
