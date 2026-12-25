#ifndef FABLE_ENGINE_CTCPHYSICSLIGHT_H
#define FABLE_ENGINE_CTCPHYSICSLIGHT_H
// CTCPhysicsLight: base and virtual functions of the class records in Ego_r.pdb and FableWin.pdb, class table 0x01265DFC, 0x44 bytes. The destructor is the compiler's own.
#ifndef FABLE_RETAIL_CTCPHYSICSBASE
#error engine/CTCPhysicsLight.h needs the polymorphic base: define FABLE_RETAIL_CTCPHYSICSBASE before including it
#endif
#include "engine/CTCPhysicsBase.h"
class CTCPhysicsLight : public CTCPhysicsBase {
public:
    virtual CCharString GetClassTypeName() const;                       // slot 22, 0x00723420
    CTCPhysicsLight(CThing& thing);                                     // 0x00723400
    virtual void OnCreate();                                            // slot 4, 0x007232E0
    virtual void ResetPosition(const C3DVector&);                       // slot 31, 0x00723320
    virtual void SetPosition(const C3DVector&);                         // slot 30, 0x007233B0
    virtual void Move();                                                // slot 87, 0x00723360
    virtual void FillPhysicsDebugInfoForSelf(CPhysicsDebugInfo&) const; // slot 89, 0x00723350
    virtual bool IsAffectedByGravity() const;                           // slot 48, 0x00723440
protected:
    bool AffectedByGravity : 1;                                         // +0x40 bit 0
};
FABLE_STATIC_ASSERT(sizeof(CTCPhysicsLight) == 0x44);
#endif
