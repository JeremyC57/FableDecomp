#define FABLE_TEST_LINK_SUBJECT
#include "engine/CBaseObjectPointer.h"
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#include "fable_compiler.h"
#include "rebuild_abi.h"
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_CMINIMAPDISPLAY
#include "engine/CMiniMapDisplay.h"
typedef CMiniMapDisplay::CMarkerInfo Entry;

namespace std {
template<> void FABLE_FASTCALL _Construct<Entry,Entry>(Entry*, const Entry&);
}
#include <stdio.h>
#include <string.h>
#include <assert.h>
static CBaseObjectPointer*& linkOf(void* self)
{
    return *reinterpret_cast<CBaseObjectPointer**>(static_cast<unsigned char*>(self)+4);
}
#ifndef FABLE_PASS33_REAL_POINTERS
inline CBaseIntelligentPointer::CBaseIntelligentPointer() { linkOf(this)=0; }
inline CBaseIntelligentPointer::~CBaseIntelligentPointer() {
    if (linkOf(this)) --linkOf(this)->refcount;
}
inline CBaseObject* CBaseIntelligentPointer::GetPItem() const {
    CBaseObjectPointer*& link=linkOf(const_cast<CBaseIntelligentPointer*>(this));
    if (link && !link->object) { --link->refcount; link=0; }
    return link ? link->object : 0;
}
inline void CBaseIntelligentPointer::SetPItem(CBaseObject* item) {
    if (item) { linkOf(this)=linkOf(item); ++linkOf(this)->refcount; }
}
#endif

int main()
{
#ifndef FABLE_PASS33_REAL_POINTERS
    { CBaseIntelligentPointer empty; empty.SetPItem(empty.GetPItem()); }
#endif

    for (unsigned i=0;i!=4096;++i) {
        unsigned input[8]={0}, output[8], actor[2]={0};
        memset(output,0xcc,sizeof(output));
        Entry* src=reinterpret_cast<Entry*>(input);
        Entry* dst=reinterpret_cast<Entry*>(output);
        unsigned kind=i%3;
        CBaseObjectPointer record={kind==2 ? reinterpret_cast<CBaseObject*>(actor) : 0, 8};
        linkOf(actor)=&record;
        linkOf(src)=kind ? &record : 0;
        src->GraphicIndex=long(i)-2048;
        src->AutoMarker=(i&1)!=0;
        if((i&7)==0) {
            std::_Construct(static_cast<Entry*>(0),*src);
            assert(record.refcount==8 && linkOf(src)==(kind ? &record : 0));
        }
        std::_Construct(dst,*src);
        assert(output[0]!=0 && output[0]!=0xccccccccu);
        assert(linkOf(src)==(kind==2 ? &record : 0));
        assert(linkOf(dst)==(kind==2 ? &record : 0));
        assert(record.refcount==(kind==2 ? 9 : kind==1 ? 7 : 8));
        assert(dst->GraphicIndex==src->GraphicIndex && dst->AutoMarker==src->AutoMarker);
        for(unsigned j=sizeof(Entry);j<sizeof(output);++j)
            assert(reinterpret_cast<unsigned char*>(output)[j]==0xcc);
    }
    printf("0082c5e0_TEST PASS 4096 element copies and 512 null destinations\n");
    return 0;
}
