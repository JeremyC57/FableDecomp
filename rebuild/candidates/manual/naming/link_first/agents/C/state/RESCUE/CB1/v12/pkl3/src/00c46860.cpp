// CRegionMap::~CRegionMap() -- deletes the nodes of the map
// Leaf: ??1CRegionMap@@QAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C46860, 120 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Counterpart of the landed constructor 0x00C467D0; the list has the table 0x012B7DF8.
// Naming (kit R1_LIST_OWNERS, 2026-12-24): the self was ??1CVarState_00c37050@@QAE@XZ.
#include "libpk/CRegionMap.h"

void operator delete(void* p) throw();

// Fidelity: the list's inline "take the first one out"; written into the loop condition it leaves the single call at the top.
static inline SRegionNode* PopFirst(CRegionNodeList& list)
{
    SRegionNode* node = list.GetFirst();
    if (node)
        list.Remove(node);
    return node;
}

CRegionMap::~CRegionMap()
{
    SRegionNode* node;
    while ((node = PopFirst(m_regions)) != 0)
        delete node;
}
