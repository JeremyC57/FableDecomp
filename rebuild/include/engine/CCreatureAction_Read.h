#ifndef FABLE_ENGINE_CCREATUREACTION_READ_H
#define FABLE_ENGINE_CCREATUREACTION_READ_H
#include "engine/CCreatureActionBase.h"
#include "fable_string.h"
class CCreatureAction_Read : public CCreatureActionBase {
public:
    CCreatureAction_Read(CThingCreatureBase&, const CWideString&);
    virtual void PerformAction();
    virtual CCreatureActionBase* Clone() const;
private:
    CWideString TextTag;
};
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_Read) == 0xac);
#endif
