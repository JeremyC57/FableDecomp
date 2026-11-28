// CAIStateGroup_JackOfBladesBase::OnActivate() -- clear the boss component's "defeated" flag when the group starts.
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009720C0, length 66 bytes.
// Callee: CVectorMap::LowerBound @ 0x0040F020 (the inlined interface lookup, type 0xCE = bit 14 of the bitset
// dword at +0x38, tested with `test ch,40h`).
//
// Shape: `if (creature->GetInterface(&pBoss, 0xCE)) pBoss->m_flag18 = false;` -- unlike the Guildmaster /
// GoToPub bodies the lookup's bool IS tested, so the miss path falls straight to the epilogue and the
// uninitialised slot is never read. Frame: one `push ecx` for the key temporary. The engine header keeps
// PBrain as a pad, so the base layout is modelled locally.
class CTCBase;

// A thing's component table: the presence bitset at +0x20 (tested inline, bit N of dword N/32) and the sorted
// {type, component} vector map at +0x44 searched with LowerBound @ 0x0040F020 -- the same shape the landed
// GetInterface_0x.. bodies (0x007BEA08 ...) use, here inlined into the caller through GetTC<T>().
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CThing { public:
    unsigned char _pad0[0x20];
    unsigned long m_presentBits[9];             // +0x20 std::bitset of interface types
    CInterfaceMap m_interfaces;                 // +0x44
    unsigned char _pad9[0x3d];
    unsigned char m_flags91;                    // +0x91 bit 0: dead
    template<class T> bool GetInterface(T** ppOut, long interfaceType)
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
            CInterfaceMap* map = &m_interfaces;   // named pointer: retail advances esi to the map once
            CInterfaceMap::value_type* it = map->LowerBound(type);
            if (it == map->end() || interfaceType < it->first)
                it = map->end();
            *ppOut = (T*)it->second;
            return true;
        }
        return false;
    }
};

struct CTCJackOfBlades {                        // interface type 0xCE component
    unsigned char _pad[0x18];
    bool m_defeated;                            // +0x18
};

class CAIBrain { public:
    unsigned char _pad[0x18];
    CThing* PCreature;                          // +0x18
};

// NF483 class port (2026-11-28, route B / R482-1): the base is the shared CAIStateGroupBase (its engine header under the landed define
// block below, copied from the landed includer 00/8f/CAIStateGroupChickenWander_CAIStateGroupChickenWander_008fd732.cpp), replacing this row's stand-in `CAIStateGroupBase`; CAIStateGroup_JackOfBladesBase stays the row's local
// retail-offset model, now derived from it, so its override is virtual (the Ego_r / FableWin U spelling of the self).
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#include "engine/CAIStateGroupBase.h"

struct CAIStateGroup_JackOfBladesBase : CAIStateGroupBase {
    unsigned char _jack[0x38];                  // +0x14 PSwordEmitter, PArenaCentre, PTargetThing, counters, vectors
    void OnActivate();
};

void CAIStateGroup_JackOfBladesBase::OnActivate()
{
    CTCJackOfBlades* pJack;
    if (PBrain->PCreature->GetInterface(&pJack, 0xCE))
        pJack->m_defeated = false;
}