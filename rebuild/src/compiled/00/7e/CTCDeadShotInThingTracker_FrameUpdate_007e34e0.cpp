// CTCDeadShotInThingTracker::FrameUpdate() -- kill the stuck shot once the thing it is stuck in is gone, dead or moving
// Leaf: FrameUpdate
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007E34E0, length 70 bytes.
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (x3); CThing::Kill(bool) @ 0x004C9B80.
// CTCDeadShotInThingTracker vtable 0x0127040C slot 9 (rtti-vtables.tsv; chunk label
// "CTCDeadShotInThingTracker::vfunc_9"); slot 9 of the CTCBase-derived vtables is FrameUpdate (93 classes).
// PDB CTCDeadShotInThingTracker: PThingStuckIn +0x0c, HasThingStuckIn +0x14. Retail CThing (PDB - 0x10 from the
// component map on): the Dead bit at +0x91 bit 0 (PDB +0xa1), PhysicsTC at +0x60 (PDB +0x70).
// engine/CTCPhysicsBase.h: the +0x3c bitfield group (the header names it after OldMoving) -- bit 0 is Moving.
// Shape: the flag is loaded into al and tested; the item is fetched three times through the out-of-line
// GetPItem (null, the dead bit, then the physics component's Moving bit); the three-way `||` shares the
// Kill(true) tail and the false exits land on the two pops.
#include "engine/CTCPhysicsBase.h"

#include "engine/CThing.h"

class CBaseObject;
class CBaseObjectPointer;
class CBaseIntelligentPointer {                       // vtable 0x0129C95C (Ego_r: vptr + PData, 8 bytes)
public:
    CBaseIntelligentPointer();                           // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                  // 0x00A01C10
    CBaseObject* GetPItem() const;                       // 0x00A01B50
    void SetPItem(CBaseObject* item);                    // 0x00A01B90
private:
    CBaseObjectPointer* PData;                           // +0x04
};
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer {
public:
    T* GetPItem() const { return (T*)CBaseIntelligentPointer::GetPItem(); }
    void SetPItem(T* item) { CBaseIntelligentPointer::SetPItem((CBaseObject*)item); }
};

// NF484 class port (2026-11-28, route B-nobase / R483-1): the base is the shared CTCBase (its engine header under the landed
// define block below, copied from the landed includer 00/75/CTCCameraPointDefinitionBase_CTCCameraPointDefinitionBase_0075c180.cpp). CTCDeadShotInThingTracker stays the row's local retail-offset model, now derived
// from it; the fields it modelled for the base's bytes (+0 .. sizeof(base)) are dropped, so its override is virtual (the
// Ego_r / FableWin U spelling of the self).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"

class CTCDeadShotInThingTracker : public CTCBase  { public:
    CIntelligentPointer<CThing> PThingStuckIn;                  // +0x0c CIntelligentPointer<const CThing>
    bool                    HasThingStuckIn;                // +0x14
    void FrameUpdate();
};

void CTCDeadShotInThingTracker::FrameUpdate()
{
    if (HasThingStuckIn) {
        if (PThingStuckIn.GetPItem() == 0
            || PThingStuckIn.GetPItem()->IsDead()
            || (PThingStuckIn.GetPItem()->GetPhysicsTC()->OldMoving[0] & 1) != 0)
            ParentThing->Kill(true);
    }
}