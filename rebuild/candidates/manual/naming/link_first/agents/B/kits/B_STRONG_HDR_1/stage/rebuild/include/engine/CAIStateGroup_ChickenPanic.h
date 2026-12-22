#ifndef FABLE_ENGINE_CAISTATEGROUP_CHICKENPANIC_H
#define FABLE_ENGINE_CAISTATEGROUP_CHICKENPANIC_H
// CAIStateGroup_ChickenPanic : CAIStateGroupBase (Ego_r.pdb: 20 bytes, no own members). Names: Ego_r.pdb / FableWin.pdb
// ?IsRunnable@CAIStateGroup_ChickenPanic@@UAE_NXZ (slot 11, 0x00911C20) and ?Update@CAIStateGroup_ChickenPanic@@UAEXXZ (slot 12, 0x00911D90).
// Declarations only. Needs FABLE_RETAIL_CAISTATEGROUPBASE and FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS.
#include "engine/CAIStateGroupBase.h"
class CAIStateGroup_ChickenPanic : public CAIStateGroupBase {
public:
    virtual bool IsRunnable();                                           // 0x00911C20
    virtual void Update();                                               // 0x00911D90
};
FABLE_STATIC_ASSERT(sizeof(CAIStateGroup_ChickenPanic) == 0x14);
#endif
