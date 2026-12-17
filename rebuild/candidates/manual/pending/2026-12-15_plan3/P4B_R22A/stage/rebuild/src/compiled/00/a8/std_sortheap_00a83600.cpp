// std::sort_heap(SCountedPointerPair* first, SCountedPointerPair* last, CKeyPairCompareLess comp) -- SGI sort_heap over a (dword key, CCountedPointer<T>) vector map: pop the root to the back until one element remains
// Leaf: ??$sort_heap@PAU?$pair@JV?$CCountedPointer@VCNavConnectorNode@@@@@std@@V?$CKeyPairCompareLess@JV?$CCountedPointer@VCNavConnectorNode@@@@@@@std@@YIXPAU?$pair@JV?$CCountedPointer@VCNavConnectorNode@@@@@0@0V?$CKeyPairCompareLess@JV?$CCountedPointer@VCNavConnectorNode@@@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A83600, length 122 bytes (+ int3 padding), `ret 4`.
// Identity: the catalog label `_Sort_heap<pair<unsigned long,C3DHelperPoint>*,...>` is propagated over the
// byte-identical skeleton (twin of 0x006BA830). The callee 0x00A81F10 is the SGI `__pop_heap` of a 12-byte pair
// (`*result = *first` assigns a dword key and a CCountedPointer inline: release through CCPPointerInfo's
// DeleteFunc + operator delete, then `inc [info]`); its manifest label `_Pop_heap<pair<CCharString,
// CCountedPointer<CEntityScriptBindingBase>>*,...>` is itself propagated -- the key is a plain dword, not a
// CCharString (no string copy anywhere in either body).
// Callees: __pop_heap @ 0x00A81F10 (out of line, __fastcall, `ret 18h`).
// Shape: /Gr SGI algorithm TU -- `while (last - first > 1) pop_heap(first, last--, comp)` with pop_heap and
// __pop_heap_aux inline; the value copy is the pair's implicit copy constructor in the argument area: the key,
// then CCountedPointer's inline copy (Data, Info, `test ; je ; inc [Info->RefCount]`). CCountedPointer /
// CCPPointerInfo members from Ego_r.pdb (struct_layouts_egor.tsv).
// PLAN5 round 22 (agent B, kit P4B_R22A): the local element / comparator / heap-helper models are retired. The row is the STLport
//   4.6 sort_heap template by explicit instantiation on the shared headers (STLP_HEAP + STLP_SORT_HEAP_BODY: __pop_heap out of line (its pick-any COMDAT here is byte-identical to the landed callee row's)),
//   as the NF87 row 0x00AF3770; its own spelling is the ??$ template one its partial_sort caller binds. Leaf COMDAT equal to HEAD.
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_SORT_HEAP_BODY
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CVectorMap.h"
class CNavConnectorNode;
template void __fastcall std::sort_heap(std::pair<long,CCountedPointer<CNavConnectorNode> >*,std::pair<long,CCountedPointer<CNavConnectorNode> >*,CKeyPairCompareLess<long,CCountedPointer<CNavConnectorNode> >);
