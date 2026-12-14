#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#include "libpk/CSampleRef.h"
inline CSampleRef::CSampleRef() : Sample(0), Key1(0), Key2(0), Key3(0) {}
int main() {
    union { long align; unsigned char bytes[sizeof(CSampleRef)]; } data, before;
    for (int i=0;i<4096;++i) {
        CSampleRef* sample=new (data.bytes) CSampleRef;
        sample->Key1=i;
        sample->Key2=-i;
        sample->Key3=i*17;
        before=data;
        sample->~CSampleRef();
        if (memcmp(&before,&data,sizeof(data))) return 1;
    }
    puts("00c25ca0_TEST PASS (4096 cases)");
    return 0;
}
