// Leaf: ?Alloc@CTCGraphicAppearanceStaticMeshFadeOutOnProximity@NGraphicAppearance@@SIPAVCTCBase@@AAVCThing@@@Z
// public: static class CTCBase * __fastcall NGraphicAppearance::CTCGraphicAppearanceStaticMeshFadeOutOnProximity::Alloc(class CThing &)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D4458.
#pragma optimize("s", on)
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
namespace NGraphicAppearance {
class CTCGraphicAppearanceStaticMeshFadeOutOnProximity : public CTCBase { public:
    CTCGraphicAppearanceStaticMeshFadeOutOnProximity(CThing& owner);
    static CTCBase* __fastcall Alloc(CThing& owner);
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
private:
    unsigned char Members[0x14 - 0xC];              // the class\'s own members (not modelled)
};
}
CTCBase* __fastcall NGraphicAppearance::CTCGraphicAppearanceStaticMeshFadeOutOnProximity::Alloc(CThing& owner)
{
    return new CTCGraphicAppearanceStaticMeshFadeOutOnProximity(owner);
}
