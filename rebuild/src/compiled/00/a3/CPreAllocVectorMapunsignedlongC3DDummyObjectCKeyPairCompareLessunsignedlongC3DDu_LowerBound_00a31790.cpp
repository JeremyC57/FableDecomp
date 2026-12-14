// CPreAllocVectorMap<unsigned long,C3DDummyObject,CKeyPairCompareLess<unsigned long,C3DDummyObject> >::LowerBound(const unsigned long&) const -- binary search for the first element whose key is not less than `key`
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A31790, 80 bytes (+14 int3 padding), `__fastcall`, `ret 4`; no callees.
// Layout (Ego_r.pdb, 16 bytes): Compare (+0x0, empty CKeyPairCompareLess), Elements (+0x4, pair<unsigned long,C3DDummyObject>*,
//   0x38-byte elements), Size (+0x8, unsigned long), Dirty (+0xC).
// Shape: the SGI lower/upper_bound len/half walk over the pre-allocated array: the count is taken as a signed
//   `long` (`cdq ; sub ; sar` halving, `jle`/`jg` loop tests), the key is read once before the rotated loop, the
//   compare is `cmp [mid],key ; jae` (mid->first < key moves right), and the right step is `len = len - half - 1` (`or reg,-1 ; sub ; add`).
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00509a20/respell/00a31790 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
#define FABLE_RETAIL_PREALLOC_VECTOR_MAP_BOUND_SEARCH_PASS33
// Flags: /O2 /Oy /W3
// Leaf: ?LowerBound@?$CPreAllocVectorMap@KVC3DDummyObject@@V?$CKeyPairCompareLess@KVC3DDummyObject@@@@@@QBEPBU?$pair@KVC3DDummyObject@@@std@@ABK@Z
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DHELPERPOINT_LAYOUT_PASS27
#include "engine/C3DHelperPoint.h"
#include "engine/C3DDummyObject.h"
#include "engine/CPreAllocVectorMap.h"

typedef CPreAllocVectorMap<unsigned long,C3DDummyObject> Map;
template Map::const_iterator Map::LowerBound(const unsigned long& key) const;
