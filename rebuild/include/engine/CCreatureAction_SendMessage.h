#ifndef FABLE_ENGINE_CCREATUREACTION_SENDMESSAGE_H
#define FABLE_ENGINE_CCREATUREACTION_SENDMESSAGE_H
// CCreatureAction_SendMessage (account C, 2026-12-25): the whole class for the rows that define its functions or emit its table.
// Table 0x0129947C, 70 slots: slot 0 the deleting destructor; the own functions carry their slot below, the other slots are the base's.
// Names and order: FableWin.pdb and Ego_r.pdb class records. Members: Ego_r.pdb.
#include "engine/CCreatureActionBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CDefPointer.h"
#include "engine/C3DVector.h"
class CThing; class CThingCreatureBase;
class CCreatureAction_SendMessage : public CCreatureActionBase {
public:
#ifdef FABLE_RETAIL_CCREATUREACTION_SENDMESSAGE_CTOR_BODY   // opt-in (account C, 2026-12-25), off by default: the constructor 0x00982210 stands in the class body
    CCreatureAction_SendMessage(CThingCreatureBase& creature, const CDefPointer<const CMessageEventDef>& def, CThingCreatureBase* target, const C3DVector& pos, long extraData)
        : CCreatureActionBase(creature, -1.0f, 0.0f, GetRandomAnimFromName(creature, "STANDARD_IDLE"), CSoundPair(), 0, 0)
        , PDef(def), Pos(pos), PTarget(target), ExtraData(extraData) { }
#else
    CCreatureAction_SendMessage(CThingCreatureBase& creature, const CDefPointer<const CMessageEventDef>& def, CThingCreatureBase* target, const C3DVector& position, long extra_data);   // 0x00982210
#endif
    CCreatureAction_SendMessage(const CCreatureAction_SendMessage& other);   // 0x00982750
    virtual void PerformAction();    // slot 3
    virtual CCreatureActionBase* Clone() const;    // slot 11
private:
    CDefPointer<const CMessageEventDef> PDef;    // +0xA8
    C3DVector Pos;    // +0xAC
    CIntelligentPointer<CThingCreatureBase> PTarget;    // +0xB8
    long ExtraData;    // +0xC0
};
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_SendMessage) == 0xc4);
#endif
