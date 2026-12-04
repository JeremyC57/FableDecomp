#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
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
        vec.insertCopies(0,aa,1,true);
        CHECK(vec.used()==1 && vec.allocated()==1 && alive==4);
        vec.insertCopies(1,cc,2,true);
        CHECK(vec.used()==3 && vec.allocated()==3 && alive==6);
        vec.insertCopies(1,bb,2,false);
        CHECK(vec.used()==5 && vec.allocated()==6 && alive==8);
        const float expectedX[] = {1,4,4,7,7};
        const void* expectedP[] = {&tokenA,&tokenB,&tokenB,&tokenC,&tokenC};
        for (unsigned int i=0;i<5;++i) {
            CHECK(vec.at(i).Position.X==expectedX[i]);
            CHECK(vec.at(i).Position.Y==expectedX[i]+1);
            CHECK(vec.at(i).Position.Z==expectedX[i]+2);
            CHECK(vec.at(i).Effect.GetPItem()==expectedP[i]);
        }
        vec.insertCopies(0,vec.at(4),1,false);
        CHECK(vec.used()==6 && vec.allocated()==10 && alive==9);
        CHECK(vec.at(0).Effect.GetPItem()==reinterpret_cast<CBaseObject*>(&tokenC));
        CHECK(vec.at(1).Position.X==1 && vec.at(5).Position.X==7);
        CHECK(stores>12);
    }
    CHECK(alive==0);
    return static_cast<ETCInterfaceType>(0);
}
int main()
{
    CTCUnholyPower::StatGetInterfaceType();
    if (failures) return 1;
    puts("007981b0_TEST PASS original vector growth, middle and end insertion, self-alias, pointer lifetime and record order");
    return 0;
}
