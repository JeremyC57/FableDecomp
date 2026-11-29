// CTCSwitchableNavigation::OnCreate() -- look up the navigation map index at the parent thing's position
// Leaf: OnCreate
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00787550, length 35 bytes; vtable 0x0123C02C (CTCSwitchableNavigation)
// slot 4, the CTCBase OnCreate slot (Ego_r ?OnCreate@CTCSwitchableNavigation@@UAEXXZ).
// Callees: the CTCBase getter @ 0x00686D30 (returns the game component's member at +0x28; the manifest's
// "CViewBase::GetDisplayEngine" is propagated, the object is named here by its use), CThing::GetPos() const
// @ 0x004C73D0 (returns &[+0x60]->+0x0c; manifest "CVertexBufferWin32::DoSizeof", propagated), and that object's
// virtual slot 16 (+0x40) taking the position and returning the map index.
// Layout: Ego_r.pdb CTCSwitchableNavigation (0x10 bytes): MapIndex +0x0c.
// Shape: the map owner is a named local fetched first (its vtable is loaded into ebx before the position call).
class C3DVector;

class CWorldMap { public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual long GetNavMapIndex(const C3DVector& position); // slot 16 (+0x40)
};

#include "engine/CThing.h"

// NF486 class port (2026-11-29, route B / R482-1): the base is the shared CTCBase (its engine header under the landed define
// block below, copied from the landed includer 00/75/CTCCameraPointDefinitionBase_CTCCameraPointDefinitionBase_0075c180.cpp), replacing this row's stand-in `CTCBase`; CTCSwitchableNavigation stays the row's local
// retail-offset model, now derived from it, so its override is virtual (the Ego_r / FableWin U spelling of the self).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"

class CTCSwitchableNavigation : public CTCBase { public:
    long    MapIndex;                                       // +0x0c
    void OnCreate();
};

void CTCSwitchableNavigation::OnCreate()
{
    CWorldMap* source = (&GetWorldMap());
    MapIndex = source->GetNavMapIndex(ParentThing->GetPos());
}