#define FABLE_RETAIL_NCREATUREAI_WILLING_TO_ATTACK
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/NCreatureAI.h"
#include "engine/CThingFilter_IsAICreatureWillingToAttack.h"
#include <assert.h>
#include <stdio.h>
static unsigned long records[128][128];
static unsigned expectedSource,expectedThing;
static bool outcome;
static unsigned calls;

inline CThingFilter_IsAICreatureWillingToAttack::CThingFilter_IsAICreatureWillingToAttack(
    const CThingAICreature& source):SourceCreature(source){}
inline bool FABLE_FASTCALL NCreatureAI::IsWillingToAttackTarget(const CThingAICreature* source,const CThing* target){
    assert(source==reinterpret_cast<const CThingAICreature*>(records[expectedSource]));
    assert(target==reinterpret_cast<const CThing*>(records[expectedThing]));
    ++calls;
    return outcome;
}
template<class T> static void require(T callback){assert(callback!=0);}
int main(){
    require(&NCreatureAI::IsWillingToAttackTarget);
    for(unsigned n=0;n<8192;++n){
        expectedSource=n&63;
        expectedThing=(n>>6)&63;
        outcome=(n&4096)!=0;
        CThingFilter_IsAICreatureWillingToAttack filter(*reinterpret_cast<CThingAICreature*>(records[expectedSource]));
        assert(filter(*reinterpret_cast<CThingCreatureBase*>(records[expectedThing]))==outcome);
        assert(calls==n+1);
    }
    puts("8192 cases 006a7570_TEST PASS");return 0;
}
