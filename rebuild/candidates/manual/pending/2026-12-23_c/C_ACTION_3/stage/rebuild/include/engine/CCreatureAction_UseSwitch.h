#ifndef FABLE_ENGINE_CCREATUREACTION_USESWITCH_H
#define FABLE_ENGINE_CCREATUREACTION_USESWITCH_H
// CCreatureAction_UseSwitch (account C, 2026-12-25): the whole class for the rows that define its functions or emit its table.
// Table 0x01271604, 70 slots: slot 0 the deleting destructor, PerformAction 3 and Clone 11; the other slots are the base's.
// Names and order: FableWin.pdb and Ego_r.pdb class records (CCreatureAction_UseSwitch : CCreatureActionBase). Layout: the base is 0xA8 bytes in Fable.exe (0xB4 in Ego_r.pdb).
#include "engine/CCreatureActionBase.h"
#include "engine/CIntelligentPointer.h"
class CThing; class CThingCreatureBase; class CThingObject;
class CCreatureAction_UseSwitch : public CCreatureActionBase {
public:
    CCreatureAction_UseSwitch(CThingCreatureBase& owner, CThing& switchThing);   // 0x007EE010
    virtual void PerformAction();    // slot 3
    virtual CCreatureActionBase* Clone() const;    // slot 11
#ifdef FABLE_RETAIL_CCREATUREACTION_USESWITCH_COPY_CTOR
    CCreatureAction_UseSwitch(const CCreatureAction_UseSwitch& other);                      // 0x007EE160
#endif
private:
    CIntelligentPointer<CThing> PSwitch;    // +0xa8
};
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_UseSwitch) == 0xb0);
#endif
