// PKCTRList<SRegionNode>::ForEach(void* visitor) -- wraps the typed visitor in the list's adapter and hands it to the container's ForEach
// Leaf: ?ForEach@?$PKCTRList@USRegionNode@@@@UAEXPAX@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C46AF0, thiscall `ret 4`, EH frame for the adapter.
// Identity (descriptive; libpk has no PDB or RTTI): slot 10 of the abstract list vtable 0x012B7D68 and of 0x012B7DB0 / 0x012B7DF8; slots 8 and 11 to 15 of those tables are landed as PKCTRList<SRegionNode>.
// Naming (GEN5, 2026-12-22, kit GEN_GDP_A): the self was ?Call_00c46af0@CCaller_00c46af0@@QAEXPAX@Z, on a row-local model.
#define FABLE_RETAIL_ITEM_ADAPTERS
#include "libpk/PKCTRList.h"   // the adapter template (descriptive libpk model)

struct SRegionNode;

template<> void PKCTRList<SRegionNode>::ForEach(void* visitor)
{
    PKCTRItemAdapter<SRegionNode> parameter(visitor);
    m_pImpl->ForEach(&parameter);
}
