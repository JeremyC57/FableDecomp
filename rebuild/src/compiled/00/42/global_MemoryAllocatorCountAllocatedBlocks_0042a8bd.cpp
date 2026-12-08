// std::__distance(const _Rb_tree_iterator<..>& first, const _Rb_tree_iterator<..>& last, const input_iterator_tag&) -- STLport 4.6
// _iterator_base.h input-iterator distance over the map<NUISystem::CComponent*, NUISystem::CComponent*> iterator: copy first, step it
// with _Rb_global<bool>::_M_increment (0x004292C0, out of line) until last, counting
// Leaf: ??$__distance@U?$_Rb_tree_iterator@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@U?$_Nonconst_traits@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@@2@@std@@@std@@YAHABU?$_Rb_tree_iterator@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@U?$_Nonconst_traits@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@@2@@0@0ABUinput_iterator_tag@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0042A8BD, 35 bytes, __cdecl `ret` (size TU: `pop ecx` cleanup).
// Name (agentDEF61 2026-12-08, run iter; was the made-up ?MemoryAllocator_CountAllocatedBlocks@@YAHPAPAX0@Z): the landed
//   _Rb_tree::erase(const key_type&) 0x0042CDE0 of that map calls it at 0x0042CE01 with the two equal_range iterators by reference and the
//   tag pushed, and binds this spelling; the out-of-line distance() 0x0042B44A forwards to it (0x0042B458). Byte-identical to the landed
//   __distance 0x005B1AFD, whose form this row takes (FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE on stlport/fable_map.h). The row's unrelated
//   made-up MemoryPool_AdvancePointer (no retail address, no binding, not tested) is dropped.
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#include "stlport/fable_map.h"
// The size pragma follows the include (GOTCHAS 624): above it, the header's inline _Rb_tree_base_iterator::operator!= is emitted as an
//   /Os pick-any copy that reads NEQ at its /O2 owner 0x0041C830; below it, that copy is EQ (22 bytes) and the row stays byte-exact.
#pragma optimize("s", on)
namespace NUISystem { class CComponent; }
namespace std {
typedef pair<NUISystem::CComponent* const, NUISystem::CComponent*> _ComponentMapValue;
typedef _Rb_tree_iterator<_ComponentMapValue, _Nonconst_traits<_ComponentMapValue> > _ComponentMapIterator;
template ptrdiff_t __cdecl __distance<_ComponentMapIterator>(const _ComponentMapIterator&, const _ComponentMapIterator&, const input_iterator_tag&);
}
