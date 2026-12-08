// std::distance(const _Rb_tree_iterator<..>& first, const _Rb_tree_iterator<..>& last) -- STLport 4.6 _iterator_base.h distance() over
// the map<NUISystem::CComponent*, NUISystem::CComponent*> iterator, out of line, forwarding to the out-of-line input-iterator
// __distance(first, last, input_iterator_tag()) 0x0042A8BD
// Leaf: ??$distance@U?$_Rb_tree_iterator@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@U?$_Nonconst_traits@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@@2@@std@@@std@@YAHABU?$_Rb_tree_iterator@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@U?$_Nonconst_traits@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@@2@@0@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0042B44A, 24 bytes, __cdecl: ebp frame for the tag temporary (`lea eax,[ebp-1] ; push eax`), the
//   two iterator references pushed through, `add esp,0Ch ; leave ; ret`.
// Name (agentDEF61 2026-12-08, run iter; was ?GetCellBoundingBox@@YADKK@Z, a label propagated from a byte-identical body, calling the
//   made-up helper_5b155a): its one callee is __distance<that map's iterator> 0x0042A8BD (0x0042B458), and STLport's distance() is the
//   template that forwards (first, last) with the iterator's category tag to __distance, so the iterator type is the callee's. No call
//   site or reference reaches 0x0042B44A (an unreferenced COMDAT, like the other copies kept in this module). The NF82 opt-in
//   FABLE_RETAIL_STLP_DISTANCE_INPUT_NOINLINE keeps __distance out of line as retail calls it.
#define FABLE_RETAIL_STLP_DISTANCE_INPUT_NOINLINE
#include "stlport/fable_map.h"
// The size pragma follows the include (GOTCHAS 624): above it, the header's inline _Rb_tree_base_iterator::operator!= is emitted as an
//   /Os pick-any copy that reads NEQ at its /O2 owner 0x0041C830; below it, that copy is EQ (22 bytes) and the row stays byte-exact.
#pragma optimize("s", on)
namespace NUISystem { class CComponent; }
namespace std {
typedef pair<NUISystem::CComponent* const, NUISystem::CComponent*> _ComponentMapValue;
typedef _Rb_tree_iterator<_ComponentMapValue, _Nonconst_traits<_ComponentMapValue> > _ComponentMapIterator;
template ptrdiff_t distance<_ComponentMapIterator>(const _ComponentMapIterator&, const _ComponentMapIterator&);
}
