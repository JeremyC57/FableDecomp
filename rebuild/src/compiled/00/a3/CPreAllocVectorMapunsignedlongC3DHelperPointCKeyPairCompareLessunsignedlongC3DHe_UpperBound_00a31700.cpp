// CPreAllocVectorMap<unsigned long,C3DHelperPoint,CKeyPairCompareLess<unsigned long,C3DHelperPoint> >::UpperBound(const unsigned long&) const -- binary search for the first element whose key is greater than `key`
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A31700, 65 bytes, `__fastcall`, `ret 4`; no callees.
// Layout (Ego_r.pdb, 16 bytes): Compare (+0x0, empty CKeyPairCompareLess), Elements (+0x4, pair<unsigned long,C3DHelperPoint>*,
//   0x14-byte elements), Size (+0x8, unsigned long), Dirty (+0xC).
// Shape: the SGI lower/upper_bound len/half walk over the pre-allocated array: the count is taken as a signed
//   `long` (`cdq ; sub ; sar` halving, `jle`/`jg` loop tests), the key is read once before the rotated loop, the
//   compare is `cmp key,[mid] ; jb` (key < mid->first keeps the left half), and the right step is `len = len - half - 1` (`or reg,-1 ; sub ; add`).
//   Declaring `len` before `first` gives retail's registers (len in esi, first in edi); with `first` declared first VC7.1
//   swaps them for this 0x14-byte element (the 0x38-byte twins 0x00A31790/0x00A317E0 match either way round).
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00509a20/respell/00a31700 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
#define FABLE_RETAIL_PREALLOC_VECTOR_MAP_BOUND_SEARCH_PASS33
// Flags: /O2 /Oy /W3
// Leaf: ?UpperBound@?$CPreAllocVectorMap@KVC3DHelperPoint@@V?$CKeyPairCompareLess@KVC3DHelperPoint@@@@@@QBEPBU?$pair@KVC3DHelperPoint@@@std@@ABK@Z
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DHELPERPOINT_LAYOUT_PASS27
#include "engine/C3DHelperPoint.h"
#include "engine/C3DDummyObject.h"
#include "engine/CPreAllocVectorMap.h"

typedef CPreAllocVectorMap<unsigned long,C3DHelperPoint> Map;
template Map::const_iterator Map::UpperBound(const unsigned long& key) const;
