// Leaf: ?Alloc@CTCCameraCollision@@SIPAVCTCBase@@AAVCThing@@@Z
// public: static class CTCBase * __fastcall CTCCameraCollision::Alloc(class CThing &)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D6209.
#pragma optimize("s", on)
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CTCCameraCollision : public CTCBase { public:
    CTCCameraCollision(CThing& owner);
    static CTCBase* __fastcall Alloc(CThing& owner);
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
private:
    unsigned char Members[0x10 - 0xC];              // the class\'s own members (not modelled)
};
CTCBase* __fastcall CTCCameraCollision::Alloc(CThing& owner)
{
    return new CTCCameraCollision(owner);
}
