// CThingBuilding::IsLocked() const -- the building has doors and every one of them is shut and at rest
// Leaf: ?IsLocked@CThingBuilding@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0082DE20, length 203 bytes (+ int3 padding). Called from seven AI sites (0x00926D9F .. 0x00931A71).
// Callees: CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound, const @ 0x004365B0 (the building's CTCThingOwner) and non-const @ 0x0040F020 (each thing's CTCDoor),
// CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (three times per element).
// Shape: the loop of 0x0082DD90 with a checked GetTC on each element; the count is bumped before the three flag bytes are tested (+0x12, +0x13, +0x10).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCTHINGOWNER
#define FABLE_RETAIL_MINION_CRIMINAL_UPDATE_PASS24
#define FABLE_RETAIL_CTCDOOR
#include "fable_string.h"
#include "engine/CThingBuilding.h"
#include "engine/CTCThingOwner.h"
#include "engine/CTCDoor.h"

bool CThingBuilding::IsLocked() const
{
    const CTCThingOwner* owner;
    CTCDoor* door;
    if (PeekTC(TCI_THING_OWNER, &owner)) {
        long count = 0;
        const std::list<CIntelligentPointer<CThing> >& things = owner->GetObjectList();
        for (std::list<CIntelligentPointer<CThing> >::const_iterator it = things.begin(); it != things.end(); ++it) {
            if ((*it).Get() && !(*it).Get()->IsDead() && (*it).Get()->GetTC(TCI_DOOR, &door)) {
                ++count;
                if (door->Opening || door->Closing || door->CurrentOpen)
                    return false;
            }
        }
        return count > 0;
    }
    return false;
}
