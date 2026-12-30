// Leaf: ?IsAbleToRecoverFromStunned@CThingCreatureBase@@QBE_NXZ
// CThingCreatureBase::IsAbleToRecoverFromStunned() const -- false while the creature has a KILL_LOCKED event; true otherwise (also when it has no event component)
// Plan phase 4 (2026-11-05), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: the local map's pointer members m_pFirst/m_pLast are the header CArray base's begin() / end() (STLport vector start +0 / finish +4).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00664C60, length 70 bytes (+ int3 padding).
// Callees: CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound @ 0x004365B0 (the const instantiation, key by address),
// CTCEntityEvents::HasEventOfType @ 0x00811340 with 13 = EVENT_KILL_LOCKED.
// Layout (retail, local model): the thing's component-presence bitset at +0x20 (kind k = word k>>5, bit k&31) and the
// sorted {kind, component} vector map at +0x44 {first, last}; engine/CThingCreatureBase.h is the PDB layout and names
// nothing at +0x20..+0x50, so a local CThing model is used.
// Shape: Ego_r.pdb `?IsAbleToRecoverFromStunned@CThingCreatureBase@@QBE_NXZ`. The out-parameter GetInterface template
// (the component comes back in eax: `mov eax,[eax+4] ; mov ecx,eax`), `kind 0x42` tested as `test byte ptr [ecx+28h],4`;
// `if (GetInterface(..) && events->HasEventOfType(..)) return false; return true;` (the true exit is the shared tail).

#define FABLE_RETAIL_CCHARSTRING
#include "engine/ETCInterfaceType.h"
#define FABLE_RETAIL_CTCENTITYEVENTS
#define FABLE_RETAIL_CTCENTITYEVENTS_HASEVENTOFTYPE
#include "engine/CTCEntityEvents.h"
#include "engine/CVectorMap.h"
typedef std::pair<ETCInterfaceType, CTCBase*> STCEntry;

typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CTCMap;

class CThing { public:
    unsigned char  _pad00[0x20];
    unsigned long  m_tcMask[8];                 // +0x20 which component kinds the thing holds
    unsigned char  _pad40[4];
    CTCMap         m_tcs;                       // +0x44
    template<class T> bool GetInterface(T** ppOut, long kind) const   // the landed out-parameter GetInterface template
    {
        if (m_tcMask[kind >> 5] & (1UL << (kind & 31))) {
            ETCInterfaceType type = (ETCInterfaceType)(kind);
            const CTCMap* map = &m_tcs;
            const STCEntry* it = map->LowerBound(type);
            if (it == map->end() || kind < it->first)
                it = map->end();
            *ppOut = (T*)it->second;
            return true;
        }
        return false;
    }
};

class CThingCreatureBase : public CThing { public:
    bool IsAbleToRecoverFromStunned() const;
};

bool CThingCreatureBase::IsAbleToRecoverFromStunned() const
{
    CTCEntityEvents* events;
    if (GetInterface(&events, TCI_ENTITY_EVENTS) && events->HasEventOfType(NEntityEvents::EVENT_KILL_LOCKED))
        return false;
    return true;
}