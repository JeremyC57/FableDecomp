// CThingBuilding::IsLockable() const -- the building owns at least one live thing that has a door component
// Leaf: ?IsLockable@CThingBuilding@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0082DD90.
// Callees: CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound @ 0x004365B0 (const, inside the expanded PeekTC), CBaseIntelligentPointer::GetPItem @ 0x00A01B50.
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
#include "fable_string.h"
#include "engine/CThingBuilding.h"
#include "engine/CTCThingOwner.h"

bool CThingBuilding::IsLockable() const
{
    const CTCThingOwner* owner;
    if (PeekTC(TCI_THING_OWNER, &owner)) {
        long count = 0;
        const std::list<CIntelligentPointer<CThing> >& things = owner->GetObjectList();
        for (std::list<CIntelligentPointer<CThing> >::const_iterator it = things.begin(); it != things.end(); ++it)
            if ((*it).Get() && !(*it).Get()->IsDead() && (*it).Get()->HasTC(TCI_DOOR))
                ++count;
        return count > 0;
    }
    return false;
}
