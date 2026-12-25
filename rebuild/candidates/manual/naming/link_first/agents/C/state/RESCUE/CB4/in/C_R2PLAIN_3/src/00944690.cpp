// CAIStateGroup_WorkSawingWood::OnReplace() -- give back the sawhorse action point, drop the right-hand item
// Leaf: ?OnReplace@CAIStateGroup_WorkSawingWood_Methods@@QAEXXZ
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00944690, length 149 bytes (+ int3 padding).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (x3), CVectorMap::LowerBound @ 0x0040F020 (inlined
// GetInterface, type 0x2D), CTCUserActionPointBase::SetActionPointAsFree(long) @ 0x007FEF40 (manifest label
// "CTCCameraPointScriptedSpline::EditCyclePreviousKeyCamera" is propagated and rejected),
// CCharString::CCharString(const char*, long) @ 0x0099EBF0, CAIStateGroupBase::DestroyItem(const CCharString&)
// @ 0x008FD1B0, CCharString::~CCharString @ 0x0099EAE0.
//
// Shape: when the sawhorse is alive and an action point was taken (TookActionPoint +0x14 tested between the
// alive test and the lookup), the action-point component releases ActionPointIndex (+0x44); a lookup miss
// skips the release (the bool GetInterface is the `if`). Then the item in CARRY_SLOT_RIGHT_HAND is destroyed
// through a NAMED CCharString local in its OWN block (its address is re-formed with `lea` after the
// constructor); only the block scope lets the string share the single `push ecx` frame slot with the lookup
// key (at function scope the frame grows to `sub esp,8`).
#include "engine/CAIStateGroup_WorkSawingWood.h"


class CTCBase;

// A thing's component table: the presence bitset at +0x20 (tested inline, bit N of dword N/32) and the sorted
// {type, component} vector map at +0x44 searched with LowerBound @ 0x0040F020 -- the landed out-parameter
// GetInterface template (0x007504E0 / 0x00930DC0 shape): the component lands in eax, and a miss leaves the
// caller's out pointer unwritten (the frame slot that also holds the key).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CBaseObject;
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_APPRENTICE_PRACTICE_PASS29
#include "engine/CAIStateGroupBase.h"


// IS_THING_ALIVE(ptr): the pointer is set and the thing's dead bit (+0x91 bit 0) is clear (inlined).
inline bool IS_THING_ALIVE(const CIntelligentPointer<CThing>& p)
{
    if (p.Get() != 0) {
        if (!p.Get()->IsDead())
            return true;
    }
    return false;
}

class CAIBrain { public:
    unsigned char _pad[0x18];
    CThing* PCreature;                          // +0x18
};

struct CTCUserActionPointBase {
public:
    void SetActionPointAsFree(long a0);   // 0x007FEF40 (Ego_r.pdb ?SetActionPointAsFree@CTCUserActionPointBase@@QAEXJ@Z)
public:                 // interface type 0x2D component
};

struct CAIStateGroupItems : public CAIStateGroupBase {           // the base of the flattened class; DestroyItem is protected
    using CAIStateGroupBase::DestroyItem;                      // 0x008FD1B0
};
struct CAIStateGroup_WorkSawingWood_Methods : CAIStateGroup_WorkSawingWood {
    const CIntelligentPointer<CThing>& Sawhorse() const { return *(const CIntelligentPointer<CThing>*)PSawhorse; }
    void OnReplace();
};

void CAIStateGroup_WorkSawingWood_Methods::OnReplace()
{
    if (IS_THING_ALIVE(Sawhorse()) && TookActionPoint) {
        CTCUserActionPointBase* actionPoint;
        if (Sawhorse().Get()->GetTC(TCI_SINGLE_USER_ACTION_POINTS, &actionPoint))
            ((CTCUserActionPointBase*)actionPoint)->SetActionPointAsFree(ActionPointIndex);
    }
    {
        CCharString slot("CARRY_SLOT_RIGHT_HAND", -1);
        ((CAIStateGroupItems*)this)->DestroyItem(slot);
    }
}
