#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/fable_nscript_forward.h"
#include "stlport/fable_containers.h"
class CActiveEntityScriptBase;

typedef std::_List_base<CCountedPointer<CSpawnedFuncBase>, std::allocator<CCountedPointer<CSpawnedFuncBase> > > Entries;

#include <stdio.h>
#include <stdlib.h>
static unsigned strings, destroyed;
static void __fastcall finish(void* target) {
    if (target!=&destroyed) abort();
    ++destroyed;
}
int main() {
    for (unsigned trial=0;trial<4096;++trial) {
        const unsigned n=trial%32;
        unsigned expected=0, left=0;
        CCPPointerInfo* shared[32];
        strings=destroyed=0;
        std::list<CCountedPointer<CSpawnedFuncBase> > items;
        for (unsigned i=0;i<n;++i) {
            CCountedPointer<CSpawnedFuncBase> empty;
            items.push_back(empty);
            CCPPointerInfo*& block=items.back().Info;
            unsigned mode=(trial/32+i)%3;
            if (mode==0) continue;
            block=new CCPPointerInfo(mode,finish,&destroyed);
            if (mode==1) ++expected;
            else shared[left++]=block;
        }
        strings=0;
        items.clear();
        if (items.begin()!=items.end()) return 1;
        items.clear();
        if (destroyed!=expected) return 2;
        for (unsigned j=0;j<left;++j) {
            if (shared[j]->RefCount!=1) return 3;
            delete shared[j];
        }
    }
    puts("00cbb090_TEST PASS 4096 null, unique and shared ranges");
    return 0;
}
