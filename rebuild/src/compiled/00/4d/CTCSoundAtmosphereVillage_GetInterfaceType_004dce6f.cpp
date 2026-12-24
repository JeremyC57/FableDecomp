// CTCSoundAtmosphere::GetInterfaceType() const -- the component's interface type, 244
// Leaf: ?GetInterfaceType@CTCSoundAtmosphere@@UBE?AW4ETCInterfaceType@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DCE6F, 6 bytes, thiscall; slot 21 of the class tables of CTCSoundAtmosphere 0x01271DFC and CTCSoundAtmosphereVillage 0x0124111C.
// Name: Ego_r.pdb and FableWin.pdb. Was named after CTCSoundAtmosphereVillage, which has no function of this name in the PDBs.
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CCharString;
#include "engine/ETCInterfaceType.h"

class CTCSoundAtmosphere : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual void OnInitialActivate();
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual float GetGain(const CCharString &) = 0;
};
ETCInterfaceType CTCSoundAtmosphere::GetInterfaceType() const
{
    return TCI_SOUND_ATMOSPHERE;
}
