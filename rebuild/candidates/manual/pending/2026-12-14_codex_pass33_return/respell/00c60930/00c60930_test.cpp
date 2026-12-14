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
static unsigned cleared, freed, destroyed;
static CEAXBufferList* list[32];
inline void CEAXListener::DeleteChangesList() { assert(!cleared && !freed); ++cleared; lpChanges=0; }
extern "C" void __cdecl CodaFree(void* p) {
    assert(cleared==1 && freed<destroyed && list[freed++]==p);
    free(p);
}
extern "C" void* __cdecl CodaMalloc(unsigned int n) { return malloc(n); }
inline CEAXBufferList::CEAXBufferList() {}
inline CEAXBufferList::~CEAXBufferList() {
    assert(list[destroyed++]==this);
}
int main() {
    assert(&CEAXListener::DeleteChangesList);
    unsigned count=0;
    for(unsigned n=0;n<=32;++n) {
        cleared=freed=destroyed=0;
        {
            CEAXListener listener;
            listener.m_lpBufferList=0;
            listener.lpChanges=0;
            for(unsigned i=n;i>0;--i) {
                CEAXBufferList* node=new CEAXBufferList;
                node->lpNext=listener.m_lpBufferList;
                list[i-1]=listener.m_lpBufferList=node;
            }
        }
        assert(cleared==1 && freed==n && destroyed==n);
        ++count;
    }
    printf("%u cases\n",count);
    puts("00c60930_TEST PASS");
    return 0;
}
