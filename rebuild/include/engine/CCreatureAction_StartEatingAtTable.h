#ifndef FABLE_ENGINE_CCREATUREACTION_STARTEATINGATTABLE_H
#define FABLE_ENGINE_CCREATUREACTION_STARTEATINGATTABLE_H
// CCreatureAction_StartEatingAtTable and CCreatureAction_StopEatingAtTable (account C, 2026-12-25): the two table actions of CAIStateGroup_EatAtTable::Eat.
// Table 0x01296C9C, 70 slots: slot 0 the deleting destructor and Clone 11; the other slots are the base's.
// Names and order: FableWin.pdb class record; Clone also in Ego_r.pdb. RTTI: CCreatureAction_StartEatingAtTable : CCreatureAction_PickUpThingAtTable. Layout: no member of its own (Ego_r.pdb).
#include "engine/CCreatureAction_Tankard.h"    // the base class
class CThing;
class CThingCreatureBase;
class CCreatureAction_StartEatingAtTable : public CCreatureAction_PickUpThingAtTable {
public:
#ifdef FABLE_RETAIL_CCREATUREACTION_STARTEATINGATTABLE_INLINE_CTOR
    // Off by default. FableWin.pdb ??0CCreatureAction_StartEatingAtTable@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z; expanded in place in 0x0096C9A0.
    CCreatureAction_StartEatingAtTable(CThingCreatureBase& creature, CThing& food)
        : CCreatureAction_PickUpThingAtTable(creature, food, "ST_SAT_EATING_INTO", NCreatureMode::MODE_EATING_AT_TABLE) { }
#endif
    virtual CCreatureActionBase* Clone() const;    // slot 11, 0x0096D4D0
};
class CCreatureAction_StopEatingAtTable : public CCreatureAction_PutDownThingAtTable {
public:
    CCreatureAction_StopEatingAtTable(CThingCreatureBase& creature);    // 0x0096C820
    virtual CCreatureActionBase* Clone() const;
};
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_StartEatingAtTable) == 0xb4);
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_StopEatingAtTable) == 0xac);
#endif
