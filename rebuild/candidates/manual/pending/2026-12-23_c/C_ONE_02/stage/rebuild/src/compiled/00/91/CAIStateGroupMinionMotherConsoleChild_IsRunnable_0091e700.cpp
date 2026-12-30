// Leaf: ?IsRunnable@CAIStateGroup_MinionMotherConsoleChild@@UAE_NXZ
// CAIStateGroup_MinionMotherConsoleChild::IsRunnable() -- runnable while the creature has a
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: map pointer made const (the row grades the const LowerBound) re-padded by-value maps +8.
// CHILD_HURT_GO_TO_MOTHER event.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0091E700, length 76 bytes (+ int3 padding).
// Callees: CVectorMap::LowerBound @ 0x004365B0 (the inlined interface lookup, type 0x42 = bit 2 of the bitset
// dword at +0x28), then CTCEntityEvents::HasEventOfType @ 0x00811340 whose bool is tested.
// Shape: nested ifs -- one shared
// `xor al,al` false tail, `mov al,1` on the hit. Base layout modelled locally (PDB names).

// A thing's component table: the presence bitset at +0x20 (tested inline, bit N of dword N/32) and the sorted
// {type, component} vector map at +0x44 searched with CVectorMap::LowerBound -- the same shape the landed
// GetInterface_0x.. bodies use, here inlined into the caller through GetTC<T>().
#define FABLE_RETAIL_CCHARSTRING
#include "engine/ETCInterfaceType.h"
#define FABLE_RETAIL_CTCENTITYEVENTS
#define FABLE_RETAIL_CTCENTITYEVENTS_HASEVENTOFTYPE
#include "engine/CTCEntityEvents.h"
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
            const CInterfaceMap* map = &m_interfaces;   // named pointer: retail advances esi to the map once
            const CInterfaceMap::value_type* it = map->LowerBound(type);
            if (it == map->end() || interfaceType < it->first)
                it = map->end();
            *ppOut = (T*)it->second;
            return true;
        }
        return false;
    }
};

class CAIBrain { public:
    unsigned char _pad[0x18];
    CThing* Creature;                           // +0x18 CThingAICreature*
};

class CAIStateGroupBase { public:
    virtual ~CAIStateGroupBase();
    CAIBrain* PBrain;                           // +0x04
    long ScriptAIPriority;                      // +0x08
    void* Name_PStringData;                     // +0x0c
    unsigned char Terminated;                   // +0x10
    unsigned char Priority;                     // +0x11
    unsigned char Enabled;                      // +0x12
    unsigned char _pad_0x13;
};

struct CAIStateGroup_MinionMotherConsoleChild : CAIStateGroupBase {
    virtual bool IsRunnable();
};

bool CAIStateGroup_MinionMotherConsoleChild::IsRunnable()
{
    CTCEntityEvents* events;
    if (PBrain->Creature->GetInterface(&events, TCI_ENTITY_EVENTS)) {
        if (events->HasEventOfType(NEntityEvents::EVENT_CHILD_HURT_GO_TO_MOTHER))
            return true;
    }
    return false;
}