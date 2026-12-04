#ifndef FABLE_ENGINE_CCREATUREACTION_GIVEITEMTOTHING_H
#define FABLE_ENGINE_CCREATUREACTION_GIVEITEMTOTHING_H
#ifdef FABLE_RETAIL_GIVE_ITEM_ACTION_PASS26
#include "engine/CCreatureActionBase.h"
#ifdef FABLE_RETAIL_CREATURE_ACTION_COPY_LIFETIME
#include "engine/CCreatureActionBase.h"
#include "engine/CIntelligentPointer.h"
class CThing;
#endif
class CCreatureAction_GiveItemToThing : public CCreatureActionBase {
public:
#ifdef FABLE_TEST_CREATURE_ACTION_LIFETIME
    CCreatureAction_GiveItemToThing();
    friend struct CreatureActionLifetimeFixture;
#endif
#ifdef FABLE_RETAIL_CREATURE_ACTION_COPY_LIFETIME
    CCreatureAction_GiveItemToThing(const CCreatureAction_GiveItemToThing& other);
    virtual CCreatureActionBase * Clone() const;
    virtual void Initialise();
#endif
    virtual void PerformAction();
private:
    CIntelligentPointer<CThing> PReceivingThing;
    CIntelligentPointer<CThing> PItemBeingGiven;
};
#endif
#endif
