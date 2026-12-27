#ifndef FABLE_ENGINE_CCREATUREACTION_SCREAMERDIE_H
#define FABLE_ENGINE_CCREATUREACTION_SCREAMERDIE_H
// CCreatureAction_ScreamerDie (account C, 2026-12-25): the whole class for the rows that define its functions or emit its table.
// Table 0x0127B374, 81 slots. Slot 0 the deleting destructor; the own functions carry their slot below, the other slots are the base's.
// Names and order: FableWin.pdb and Ego_r.pdb class records. Layout: CCombatActionBase is 0x114 bytes in Fable.exe (0x12C in Ego_r.pdb).
#include "engine/CCombatActionBase.h"
class CThing; class CThingCreatureBase; class CThingGameObject;
class CCreatureAction_ScreamerDie : public CCombatActionBase {
public:
    CCreatureAction_ScreamerDie();                                   // 0x008B9110
    virtual void FinishAction();    // slot 4
    virtual CCreatureActionBase* Clone() const;    // slot 11
    virtual void Initialise();    // slot 12
    virtual void FrameUpdate();    // slot 13
#ifdef FABLE_RETAIL_CCREATUREACTION_SCREAMERDIE_CONSTRUCTORS
    CCreatureAction_ScreamerDie(const CCreatureAction_ScreamerDie& other);   // 0x008B9240
#endif
private:
    CIntelligentPointer<CThing> PDieEffect;    // +0x114
};
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_ScreamerDie) == 0x11c);
#endif
