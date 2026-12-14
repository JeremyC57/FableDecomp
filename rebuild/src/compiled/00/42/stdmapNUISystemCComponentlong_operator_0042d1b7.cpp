// std::map<NUISystem::CComponent*, long>::operator[](const NUISystem::CComponent*& k) -- STLport subscript: lower_bound, insert (k, long()) when absent, return the value
// Retail: Fable.exe @ 0x0042D1B7, 67 bytes, `ret 4`; callers 0x0042D410, 0x0042D429, 0x005A072D, 0x005A1204, 0x005A1258, ...; label matches.
// Body: i = lower_bound(k) (_M_lower_bound 0x0042AD91, node pointer in eax); if (i == end() || k < (*i).first) (unsigned (`jae`) pointer-key compare)
// i = insert(i, value_type(k, long())) (0x0042CDC3; the value_type temporary in the frame, the iterator argument built in its
// slot by the STLport iterator copy constructor, the returned iterator in the dead parameter slot); return (*i).second
// (node +0x14).
// Opt: size TU with frame pointer (`push ebp / mov ebp,esp`, `leave`, unaligned entry).
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/005ac10e/respell/0042d1b7 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??A?$map@PAVCComponent@NUISystem@@JU?$less@PAVCComponent@NUISystem@@@std@@V?$allocator@U?$pair@QAVCComponent@NUISystem@@J@std@@@4@@std@@QAEAAJABQAVCComponent@NUISystem@@@Z
// Flags: /O2 /Oy /W3
#pragma optimize("s",on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_CWIDESTRING
#include "fable_string.h"
#include "stlport/fable_map.h"
namespace NUISystem { class CComponent; class CList; }
namespace std {
template long& map<NUISystem::CComponent*,long >::operator[](NUISystem::CComponent* const&);
}
