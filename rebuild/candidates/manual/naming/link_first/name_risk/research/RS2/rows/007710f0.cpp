// CTCDegradableBase::GetInterfaceType() const -- the component's interface type: 103 (0x67)
// Leaf: ?GetInterfaceType@CTCDegradableBase@@UBE?AW4ETCInterfaceType@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007710F0, 6 bytes (`mov eax,67h; ret`).
// Identity (sweep3 GetInterfaceType family; was "CTCDegradableBase::vfunc_21"): slot 21 of the CTCDegradableBase vtable 0x0126A6A4, directly before
//   GetClassTypeName (slot 22, named in 327 TC vtables): CTCBase declares GetInterfaceType then GetClassTypeName (Ego_r
//   0x007B0610 / 0x007B0620 for CTCAssassinRush); every one of the 244 slot-21 bodies returns a per-class constant
//   (CTCBoss = 0xAD agrees with the landed HasTC(0xad) / GetTC<CTCBoss>(0xad) callers). CTCDegradableBase is not in the Ego_r/FableWin name sets (a class without a PDB symbol here), so the name rests on the slot and the body alone.
// The ETCInterfaceType enumerator names are not in the name sets, so the value is written as a cast.
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class C3DVector; class CThing; enum ETCInterfaceType;
enum ETCInterfaceType { };

class CTCDegradableBase : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual void OnHitByMelee(const C3DVector &, const C3DVector &, CThing &);
    virtual void OnHitByShot(const C3DVector &, const C3DVector &, CThing &);
    virtual void OnHit(const C3DVector &, const C3DVector &);
protected:
    virtual void OnCreate();
    virtual void OnInitialActivate();

public:
    
};
ETCInterfaceType CTCDegradableBase::GetInterfaceType() const
{
    return (ETCInterfaceType)0x67;
}
