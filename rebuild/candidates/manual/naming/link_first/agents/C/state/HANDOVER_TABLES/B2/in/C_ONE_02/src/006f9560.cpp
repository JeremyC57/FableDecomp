// CUnattributed_006f9560::FindMapValueAt2C(unsigned long key) -- pointer to the event list of the entry keyed `key` in the sorted map at +0x2C, or null
// Leaf: ?FindMapValueAt2C@CUnattributed_006f9560@@QAEPAXK@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006F9560, length 61 bytes.
// Callees: CVectorMap<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32> >::LowerBound @ 0x006FAF80, const.
// Identity: the neighbours (0x006F9430 NAnimationEvents::CManager::EventExists, 0x006F95A0 CManager::GetExtraEventsBetweenTimes) read the same map
// at the same place, but no PDB names this function, so the class and the leaf are descriptive.
// Shape: the map's Find() is expanded (lower bound, then end() when the key sorts before the element, unsigned `jae`), the null result is kept in a
// register cleared before the call (`xor ebx,ebx`), and a hit returns the address of the entry's value (+4).
#define FABLE_RETAIL_CSMALLVECTOR_CONST_ACCESS
#define FABLE_RETAIL_EMBEDDED_ANIMATION_EVENTS_PASS33
#include "engine/CSmallVector.h"
#include "engine/CVectorMap.h"
namespace NAnimationEvents { class CEvent { public: long m_a, m_b; }; }

typedef CSmallVector<NAnimationEvents::CEvent, 32> CEventList;
typedef CVectorMap<unsigned long, CEventList> CEntryMap;

struct CUnattributed_006f9560 {
    unsigned char _pad_0x00[0x2c];         // +0x00
    CEntryMap     m_entries;               // +0x2C

    void* FindMapValueAt2C(unsigned long key);
};

void* CUnattributed_006f9560::FindMapValueAt2C(unsigned long key)
{
    void* result = 0;
    CEntryMap::const_iterator it = const_cast<const CEntryMap&>(m_entries).Find(key);
    if (it != m_entries.end())
        result = (void*)&it->second;
    return result;
}
