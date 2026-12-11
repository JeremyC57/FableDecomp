#ifndef FABLE_TEST_LINK_SUBJECT
#include "006a7570.cpp"
#else
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_NCREATUREAI_WILLING_TO_ATTACK
#include "engine/CThingCreatureBase.h"
#include "engine/CThingFilter_IsAICreatureWillingToAttack.h"
#include "engine/NCreatureAI.h"

#endif
#include <assert.h>
#include <stdio.h>
static unsigned long actorWords[2], otherWords[2];
static bool result;
static const CThingAICreature* expectedOwner;
static const CThing* expectedTarget;
static unsigned calls;
CThingFilter_IsAICreatureWillingToAttack::CThingFilter_IsAICreatureWillingToAttack(const CThingAICreature& creature)
    : SourceCreature(creature) {}
bool __fastcall NCreatureAI::IsWillingToAttackTarget(const CThingAICreature* creature,const CThing* thing) {
    ++calls;
    assert(creature == expectedOwner && thing == expectedTarget);
    return result;
}
int main() {
    for(unsigned owner=0;owner<2;++owner) for(unsigned target=0;target<2;++target) {
        expectedOwner=reinterpret_cast<const CThingAICreature*>(actorWords+owner);
        const CThingCreatureBase* selected=reinterpret_cast<CThingCreatureBase*>(otherWords+target);
        expectedTarget=selected;
        CThingFilter_IsAICreatureWillingToAttack filter(*expectedOwner);
        result=false; assert(!filter(*selected));
        result=true; assert(filter(*selected));
    }
    assert(calls==8);
    puts("006a7570_TEST PASS");
}
