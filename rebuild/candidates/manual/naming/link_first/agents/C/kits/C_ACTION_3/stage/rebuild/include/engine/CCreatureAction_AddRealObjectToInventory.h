#ifndef FABLE_ENGINE_CCREATUREACTION_ADDREALOBJECTTOINVENTORY_H
#define FABLE_ENGINE_CCREATUREACTION_ADDREALOBJECTTOINVENTORY_H
// CCreatureAction_AddRealObjectToInventory (account C, 2026-12-25): the whole class for the rows that define its functions or emit its table.
// Table 0x01270D5C, 70 slots: slot 0 the deleting destructor, PerformAction 3 and Clone 11; the other slots are the base's.
// Names and order: FableWin.pdb and Ego_r.pdb class records (CCreatureAction_AddRealObjectToInventory : CCreatureActionBase). Layout: the base is 0xA8 bytes in Fable.exe (0xB4 in Ego_r.pdb).
#include "engine/CCreatureActionBase.h"
#include "engine/CIntelligentPointer.h"
class CThing; class CThingCreatureBase; class CThingObject;
class CCreatureAction_AddRealObjectToInventory : public CCreatureActionBase {
public:
    CCreatureAction_AddRealObjectToInventory(CThingCreatureBase& owner, CThingObject& receivedObject);   // 0x007EB2D0
    virtual void PerformAction();    // slot 3
    virtual CCreatureActionBase* Clone() const;    // slot 11
#ifdef FABLE_RETAIL_CCREATUREACTION_ADDREALOBJECTTOINVENTORY_COPY_CTOR
    CCreatureAction_AddRealObjectToInventory(const CCreatureAction_AddRealObjectToInventory& other);                      // 0x007EB420
#endif
private:
    CIntelligentPointer<CThingObject> PReceivedObject;    // +0xa8
};
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_AddRealObjectToInventory) == 0xb0);
#endif
