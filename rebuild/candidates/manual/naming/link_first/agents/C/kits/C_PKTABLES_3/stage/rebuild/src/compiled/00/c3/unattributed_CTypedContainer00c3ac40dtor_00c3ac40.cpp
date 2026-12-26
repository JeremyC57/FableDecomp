// CDriverIndexMap::~CDriverIndexMap() -- deletes the nodes
// Leaf: ??1CDriverIndexMap@@QAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3AC40, 124 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Called by the bank processor's destructor 0x00C2E140. Class: libpk/CIndexNodeLists.h.
// Naming (kit C_PKTABLES_3, 2026-12-25): the self was ??1CTypedContainer_00c3ac40@@QAE@XZ.
void __cdecl operator delete(void* block) throw();       // MSVCR71 import thunk 0x00BFE9BC
#include "libpk/CIndexNodeLists.h"

CDriverIndexMap::~CDriverIndexMap()
{
    while (SDriverIndexNode* node = m_list.GetFirst()) {
        m_list.Remove(node);
        delete node;
    }
}
