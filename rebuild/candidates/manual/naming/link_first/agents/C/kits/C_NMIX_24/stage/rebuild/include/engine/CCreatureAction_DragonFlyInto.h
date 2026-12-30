#ifndef FABLE_ENGINE_CCREATUREACTION_DRAGONFLYINTO_H
#define FABLE_ENGINE_CCREATUREACTION_DRAGONFLYINTO_H
// CCreatureAction_DragonFlyInto: functions, members and access from the class record of FableWin.pdb; its destructor and copy constructor are the compiler's own there, so none is declared.
// Offsets are those of Fable.exe (Initialise 0x008F4B00). The class stands behind a switch, as the other actions do: the including file sets it together with the
// switches of CCombatActionBase.h.
#ifdef FABLE_RETAIL_CCREATUREACTION_DRAGONFLYINTO_VIRTUAL_MODEL
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CCombatActionBase.h"
class CCreatureAction_DragonFlyInto : public CCombatActionBase {
public:
    CCreatureAction_DragonFlyInto(CThingCreatureBase& creature, std::vector<C3DVector>& movement_points, C3DVector& previous_point, float speed, CCountedPointer<CCreatureActionBase> end_action);
    CCreatureAction_DragonFlyInto(CThingCreatureBase& creature, std::vector<C3DVector>& movement_points, float speed, CCountedPointer<CCreatureActionBase> end_action);
    virtual CCreatureActionBase* Clone() const;
    virtual void Initialise();                                            // 0x008F4B00
    virtual bool IsUsingAnimationMovement() const;
private:
    C3DVector              Dest;                                          // +0x114
    C3DVector              StartPos;                                      // +0x120
    C3DVector              PreviousPoint;                                 // +0x12C
    std::vector<C3DVector> MovementPoints;                                // +0x138
    float                  Speed;                                         // +0x144
    bool                   UsePreviousPoint;                              // +0x148
    CCountedPointer<CCreatureActionBase> PEndAction;                      // +0x14C
};
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_DragonFlyInto) == 0x154);
#endif
#endif
