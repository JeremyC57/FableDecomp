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
#ifdef FABLE_RETAIL_CCREATUREACTION_GIVEITEMTOTHING_CTOR
    // Nested opt-in (agent BEH5, 2026-12-06; for DEF2's CWorld rows, BRIEF_BEH4 item 4): Ego_r.pdb + FableWin.pdb
    // ??0CCreatureAction_GiveItemToThing@@QAE@AAVCThingCreatureBase@@AAVCThing@@1@Z (public, out of line, landed 0x0062D9E0); without
    // _COPY_LIFETIME also the public virtual overrides Ego_r lists, ?Clone@CCreatureAction_GiveItemToThing@@UBEPAVCCreatureActionBase@@XZ
    // (0x0062EB20, vftable 0x0125919C slot 11) and ?Initialise@CCreatureAction_GiveItemToThing@@UAEXXZ (0x00842F70, slot 12), so the class
    // is not abstract. Ego_r marks the dtor, copy ctor and operator= compiler-generated: none declared. Declarations only, no layout change.
    CCreatureAction_GiveItemToThing(CThingCreatureBase& creature, CThing& receiving_thing, CThing& item);   // 0x0062D9E0
#ifndef FABLE_RETAIL_CREATURE_ACTION_COPY_LIFETIME
    virtual CCreatureActionBase * Clone() const;                                                            // 0x0062EB20
    virtual void Initialise();                                                                              // 0x00842F70
#endif
#endif
    virtual void PerformAction();
private:
    CIntelligentPointer<CThing> PReceivingThing;
    CIntelligentPointer<CThing> PItemBeingGiven;
};
#ifdef FABLE_RETAIL_CCREATUREACTION_GIVEITEMTOTHING_CTOR
FABLE_STATIC_ASSERT_AT(39, sizeof(CCreatureAction_GiveItemToThing) == 0xb8);   // retail Clone 0x0062EB20 `push 0B8h`
#endif
#endif
#endif
