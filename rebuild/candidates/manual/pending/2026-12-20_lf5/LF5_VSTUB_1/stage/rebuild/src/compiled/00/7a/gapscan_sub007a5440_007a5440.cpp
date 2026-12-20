// CTCForcePushPower::OnKill() -- the force-push component does nothing extra when killed: empty
// Leaf: ?OnKill@CTCForcePushPower@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007A5440: `ret` (slot 14 of the RTTI vftable of CTCForcePushPower 0x0126C9BC, the CTCBase OnKill slot).
// Name evidence: Ego_r.pdb 0x007AA500 + FableWin.pdb 0x026BF050 ?OnKill@CTCForcePushPower@@UAEXXZ; retail symbol map tier P1 (vt, cdx).
//   Was the shared made-up stand-in `?Hook@T@@QAEXXZ` (31 definers: group-1 collision).
// Class: no shared header for CTCForcePushPower (RTTI base CTCBase): a local declaration over engine/CTCBase.h, as the landed 0x00771820.
#define FABLE_RETAIL_CTCBASE
#include "engine/ETCInterfaceType.h"
#include "engine/CTCBase.h"
class CTCForcePushPower : public CTCBase {
public:
    virtual void OnKill();
};

void CTCForcePushPower::OnKill()
{
}
