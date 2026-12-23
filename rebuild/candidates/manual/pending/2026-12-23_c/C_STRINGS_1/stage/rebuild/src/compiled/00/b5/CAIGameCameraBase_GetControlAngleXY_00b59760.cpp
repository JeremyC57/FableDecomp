// Leaf: ?GetControlAngleXY@CAIGameCameraBase@@QAEXXZ
#include "rebuild_abi.h"
// CAIGameCameraBase::GetControlAngleXY @ 0x00b59760
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
class CAIGameCameraBase { public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual CCharString GetSub(); // slot 9 = 0x24
    void GetControlAngleXY();
};
void CAIGameCameraBase::GetControlAngleXY()
{
    GetSub();   // the returned string is destroyed at once
}
