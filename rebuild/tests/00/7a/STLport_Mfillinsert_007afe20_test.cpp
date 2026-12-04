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
namespace std {
template void vector<CIntelligentPointer<CThingAICreature> >::_M_insert_overflow(
    iterator, const value_type&, const __false_type&, size_type, bool);
}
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
class PointerList : public std::vector<Pointer> {
public:
    void reserveEmpty(unsigned int count) {
        this->_M_start = static_cast<Pointer*>(malloc(count * sizeof(Pointer)));
        this->_M_finish = this->_M_start;
        this->_M_end_of_storage._M_data = this->_M_start + count;
    }
    void insert(unsigned int where, unsigned int count, const Pointer& item) {
        this->_M_fill_insert(this->_M_start + where, count, item);
    }
    Pointer& at(unsigned int i) { return this->_M_start[i]; }
    unsigned int count() const { return this->_M_finish-this->_M_start; }
    unsigned int allocated() const { return this->_M_end_of_storage._M_data-this->_M_start; }
};
}
int main()
{
    unsigned char tokens[5];
    {
        Pointer items[5];
        for (unsigned int i=0;i<5;++i)
            items[i].SetPItem(reinterpret_cast<CBaseObject*>(tokens+i));
        PointerList list;
        list.reserveEmpty(10);
        list.insert(0,0,items[0]);
        CHECK(list.count()==0 && alive==5 && stores==5);
        list.insert(0,3,items[0]);
        list.insert(3,1,items[1]);
        list.insert(1,1,items[2]);
        // elems_after > n: checked through a self-alias on each side of the shift.
        list.insert(0,1,list.at(4));
        // elems_after <= n with spare space.
        list.insert(5,3,items[3]);
        CHECK(list.count()==9 && list.allocated()==10 && alive==14);
        const unsigned int expected[] = {1,0,2,0,0,3,3,3,1};
        for (unsigned int j=0;j<9;++j)
            CHECK(list.at(j).GetPItem()==reinterpret_cast<CBaseObject*>(tokens+expected[j]));
        list.insert(3,2,list.at(0));
        CHECK(list.count()==11 && list.allocated()==18 && alive==16);
        const unsigned int grown[] = {1,0,2,1,1,0,0,3,3,3,1};
        for (unsigned int k=0;k<11;++k)
            CHECK(list.at(k).GetPItem()==reinterpret_cast<CBaseObject*>(tokens+grown[k]));
        CHECK(stores>20);
    }
    CHECK(alive==0);
    if (failures) return 1;
    puts("007afe20_TEST PASS zero, end, both in-place branches, self-alias, real growth and pointer lifetimes");
    return 0;
}
