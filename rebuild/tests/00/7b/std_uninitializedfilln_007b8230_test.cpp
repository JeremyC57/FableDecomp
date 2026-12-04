#define FABLE_RETAIL_STLP_UNINIT_FALSE_FASTCALL_DECL
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_PASS22_CPSCLIGHT_DATABASE_SERIALISE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CThingObject.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
#include <stdio.h>
#include <string.h>

static int failures;
static int alive;
static int stores;
static void verify(bool pass, int line)
{
    if (!pass) { printf("failure line %d\n",line); ++failures; }
}
#define CHECK(value) verify((value), __LINE__)
CBaseIntelligentPointer::CBaseIntelligentPointer() : PData(0) { ++alive; }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { --alive; }
CBaseObject* CBaseIntelligentPointer::GetPItem() const
{
    return reinterpret_cast<CBaseObject*>(PData);
}
void CBaseIntelligentPointer::SetPItem(CBaseObject* value)
{
    ++stores;
    PData = reinterpret_cast<CBaseObjectPointer*>(value);
}

typedef CIntelligentPointer<CThingObject> Pointer;

int main() {
    union { unsigned int align; unsigned char data[6*sizeof(Pointer)]; } arena;
    unsigned char token;
    Pointer ref;
    ref.SetPItem(reinterpret_cast<CBaseObject*>(&token));
    memset(arena.data,0xa5,sizeof(arena.data));
    Pointer* start = reinterpret_cast<Pointer*>(arena.data)+1;
    Pointer* finish=std::__uninitialized_fill_n(start,0U,ref,std::__false_type());
    CHECK(finish==start && alive==1);
    finish=std::__uninitialized_fill_n(start,4U,ref,std::__false_type());
    CHECK(finish==start+4 && alive==5);
    for (Pointer* p=start;p!=finish;++p) {
        CHECK(p->GetPItem()==reinterpret_cast<CBaseObject*>(&token));
        p->~Pointer();
    }
    for (unsigned int i=0;i<sizeof(Pointer);++i) CHECK(arena.data[i]==0xa5 && arena.data[5*sizeof(Pointer)+i]==0xa5);
    CHECK(alive==1);
    if (failures) return 1;
    puts("007b8230_TEST PASS zero and four placement copies, guard bytes and pointer lifetime");
    return 0;
}
