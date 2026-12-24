// Leaf: ?FrameUpdate@CTCClock@@UAEXXZ
// CTCClock::FrameUpdate() -- advance the clock hands' animation by the time-of-day change since the last update and remember the current time of day
// Plan phase 2 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
//
// Retail 0x00732950, 133 bytes (plain `ret`). Callees: CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound
// @ 0x0040F020, CTCAnimationComplex::GetAnimation @ 0x0070B460 (manifest "CWorld::DrawGetEnvironment",
// propagated), CTCClock::GetHandAnimationUpdateAmount @ 0x00732730 (landed), CTCBase::GetWorld
// @ 0x00686A70 (manifest "CViewBase::GetDisplayEngine", propagated), CAnimateThing::UpdateFrameLogic
// @ 0x0070E8B0.
// Layout: Ego_r.pdb CTCClock (0x14): PDef +0x0c, LastTimeUpdated +0x10; the world's +0x1c record holds
// the normalised time of day at +8 (landed GetHandAnimationUpdateAmount 0x00732730).
// Shape: the animation-complex lookup is not tested, so the absent arm calls GetAnimation through the
// never-written local (it reads the stale key frame word, `mov ecx,[esp+8]`); the call is spelled in
// both arms (hit arm on the lookup expression) so VC7.1 cross-jumps them with the component already in
// ecx -- one call after a joined pointer copies it through eax (+2 bytes). The animation is a named
// local (esi); the 12-byte update
// record {amount, 0, 0} is built from the float result (`fstp`) and the time of day is copied as a
// dword into LastTimeUpdated just before the update call.
class CTCBase;

enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CThing { public:
    unsigned char _pad0[0x20];
    unsigned long m_presentBits[9];                         // +0x20 interface-present bitset
    CInterfaceMap m_interfaces;                             // +0x44
    unsigned long HasInterface(long type) const { return m_presentBits[type >> 5] & (1UL << (type & 31)); }
    CTCBase* GetInterface(long interfaceType)
    {
        ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
        CInterfaceMap* map = &m_interfaces;
        CInterfaceMap::value_type* it = map->LowerBound(type);
        return ((it == map->end() || interfaceType < it->first) ? map->end() : it)->second;
    }
};

struct CAnimFrameUpdate {                                   // 12-byte update record
    float Time;                                             // +0x00
    float Reserved0;                                        // +0x04
    float Reserved1;                                        // +0x08
    CAnimFrameUpdate(float time) : Time(time), Reserved0(0.0f), Reserved1(0.0f) {}
};

class CAnimateThingUpdate;
class CAnimateThing { public: void Update(CAnimateThingUpdate const&); public:
};

class CTCAnimationComplex { public: CAnimateThing& GetAnimation(); public:
};

struct CTimeOfDay {
    unsigned char _pad[8];
    float         Time;                                     // +0x08 normalised time of day
};

class CWorld { public:
    unsigned char _pad[0x1c];
    CTimeOfDay*   TimeOfDay;                                // +0x1c
};

// NF483 class port (2026-11-28, route B / R482-1): the base is the shared CTCBase (its engine header under the landed define
// block below, copied from the landed includer 00/75/CTCCameraPointDefinitionBase_CTCCameraPointDefinitionBase_0075c180.cpp), replacing this row's stand-in `CTCBase`; CTCClock stays the row's local
// retail-offset model, now derived from it, so its override is virtual (the Ego_r / FableWin U spelling of the self).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"

class CTCClock : public CTCBase { public:
    void*         PDef;                                     // +0x0c CDefPointer<const CClockDef>
    float         LastTimeUpdated;                          // +0x10
    protected:
    float GetHandAnimationUpdateAmount() const;
    public:
                   // 0x00732730
    void FrameUpdate();
};

void CTCClock::FrameUpdate()
{
    CTCAnimationComplex* complex;
    CAnimateThing* animation;
    if (ParentThing->HasInterface(0x5a))
        animation =((CAnimateThing*)&((CTCAnimationComplex*)(((CTCAnimationComplex*)ParentThing->GetInterface(0x5a))))->GetAnimation());
    else
        animation = ((CAnimateThing*)&((CTCAnimationComplex*)complex)->GetAnimation());
    CAnimFrameUpdate update(GetHandAnimationUpdateAmount());
    LastTimeUpdated = GetWorld().TimeOfDay->Time;
    ((CAnimateThing*)animation)->Update((CAnimateThingUpdate const&)update);
}