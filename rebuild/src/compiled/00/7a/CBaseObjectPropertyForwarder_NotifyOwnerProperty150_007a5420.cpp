// Leaf: ?CancelMove@CTCForcePushPower@@QAEXXZ
// Retail 0x007A5420. Manifest/BSim labels this row `_Dest_val<...>`; the body is a
// property-change notification forwarded to the owner object held at +4.
// 0x004C9840 is CBaseObject::OnPropertyChanged.
// Naming (NF481 gen): 0x004C9840 ?RemoveTC@CThing@@QAEXW4ETCInterfaceType@@@Z (was ?OnPropertyChanged@CBaseObject@@QAEXH@Z, MEMBER)
#include "engine/ETCInterfaceType.h"
class CThing { public: void RemoveTC(ETCInterfaceType); };  // NF481: PDB declaration (bodiless, r3)
class CBaseObject { public:
    void OnPropertyChanged(int propertyId);
};

struct CTCForcePushPower {
    void* m_pUnknown0;
    CBaseObject* m_pOwner;
    void CancelMove();
};

void CTCForcePushPower::CancelMove() {
    reinterpret_cast<CThing*>(m_pOwner)->RemoveTC((ETCInterfaceType)(150));
}