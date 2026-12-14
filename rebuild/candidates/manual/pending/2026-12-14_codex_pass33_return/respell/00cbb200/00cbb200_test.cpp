#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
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

typedef std::pair<CCharString, CCountedPointer<CEntityScriptBindingBase> > Entries;

#include <stdio.h>
#include <stdlib.h>
static unsigned strings, destroyed;
static void __fastcall finish(void* target) {
    if (target!=&destroyed) abort();
    ++destroyed;
}
inline CCharString::CCharString() {}
inline CCharString::~CCharString() { ++strings; }
int main() {
    CCharString anchor;
    for (unsigned trial=0;trial<4096;++trial) {
        const unsigned n=trial%32;
        unsigned expected=0, left=0;
        CCPPointerInfo* shared[32];
        strings=destroyed=0;
        Entries* items=static_cast<Entries*>(malloc((n+1)*sizeof(Entries)));
        if (!items) return 4;
        for (unsigned i=0;i<n;++i) {
            new(items+i) Entries();
            CCPPointerInfo*& block=items[i].second.Info;
            unsigned mode=(trial/32+i)%3;
            if (mode==0) continue;
            block=new CCPPointerInfo(mode,finish,&destroyed);
            if (mode==1) ++expected;
            else shared[left++]=block;
        }
        strings=0;
        std::__destroy_aux(items,items+n,std::__false_type());
        free(items);
        if (strings!=n) return 5;
        if (destroyed!=expected) return 2;
        for (unsigned j=0;j<left;++j) {
            if (shared[j]->RefCount!=1) return 3;
            delete shared[j];
        }
    }
    puts("00cbb200_TEST PASS 4096 null, unique and shared ranges");
    return 0;
}
