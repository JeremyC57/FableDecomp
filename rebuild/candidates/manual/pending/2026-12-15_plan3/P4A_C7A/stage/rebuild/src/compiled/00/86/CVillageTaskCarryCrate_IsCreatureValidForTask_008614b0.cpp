// CVillageTaskCarryCrate::IsCreatureValidForTask(const CThing& creature) const -- a creature suits the task when its carrying state is the opposite of the task's: empty-handed for a pickup, carrying something for a drop-off
// Grade: RELOCATION_MATCH -- retail's `mov bl,1` at entry (compared against hasItem and Pickup, returned as `mov al,bl`) is a `bool valid = true;` result local that the two failing tests set to false in an if/else-if chain and that is returned at the end; returning false directly folds the constant
// Leaf: ?IsCreatureValidForTask@CVillageTaskCarryCrate@@ABE_NABVCThing@@@Z
// Naming kit P4A_C7A (PLAN4 C7, PDB-hint; ruling R11 tier B + caller match): ?IsCreatureValidForTask@CVillageTaskCarryCrate@@ABE_NABVCThing@@@Z
//   (private, const, the creature by const reference) is in the Ego_r and FableWin name sets. Placement: Ego_r object order, name-blind, and the
//   caller match: the landed CVillageTaskCarryCrate::IsCreatureMoreAppropriateForTask 0x00861530 calls this address, and its FableWin proc calls the
//   hint at the same position (0 of 4). Was ...@@QAE_NPAVCThing@@@Z (public, by pointer; both callers already bound the const-reference form).
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: map pointer made const (the row grades the const LowerBound).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008614B0, length 115 bytes (padded to 128), `ret 4`.
// Callees: CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound @ 0x004365B0 (inline GetInterface for TC 0x46 = CTCCarrying,
// present bit `test byte ptr [thing+28h],40h`), CTCCarrying::GetThingInPrimarySlot @ 0x006A1440.
// Layout: engine/CVillageTaskCarryCrate.h (Pickup +0x18).
// Shape: the out pointer is uninitialised (on a miss retail passes the stale argument-slot word); the `== valid` compares
// read the result local while it still holds true (bl), the false arms assign it.
class CTCBase;
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class CTCCrateStack { public:
    long GetNumCrates() const;                     // 0x007B6660
};
class CTCCarrying { public:
    CThing* GetThingInPrimarySlot() const;         // 0x006A1440
};
class CVillageTaskCarryCrate { public:                    // engine/CVillageTaskCarryCrate.h layout (flattened pointers there)
    virtual void v00();
    unsigned char           _pad04[4];             // +0x04 (CVillageTaskBase)
    CBaseIntelligentPointer CreatureAssignedToTask;   // +0x08 CIntelligentPointer<const CThing>
    CBaseIntelligentPointer PCrateStack;           // +0x10 CIntelligentPointer<CThing>
    bool                    Pickup;                // +0x18
    long                    Priority;              // +0x1c
    bool IsValid();
private:
    bool IsCreatureValidForTask(const CThing& creature) const;
public:
};
bool CVillageTaskCarryCrate::IsCreatureValidForTask(const CThing& creature) const
{
    bool valid = true;
    const CTCCarrying* carrying;
    creature.PeekTC(TCI_CARRYING, &carrying);
    bool hasItem = carrying->GetThingInPrimarySlot() != 0;
    if (hasItem == valid && Pickup == valid)
        valid = false;
    else if (!hasItem && !Pickup)
        valid = false;
    return valid;
}