#ifndef FABLE_ENGINE_CCREATUREACTION_WASPQUEENDEATH_H
#define FABLE_ENGINE_CCREATUREACTION_WASPQUEENDEATH_H
// CCreatureAction_WaspQueenDeath (account C, 2026-12-25): the whole class for the rows that define its functions or emit its table.
// Table 0x012629BC, 81 slots: slot 0 the deleting destructor, FinishAction 4, Clone 11 and Initialise 12; the other slots are the base's.
// Names and order: FableWin.pdb class record; the names also in Ego_r.pdb. RTTI: CCreatureAction_WaspQueenDeath : CCombatActionBase. Layout: PEmitter of Ego_r.pdb behind the base (0x114).
#ifndef FABLE_RETAIL_VT_CCOMBATACTIONBASE
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE                                 // the base with its whole list of virtual functions
#endif
#include "engine/CCombatActionBase.h"
#include "engine/CIntelligentPointer.h"
class CThing;
class CCreatureAction_WaspQueenDeath : public CCombatActionBase {
public:
#ifdef FABLE_RETAIL_CCREATUREACTION_WASPQUEENDEATH_INLINE_CTOR
    CCreatureAction_WaspQueenDeath() : CCombatActionBase(250) { }
#else
    CCreatureAction_WaspQueenDeath();
#endif
#ifdef FABLE_RETAIL_CCREATUREACTION_WASPQUEENDEATH_COPY_CTOR
    CCreatureAction_WaspQueenDeath(const CCreatureAction_WaspQueenDeath& other);    // 0x006F8560
#endif
    virtual CCreatureActionBase* Clone() const;    // slot 11, 0x006F8530
    virtual void FinishAction();    // slot 4, 0x008C52C0
    virtual void Initialise();    // slot 12, 0x008C4CB0
    CIntelligentPointer<CThing> PEmitter;    // +0x114
};
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_WaspQueenDeath) == 0x11c);
#endif
