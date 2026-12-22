// std::vector<pair<long, CDefPointer<const CContextSensitiveItemDef> > >::push_back(const value_type& x)
// Leaf: ?push_back@?$vector@U?$pair@JV?$CDefPointer@$$CBVCContextSensitiveItemDef@@@@@std@@V?$allocator@U?$pair@JV?$CDefPointer@$$CBVCContextSensitiveItemDef@@@@@std@@@2@@std@@QAEXABU?$pair@JV?$CDefPointer@$$CBVCContextSensitiveItemDef@@@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00594E15, 56 bytes, size TU (unaligned entry).
// Element: pair<long, CDefPointer<const CContextSensitiveItemDef> >: the vector is the local of CTCInventory::UpdateContextSensitiveItems 0x00591B7F, filled from GetSubDef<CContextSensitiveItemDef>; Ego_r.pdb has the sort instances of this element. The byte twins at 0x005F8xxx belong to CTCInventoryAbilities (CHeroAbilityDef).
// Form: explicit instantiation of the shared stlport/fable_containers.h template.
// Callees: the pair copy constructor 0x00592DFB, _M_insert_overflow 0x00594D36. Callers: 0x00591B7F, twice.
// The opt-ins are those of 0x00594D36, so that the copy of _M_insert_overflow emitted here is the same as its home.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#pragma optimize("s", on)
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
class CContextSensitiveItemDef;
typedef std::pair<long, CDefPointer<const CContextSensitiveItemDef> > CPriorityDefPair;
template void std::vector<CPriorityDefPair>::push_back(const CPriorityDefPair&);
