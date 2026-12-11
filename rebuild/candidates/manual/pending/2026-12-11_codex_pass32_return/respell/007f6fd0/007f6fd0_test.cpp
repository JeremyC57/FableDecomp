#define TEST_ADDRESS "007f6fd0"
#define FABLE_RETAIL_TARGET_COMPARE_OPERATOR_PASS32
#define FABLE_RETAIL_TARGET_COMPARE_VALUE_PASS32
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE_SQRTF
#define FABLE_RETAIL_CTHINGCREATUREBASE_ISINMELEEASATTACKED
#define FABLE_RETAIL_CTCTARGETINGAI_ATTACK
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingCompare_BestCreatureToAttack.h"
#ifdef _MSC_VER
#pragma intrinsic(sqrt)
#endif
#include <assert.h>
#include <stdio.h>
#include <string.h>

static unsigned long actors[3][128];
static C3DVector positions[3] = {C3DVector(0,0,0), C3DVector(9,0,3), C3DVector(0,9,-8)};
static bool player[3], combat[3];
static CThingAICreature* ai(unsigned i) { return reinterpret_cast<CThingAICreature*>(actors[i]); }
static unsigned which(const void* p) {
    for (unsigned i=0; i<3; ++i) if (p==actors[i]) return i;
    assert(false); return 0;
}
class PlayerFlag {
public:
    bool Read() const { return player[which(this)]; }
};
const C3DVector& CThing::GetPos() const { return positions[which(this)]; }
bool CThingCreatureBase::IsInMeleeAsAttacked() const { return combat[which(this)]; }
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return reinterpret_cast<CBaseObject*>(PData); }

template<class T> static void checkPair(CThingCompare_BestCreatureToAttack& comparison, T* one, T* two,
                                        bool oneLive, bool twoLive, float valOne, float valTwo) {
    T* expected = 0;
    if(oneLive || twoLive) {
        if(!oneLive) expected=two;
        else if(!two || valOne>valTwo) expected=one;
        else expected=two;
    }
    assert(comparison(one,two)==expected);
}

int main() {
    static void* slots[78];
    bool (PlayerFlag::*query)() const = &PlayerFlag::Read;
    assert(sizeof(query)==sizeof(slots[77]));
    memcpy(&slots[77],&query,sizeof(query));
    for(unsigned i=0; i<3; ++i) actors[i][0] = reinterpret_cast<unsigned long>(slots);
    for(unsigned n=0; n<2048; ++n) {
        bool typed=(n&1)!=0;
        player[1]=(n&2)!=0;
        combat[1]=(n&4)!=0;
        bool isLast=(n&8)!=0, isCurrent=(n&16)!=0;
        bool onePresent=(n&32)!=0, twoPresent=(n&64)!=0;
        bool oneDead=(n&128)!=0, twoDead=(n&256)!=0;
        bool otherCurrent=(n&512)!=0, otherLast=(n&1024)!=0;
        CThingCreatureBase* last=isLast?ai(1):(otherLast?ai(2):0);
        CThingCreatureBase* current=isCurrent?ai(1):(otherCurrent?ai(2):0);
        actors[0][0xf8/4]=reinterpret_cast<unsigned long>(last);
        actors[1][0x6c/4]=typed?8:0;
        actors[2][0x6c/4]=8;
        reinterpret_cast<unsigned char*>(actors[1])[0x91]=oneDead?1:0;
        reinterpret_cast<unsigned char*>(actors[2])[0x91]=twoDead?1:0;
        CThingCompare_BestCreatureToAttack comparison(*ai(0),current,2,4,8,16);
        float expected[3]={0,0.25f,0.25f};
        for(unsigned j=1;j<3;++j) {
            if(player[j]) expected[j]*=2;
            if((actors[j][0x6c/4]&8) && !combat[j]) expected[j]*=4;
            if((actors[j][0x6c/4]&8) && last==ai(j)) expected[j]*=8;
            if(current==ai(j)) expected[j]*=16;
            assert(comparison.GetCompareValueForThing(*ai(j))==expected[j]);
            assert(comparison.GetCompareValueForThing(static_cast<CThingCreatureBase&>(*ai(j)))==expected[j]);
        }
        CThingAICreature* one=onePresent?ai(1):0;
        CThingAICreature* two=twoPresent?ai(2):0;
        checkPair(comparison,one,two,one&&!oneDead,two&&!twoDead,expected[1],expected[2]);
        checkPair<CThingCreatureBase>(comparison,one,two,one&&!oneDead,two&&!twoDead,expected[1],expected[2]);
    }
    puts(TEST_ADDRESS "_TEST PASS");
    return 0;
}
