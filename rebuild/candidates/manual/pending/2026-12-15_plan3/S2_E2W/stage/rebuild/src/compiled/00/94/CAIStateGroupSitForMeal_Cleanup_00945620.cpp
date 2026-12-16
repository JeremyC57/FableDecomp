// CAIStateGroup_SitForMeal::Cleanup() -- release the pot, stamp the meal day, put the bowl away
// Leaf: ?Cleanup@CAIStateGroup_SitForMeal@@UAEXXZ
// Name fix (PLAN3 S2_E2W, RTTI vtable slot + Ego_r.pdb / FableWin.pdb): the member is virtual in retail (its vftable slot, RTTI class CAIStateGroup_SitForMeal);
//   the local model declares it public virtual (the base model already has its vptr, so nothing moves).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00945620, length 122 bytes (+ int3 padding).
// Callees: CAIStateGroup_SitForMeal::ReleaseControlOfPot @ 0x00945530, CAIStateGroupBase::GetPWorld
// @ 0x008FCFC0, CVectorMap::LowerBound @ 0x0040F020 (inlined GetInterface on the brain's creature, type 0x46 =
// bit 6 of the presence word at +0x28), CTCCarrying::RemoveThingFromPrimarySlot(bool) @ 0x006A1E00.
//
// Shape: DayLastAte (+0x44) = world->game time (+0x1c)->day (+0x14), stored after the HoldingBowl (+0x40) load.
// When the creature holds the bowl, its carrying component (out-parameter GetInterface: a miss reads the
// unwritten frame slot) drops the primary-slot thing and HoldingBowl is cleared; retail tail-duplicates the
// call and the clear into the hit and miss arms (the hit arm pops esi first).
class CTCBase;

// A thing's component table: the presence bitset at +0x20 (tested inline, bit N of dword N/32) and the sorted
// {type, component} vector map at +0x44 searched with LowerBound @ 0x0040F020 -- the landed out-parameter
// GetInterface template (0x007504E0 / 0x00930DC0 shape): the component lands in eax, and a miss leaves the
// caller's out pointer unwritten (the frame slot that also holds the key).
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

struct CBaseIntelligentPointer {                // CIntelligentPointer<T>: vptr + item
    void*   __vftable;                          // +0x00
    CThing* m_pItem;                            // +0x04
    CThing* GetPItem() const;                   // 0x00A01B50
};

// IS_THING_ALIVE(ptr): the pointer is set and the thing's dead bit (+0x91 bit 0) is clear (inlined).
inline bool IS_THING_ALIVE(const CBaseIntelligentPointer& p)
{
    if (p.GetPItem() != 0) {
        if (!p.GetPItem()->IsDead())
            return true;
    }
    return false;
}

class CAIBrain { public:
    unsigned char _pad[0x18];
    CThing* PCreature;                          // +0x18
};

struct CTCUserActionPointBase {                 // interface type 0x2D component
    void ReleaseActionPoint(long index);        // 0x007FEF40
};

class CTCCarrying { public:                            // interface type 0x46 component
    CThing* RemoveThingFromPrimarySlot(bool drop);  // 0x006A1E00
};

struct CGameTime {
    unsigned char _pad[0x14];
    long Day;                                   // +0x14
};

class CWorld { public:
    unsigned char _pad[0x1c];
    CGameTime* PGameTime;                       // +0x1c
};

class CAIStateGroupBase { public:
    virtual ~CAIStateGroupBase();
    CAIBrain* PBrain;                           // +0x04
    long ScriptAIPriority;                      // +0x08
    void* Name_PStringData;                     // +0x0c
    bool Terminated;                            // +0x10
    unsigned char Priority;                     // +0x11
    bool Enabled;                               // +0x12
protected:
    CWorld& GetWorld() const;                        // 0x008FCFC0 (PBrain->+0x1c->+0x24) ?GetWorld@CAIStateGroupBase@@IBEAAVCWorld@@XZ (Ego_r/FableWin, protected; agentNF16: was GetPWorld)
public:
};

// PDB layout (sizeof 0x48): the state-group bytes up to +0x34 are a second base's (unnamed in the PDB).
struct CAIStateGroup_SitForMeal : CAIStateGroupBase {
    unsigned char _base2[0x20];                 // +0x14
    CBaseIntelligentPointer PPot;               // +0x34 CIntelligentPointer<CThing>
    long ActionPointIndex;                      // +0x3c
    bool HoldingBowl;                           // +0x40
    long DayLastAte;                            // +0x44
private:
    void ReleaseControlOfPot();
public:
    virtual void Cleanup();
};

void CAIStateGroup_SitForMeal::Cleanup()
{
    ReleaseControlOfPot();
    DayLastAte = GetWorld().PGameTime->Day;
    if (HoldingBowl) {
        CTCCarrying* carrying;
        PBrain->PCreature->GetTC(TCI_CARRYING, &carrying);
        carrying->RemoveThingFromPrimarySlot(false);
        HoldingBowl = false;
    }
}