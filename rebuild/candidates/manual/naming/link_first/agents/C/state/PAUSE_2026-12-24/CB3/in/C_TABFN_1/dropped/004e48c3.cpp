// CTCContainer::GetInterfaceType() const -- the component's interface type, 60
// Leaf: ?GetInterfaceType@CTCContainer@@UBE?AW4ETCInterfaceType@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E48C3, 4 bytes, thiscall; slot 21 of the class tables of CTCContainer 0x012693AC, CTCSearchableContainer 0x012431F4, CTCContainerRewardHero 0x01269424 and CTCChest 0x0126957C.
// Name: FableWin.pdb; Ego_r.pdb has the class and the function too, its body folded with an equal one. Was named after CTCSearchableContainer, which has no function of this name in the PDBs.
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CPersistContext;
#pragma optimize("s", on)                                    // the TU is size-optimised (push/pop for the constant), as landed
#include "engine/ETCInterfaceType.h"

class CTCContainer : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual bool IsComponentSerialisable() const;
protected:
    virtual void OnSerialise(CPersistContext &, bool);
};
ETCInterfaceType CTCContainer::GetInterfaceType() const
{
    return TCI_CONTAINER;
}
