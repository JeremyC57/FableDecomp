// CSampleIndexMap::~CSampleIndexMap() -- deletes the nodes
// Leaf: ??1CSampleIndexMap@@QAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3B1D0, 124 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Called by the bank processor's destructor 0x00C2E140. Class: libpk/CIndexNodeLists.h.
// Naming (kit R1_LIST_OWNERS, 2026-12-24): the self was ??1CTypedContainer_00c3b1d0@@QAE@XZ.
void __cdecl operator delete(void* block) throw();       // MSVCR71 import thunk 0x00BFE9BC
#include "libpk/CIndexNodeLists.h"

CSampleIndexMap::~CSampleIndexMap()
{
    while (SSampleIndexNode* node = m_list.GetFirst()) {
        m_list.Remove(node);
        delete node;
    }
}
