#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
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
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CThingAICreature.h"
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

typedef CIntelligentPointer<CThingAICreature> Pointer;
namespace std {
template void vector<Pointer>::_M_fill_insert(iterator,size_type,const value_type&);
template Pointer* vector<Pointer>::erase(iterator,iterator);
}

int main() {
    unsigned char tokens[3];
    {
        std::vector<Pointer> values;
        values.resize(3);
        CHECK(values.size()==3 && alive==3);
        for (unsigned int i=0;i<3;++i) {
            CHECK(values[i].GetPItem()==0);
            values[i].SetPItem(reinterpret_cast<CBaseObject*>(tokens+i));
        }
        values.resize(1);
        CHECK(values.size()==1 && alive==1 && values[0].GetPItem()==reinterpret_cast<CBaseObject*>(tokens));
        values.resize(1);
        CHECK(values.size()==1 && alive==1);
        values.resize(4);
        CHECK(values.size()==4 && alive==4 && values[0].GetPItem()==reinterpret_cast<CBaseObject*>(tokens));
        for (unsigned int j=1;j<4;++j) CHECK(values[j].GetPItem()==0);
        values.resize(0);
        CHECK(values.size()==0 && alive==0);
    }
    if (failures) return 1;
    puts("007b00c0_TEST PASS original resize preserves prefix, appends null smart pointers and destroys removed values");
    return 0;
}
