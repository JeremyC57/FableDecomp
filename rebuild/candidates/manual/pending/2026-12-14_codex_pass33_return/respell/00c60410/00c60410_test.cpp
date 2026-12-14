#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define FABLE_RETAIL_CEAXLISTENER_PRIMARY_FX_SLOT
#define FABLE_RETAIL_CEAXBUFFER_CTOR_PASS23
struct Fixture;
#define private private: friend struct ::Fixture; private
#include "engine/CEAXBuffer.h"
#undef private
#include <float.h>
template<class T> union Storage {
    double alignment;
    unsigned char data[sizeof(T)];
    T& reset() { memset(data,0,sizeof data); return *reinterpret_cast<T*>(data); }
};
static CEAXListener* owner;
static _CHANGES* pending;
static unsigned released;
extern "C" void __cdecl CodaFree(void* p) {
    assert(p==pending && pending!=0);
    pending=pending->next;
    assert(owner->lpChanges==pending);
    ++released;
}
int main() {
    unsigned count=0;
    for(unsigned n=0;n<=256;++n) {
        _CHANGES list[256];
        Storage<CEAXListener> data;
        owner=&data.reset();
        for(unsigned j=0;j<n;++j) {
            list[j].next=owner->lpChanges;
            owner->lpChanges=&list[j];
        }
        pending=owner->lpChanges;
        released=0;
        owner->DeleteChangesList();
        assert(!pending && !owner->lpChanges && released==n);
        owner->DeleteChangesList();
        assert(released==n);
        count+=2;
    }
    printf("%u cases\n",count);
    puts("00c60410_TEST PASS");
    return 0;
}
