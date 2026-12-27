#ifndef FABLE_ENGINE_CCREATUREACTION_DRAGONFIREBLASTLEFT_H
#define FABLE_ENGINE_CCREATUREACTION_DRAGONFIREBLASTLEFT_H
#ifdef FABLE_RETAIL_JACKDRAGON_HOVER_PASS27
#include "engine/CCreatureAction_DragonFireBlastBase.h"
class CCreatureAction_DragonFireBlastLeft : public CCreatureAction_DragonFireBlastBase {
public:
    CCreatureAction_DragonFireBlastLeft(CThingCreatureBase& creature,CThing& target);
    virtual CCreatureActionBase* Clone() const;
#ifdef FABLE_RETAIL_VT_CCREATUREACTION_DRAGONFIREBLASTLEFT
    // Opt-in (account C, 2026-12-25), off by default: the class's second virtual function (three PDBs); slot 12 of its table 0x0129422C. Declaration only.
    virtual void Initialise();                               // 0x008F2D40
#endif
};
#endif
#endif
