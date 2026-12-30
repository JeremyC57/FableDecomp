#ifndef FABLE_ENGINE_CISTHINGINVOLVEDWITHTASK_H
#define FABLE_ENGINE_CISTHINGINVOLVEDWITHTASK_H
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CVillageTaskBase.h"
// Ego_r.pdb (type 0x38E51) and FableWin.pdb (type 0x3D0AE): size 4, member Thing `const CThing&`, constructor (const CThing&),
// operator()(const CCountedPointer<CVillageTaskBase>&) const.
class CIsThingInvolvedWithTask : public std::unary_function<CCountedPointer<CVillageTaskBase>, bool> {
    const CThing& Thing;
public:
    CIsThingInvolvedWithTask(const CThing& thing) : Thing(thing) { }
    // 0x0065EA75 expands it: the virtual call through slot 5 of the task with the stored thing.
    bool operator()(const CCountedPointer<CVillageTaskBase>& task) const { return task->IsThingInvolvedWithTask(Thing); }
};
FABLE_STATIC_ASSERT(sizeof(CIsThingInvolvedWithTask) == 4);
#endif
