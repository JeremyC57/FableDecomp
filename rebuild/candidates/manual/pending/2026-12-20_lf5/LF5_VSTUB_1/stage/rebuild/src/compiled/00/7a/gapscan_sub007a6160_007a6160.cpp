// CTCForcePushPower::HasFrameUpdate() const -- true: the force-push component is updated every frame
// Leaf: ?HasFrameUpdate@CTCForcePushPower@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007A6160: `mov al,1 ; ret` (slot 8 of the RTTI vftable of CTCForcePushPower 0x0126C9BC, the CTCBase
//   HasFrameUpdate slot).
// Name evidence: FableWin.pdb 0x026BEF80 (one PDB) ?HasFrameUpdate@CTCForcePushPower@@UBE_NXZ; retail symbol map tier P1 (vt, cdx).
//   Was the shared made-up stand-in `?Get@T@@QAE_NXZ` (42 definers: group-1 collision).
// Class: no shared header for CTCForcePushPower (RTTI base CTCBase): a local declaration over engine/CTCBase.h, as the landed 0x00771820.
#define FABLE_RETAIL_CTCBASE
#include "engine/ETCInterfaceType.h"
#include "engine/CTCBase.h"
class CTCForcePushPower : public CTCBase {
public:
    virtual bool HasFrameUpdate() const;
};

bool CTCForcePushPower::HasFrameUpdate() const
{
    return true;
}
