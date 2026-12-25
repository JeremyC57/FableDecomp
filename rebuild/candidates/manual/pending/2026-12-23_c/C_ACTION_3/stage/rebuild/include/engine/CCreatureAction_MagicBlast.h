#ifndef FABLE_ENGINE_CCREATUREACTION_MAGICBLAST_H
#define FABLE_ENGINE_CCREATUREACTION_MAGICBLAST_H
// CCreatureAction_MagicBlast (account C, 2026-12-25): the whole class for the rows that define its functions or emit its table.
// Table 0x0129935C, 70 slots: slot 0 the deleting destructor, PerformAction 3 and Clone 11; the other slots are the base's.
// Names and order: FableWin.pdb and Ego_r.pdb class records (CCreatureAction_MagicBlast : CCreatureActionBase). Layout: the base is 0xA8 bytes in Fable.exe (0xB4 in Ego_r.pdb).
#include "engine/CCreatureActionBase.h"
#include "engine/CIntelligentPointer.h"
class CThing; class CThingCreatureBase; class CThingObject;
class CCreatureAction_MagicBlast : public CCreatureActionBase {
public:
    CCreatureAction_MagicBlast(CThingCreatureBase& owner, const CThingCreatureBase& enemy);   // 0x00982150
    virtual void PerformAction();    // slot 3
    virtual CCreatureActionBase* Clone() const;    // slot 11
#ifdef FABLE_RETAIL_CCREATUREACTION_MAGICBLAST_COPY_CTOR
    CCreatureAction_MagicBlast(const CCreatureAction_MagicBlast& other);                      // 0x009826D0
#endif
private:
    CIntelligentPointer<const CThingCreatureBase> PEnemy;    // +0xa8
};
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_MagicBlast) == 0xb0);
#endif
