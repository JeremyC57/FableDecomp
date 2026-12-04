#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCUNHOLYPOWER_CANCELFORCUTSCENE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_SPELL_EFFECT_COPY_PASS31
#define FABLE_RETAIL_CTCUNHOLYPOWER_IMPLICIT_INFO_DTORS
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#include "engine/CThing.h"
#include "engine/CTCUnholyPower.h"

namespace std {
// The parameter names below are looked up in the vector member scope.
template void vector<CTCUnholyPower::PerEffectInfo>::_M_insert_overflow(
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
CTCUnholyPower::PerEffectInfo::PerEffectInfo() {}

namespace {
template<class T> class ExerciseVector : public std::vector<T> {
public:
    void insertCopies(unsigned int where, const T& item, unsigned int count, bool atEnd)
    {
        T* pos = this->_M_start;
        if (where) pos += where;
        this->_M_insert_overflow(pos, item, std::__false_type(), count, atEnd);
    }
    unsigned int allocated() const { return this->_M_end_of_storage._M_data - this->_M_start; }
    unsigned int used() const { return this->_M_finish - this->_M_start; }
    T& at(unsigned int i) { return this->_M_start[i]; }
};
}

// A test-only definition of this original public static member provides legal
// access to its private record type. No production overflow definition is in
// this test object. The separate object owns growth and performs actual copies.
ETCInterfaceType FABLE_FASTCALL CTCUnholyPower::StatGetInterfaceType()
{
    unsigned char tokenA, tokenB, tokenC;
    {
        PerEffectInfo aa, bb, cc;
        aa.Position.X=1; aa.Position.Y=2; aa.Position.Z=3;
        bb.Position.X=4; bb.Position.Y=5; bb.Position.Z=6;
        cc.Position.X=7; cc.Position.Y=8; cc.Position.Z=9;
        aa.Effect.SetPItem(reinterpret_cast<CBaseObject*>(&tokenA));
        bb.Effect.SetPItem(reinterpret_cast<CBaseObject*>(&tokenB));
        cc.Effect.SetPItem(reinterpret_cast<CBaseObject*>(&tokenC));
        ExerciseVector<PerEffectInfo> vec;
        vec.push_back(aa);
        CHECK(vec.used()==1 && vec.allocated()==1 && alive==4);
        vec.push_back(bb);
        CHECK(vec.used()==2 && vec.allocated()==2);
        vec.push_back(cc);
        CHECK(vec.used()==3 && vec.allocated()==4);
        vec.push_back(aa);
        CHECK(vec.used()==4 && vec.allocated()==4 && alive==7);
        vec.push_back(vec.at(1));
        CHECK(vec.used()==5 && vec.allocated()==8 && alive==8);
        CHECK(vec.at(0).Position.X==1 && vec.at(1).Position.Y==5 && vec.at(2).Position.Z==9);
        CHECK(vec.at(3).Effect.GetPItem()==reinterpret_cast<CBaseObject*>(&tokenA));
        CHECK(vec.at(4).Effect.GetPItem()==reinterpret_cast<CBaseObject*>(&tokenB));
        CHECK(stores>=15);

    }
    CHECK(alive==0);
    return static_cast<ETCInterfaceType>(0);
}
int main()
{
    CTCUnholyPower::StatGetInterfaceType();
    if (failures) return 1;
    puts("00798410_TEST PASS public push_back, fast path, true growth and aliased append");
    return 0;
}
