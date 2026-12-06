#ifndef FABLE_ENGINE_CAISTATEGROUP_SETUPWARES_H
#define FABLE_ENGINE_CAISTATEGROUP_SETUPWARES_H
// Original complete Ego_r/FableWin records: empty derived class, native size0x14.
#include "engine/CAIStateGroupBase.h"
class CAIStateGroup_SetupWares : public CAIStateGroupBase {
public:
#ifndef FABLE_RETAIL_CAISTATEGROUP_SETUPWARES_R1_IMPLICIT_CTOR   // agent BEH7 (row 0x00901C53 Alloc), R1: Ego_r + FableWin mark this ctor compiler-generated; the macro drops it
    CAIStateGroup_SetupWares();
#endif
    virtual bool IsRunnable();
    virtual void Update();
    virtual bool InitCreaturePosition();
    static CAIStateGroupBase* FABLE_FASTCALL Alloc();
    static CCharString FABLE_FASTCALL GetName();
};
FABLE_STATIC_ASSERT_AT(14, sizeof(CAIStateGroup_SetupWares)==0x14);
#endif
