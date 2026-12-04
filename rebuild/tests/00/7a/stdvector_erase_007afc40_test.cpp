#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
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

namespace {
class Exercise : public std::vector<Pointer> {
public:
    void setup(unsigned char* tokens) {
        this->_M_start=(Pointer*)malloc(5*sizeof(Pointer));
        this->_M_finish=this->_M_start;this->_M_end_of_storage._M_data=this->_M_start+5;
        for(int i=0;i<5;++i) {new(this->_M_finish) Pointer; this->_M_finish->SetPItem(reinterpret_cast<CBaseObject*>(tokens+i));++this->_M_finish;}
    }
    Pointer* beginValue() { return this->_M_start; }
    Pointer* endValue() { return this->_M_finish; }
};
}
int main()
{
    unsigned char marks[5];{
        Exercise v;v.setup(marks);Pointer* first=v.beginValue();
        CHECK(v.erase(first+1,first+1)==first+1 && v.endValue()==first+5 && alive==5);
        CHECK(v.erase(first+1,first+3)==first+1 && v.endValue()==first+3 && alive==3);
        CHECK(first[0].GetPItem()==reinterpret_cast<CBaseObject*>(marks));
        CHECK(first[1].GetPItem()==reinterpret_cast<CBaseObject*>(marks+3));
        CHECK(first[2].GetPItem()==reinterpret_cast<CBaseObject*>(marks+4));
        CHECK(v.erase(first,first+3)==first && v.endValue()==first && alive==0);
    }
    if(failures) return 1; puts("007afc40_TEST PASS original erase, overlapping assignment, return and destruction");return 0;
}
