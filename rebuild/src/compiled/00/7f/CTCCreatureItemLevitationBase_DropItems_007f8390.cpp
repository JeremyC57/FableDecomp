// CTCCreatureItemLevitationBase::DropItems() -- hand every levitated item back to its physics, then empty the list
// Leaf: ?DropItems@CTCCreatureItemLevitationBase@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007F8390, 89 bytes. Slot 29 of the class tables 0x0124156C and 0x012415F4; both PDBs declare it virtual.
// Callees: CTCPhysicsBase virtual slot 38 (+0x98) of the item's physics component with `true`; free 0x00BFEA14 (the list nodes).
// Shape: the end is re-read after every virtual call; list::clear is inline; NumItems = 0 last.
#define FABLE_RETAIL_CTCBASE
#include "engine/CThing.h"
#include "engine/CTCCreatureItemLevitationBase.h"
class CTCPhysicsBase { public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37();
    virtual void SetPhysicsActive(bool active);   // slot 38
};


void CTCCreatureItemLevitationBase::DropItems()
{
    for (std::list<CThing*>::iterator it = LevitatingItems.begin(); it != LevitatingItems.end(); ++it)
        (*it)->GetPhysicsTC()->SetPhysicsActive(true);
    LevitatingItems.clear();
    NumItems = 0;
}
