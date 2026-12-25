#ifndef FABLE_ENGINE_CCREATUREACTION_SHOWTROPHY_H
#define FABLE_ENGINE_CCREATUREACTION_SHOWTROPHY_H
#ifdef FABLE_RETAIL_CCREATUREACTION_SHOWTROPHY_USE
#include "engine/CCreatureActionBase.h"
#include "engine/CIntelligentPointer.h"
class CThing;
class CThingCreatureBase;
// Ego_d 0x24827 gives the base and four members. At retail 0x006DDFD4 the
// caller allocates 0xC0 bytes, with a 0xA8 retail action base.
#ifdef FABLE_RETAIL_VT_CCREATUREACTION_SHOWTROPHY
class CCreatureActionBase;
#endif
class CCreatureAction_ShowTrophy : public CCreatureActionBase {
#ifdef FABLE_RETAIL_VT_CCREATUREACTION_SHOWTROPHY
// Off by default. Every virtual function of the class, in the order of the FableWin.pdb class record. Declarations only.
public:
    virtual void Initialise();
    virtual void PerformAction();
    virtual void FinishAction();
    virtual CCreatureActionBase *Clone() const;
#endif
public:
    CCreatureAction_ShowTrophy(CThingCreatureBase&, CThing&, const CCharString&, long);
#ifdef FABLE_RETAIL_CCREATUREACTION_SHOWTROPHY_COPY_CTOR
    CCreatureAction_ShowTrophy(const CCreatureAction_ShowTrophy& other);    // 0x006DFB90 (account C, 2026-12-25; off by default)
#endif
#ifndef FABLE_RETAIL_SHOWTROPHY_IMPLICIT_DTOR_PASS33
    virtual ~CCreatureAction_ShowTrophy();
#endif
#ifndef FABLE_RETAIL_VT_CCREATUREACTION_SHOWTROPHY
    virtual void Initialise();
#endif
#ifndef FABLE_RETAIL_VT_CCREATUREACTION_SHOWTROPHY
    virtual void PerformAction();
#endif
#ifndef FABLE_RETAIL_VT_CCREATUREACTION_SHOWTROPHY
    virtual void FinishAction();
#endif
#ifndef FABLE_RETAIL_VT_CCREATUREACTION_SHOWTROPHY
    virtual CCreatureActionBase* Clone() const;
#endif
private:
    CIntelligentPointer<CThing> PTrophyBeingShown;
    unsigned long ShowingTrophyDeedHandle;
    bool PostedDeed;
    CIntelligentPointer<CThing> PEmitter;
};
FABLE_STATIC_ASSERT_AT(24, sizeof(CCreatureAction_ShowTrophy) == 0xc0);
#endif
#endif
