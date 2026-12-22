// std::vector<pair<long, CDefPointer<const CContextSensitiveItemDef> > >::_M_insert_overflow(position, x, const __false_type&, fill_len, atend)
// Leaf: ?_M_insert_overflow@?$vector@U?$pair@JV?$CDefPointer@$$CBVCContextSensitiveItemDef@@@@@std@@V?$allocator@U?$pair@JV?$CDefPointer@$$CBVCContextSensitiveItemDef@@@@@std@@@2@@std@@IAEXPAU?$pair@JV?$CDefPointer@$$CBVCContextSensitiveItemDef@@@@@2@ABU32@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00594D36, 172 bytes, size TU (unaligned entry).
// Element: pair<long, CDefPointer<const CContextSensitiveItemDef> >: the vector is the local of CTCInventory::UpdateContextSensitiveItems 0x00591B7F, filled from GetSubDef<CContextSensitiveItemDef>; Ego_r.pdb has the sort instances of this element. The byte twins at 0x005F8xxx belong to CTCInventoryAbilities (CHeroAbilityDef).
// Form: explicit instantiation of the shared stlport/fable_containers.h template.
// Callees: __uninitialized_copy 0x00593800, __uninitialized_fill_n 0x0059382B, _M_clear 0x00594C10, the pair copy constructor 0x00592DFB. Only caller: push_back 0x00594E15.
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
template void std::vector<CPriorityDefPair>::_M_insert_overflow(CPriorityDefPair*, const CPriorityDefPair&, const std::__false_type&, unsigned int, bool);
