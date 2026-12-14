#ifndef FABLE_ENGINE_CVILLAGETASKBASE_H
#define FABLE_ENGINE_CVILLAGETASKBASE_H
#include "engine/CBaseObject.h"
class CThing;
// Both raw donors: EVillageTaskType, records 1c28d / 1ceb9.
enum EVillageTaskType { VILLAGE_TASK_TORCH, VILLAGE_TASK_PATROL, VILLAGE_TASK_PICK_CROPS, VILLAGE_TASK_SECURITY_SWEEP, VILLAGE_TASK_HORN, VILLAGE_TASK_CARRY_CRATES };
// Both raw donors: CVillageTaskBase, size 8, CBaseObject primary base.
class CVillageTaskBase : public CBaseObject {
public:
    virtual ~CVillageTaskBase();
    virtual EVillageTaskType GetTaskType() const = 0;
    virtual bool IsValid() const = 0;
    virtual bool IsTaskAvailable() const = 0;
    virtual bool IsThingInvolvedWithTask(const CThing&) const = 0;
    virtual void RemoveThingFromTask(const CThing&, bool&) = 0;
    virtual bool IsCreatureAssignedToTask(const CThing&) const = 0;
    virtual void AssignCreatureToTask(const CThing&) = 0;
    CVillageTaskBase();
    CVillageTaskBase(const CVillageTaskBase&);
    CVillageTaskBase& operator=(const CVillageTaskBase&);
};
FABLE_STATIC_ASSERT(sizeof(CVillageTaskBase)==8);
#ifdef FABLE_RETAIL_CARRY_CRATE_CTOR_PASS33
// Retail 0065ef94 calls CBaseObject directly. The base constructor also has a standalone copy at 00658301.
inline CVillageTaskBase::CVillageTaskBase() {}
inline CVillageTaskBase::~CVillageTaskBase() {}
#endif
#endif
