// CTCSmashableBase::GetInterfaceType() const -- the component's interface type: 78 (0x4E)
// Leaf: ?GetInterfaceType@CTCSmashableBase@@UBE?AW4ETCInterfaceType@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DB03C, 4 bytes (`push 4Eh; pop eax; ret`).
// Identity (sweep3 GetInterfaceType family; was "CTCSmashableBase::vfunc_21"): slot 21 of the CTCSmashableBase vtable 0x0124017C, directly before
//   GetClassTypeName (slot 22, named in 327 TC vtables): CTCBase declares GetInterfaceType then GetClassTypeName (Ego_r
//   0x007B0610 / 0x007B0620 for CTCAssassinRush); every one of the 244 slot-21 bodies returns a per-class constant
//   (CTCBoss = 0xAD agrees with the landed HasTC(0xad) / GetTC<CTCBoss>(0xad) callers). CTCSmashableBase is not in the Ego_r/FableWin name sets (a class without a PDB symbol here), so the name rests on the slot and the body alone.
// The ETCInterfaceType enumerator names are not in the name sets, so the value is written as a cast.
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
enum ETCInterfaceType;
#pragma optimize("s", on)                                    // the TU is size-optimised (push/pop for the constant), as landed
enum ETCInterfaceType { };

class CTCSmashableBase : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual void OnDie();
protected:
    virtual void OnCreate();
    virtual void OnInitialActivate();
    virtual void Smash();

public:
    
};
ETCInterfaceType CTCSmashableBase::GetInterfaceType() const
{
    return (ETCInterfaceType)0x4E;
}
