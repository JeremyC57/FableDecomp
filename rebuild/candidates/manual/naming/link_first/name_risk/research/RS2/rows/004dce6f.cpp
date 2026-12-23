// CTCSoundAtmosphere::GetInterfaceType() const -- the component's interface type: 244 (0xF4)
// Leaf: ?GetInterfaceType@CTCSoundAtmosphere@@UBE?AW4ETCInterfaceType@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DCE6F, 6 bytes (`mov eax,F4h; ret`).
// Identity (sweep3 GetInterfaceType family; was "CTCSoundAtmosphere::vfunc_21"): slot 21 of the CTCSoundAtmosphere vtable 0x0124111C, directly before
//   GetClassTypeName (slot 22, named in 327 TC vtables): CTCBase declares GetInterfaceType then GetClassTypeName (Ego_r
//   0x007B0610 / 0x007B0620 for CTCAssassinRush); every one of the 244 slot-21 bodies returns a per-class constant
//   (CTCBoss = 0xAD agrees with the landed HasTC(0xad) / GetTC<CTCBoss>(0xad) callers). CTCSoundAtmosphere is not in the Ego_r/FableWin name sets (a class without a PDB symbol here), so the name rests on the slot and the body alone.
// The ETCInterfaceType enumerator names are not in the name sets, so the value is written as a cast.
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CCharString; enum ETCInterfaceType;
enum ETCInterfaceType { };

class CTCSoundAtmosphere : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual void OnInitialActivate();
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual float GetGain(const CCharString &) = 0;

public:
    
};
ETCInterfaceType CTCSoundAtmosphere::GetInterfaceType() const
{
    return (ETCInterfaceType)0xF4;
}
