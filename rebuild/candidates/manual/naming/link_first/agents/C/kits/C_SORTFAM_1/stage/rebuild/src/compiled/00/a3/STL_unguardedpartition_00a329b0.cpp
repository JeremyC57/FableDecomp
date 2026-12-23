// std::__unguarded_partition(pair<unsigned long, C3DHelperPoint>* first, pair<unsigned long, C3DHelperPoint>* last, pair<unsigned long, C3DHelperPoint> pivot, CKeyPairCompareLess comp) -- quicksort partition step of the helper-point table around the pivot's key: advance from both ends, swap out-of-place pairs, return the split point
// Leaf: ??$__unguarded_partition@PAU?$pair@KVC3DHelperPoint@@@std@@U12@V?$CKeyPairCompareLess@KVC3DHelperPoint@@@@@std@@YIPAU?$pair@KVC3DHelperPoint@@@0@PAU10@0U10@V?$CKeyPairCompareLess@KVC3DHelperPoint@@@@@Z
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A329B0, 163 bytes, `ret 18h` (__fastcall: first in ecx, last in edx, the
//   20-byte pivot and the empty comparator on the stack). No callees.
// Identity: the __introsort_loop partition of the C3DMeshStats helper-point sort (20-byte family of 0x00A31280 /
//   0x00A32440 / 0x00A32C20); the catalog's "partition_swap_5uint" is descriptive.
// Element: pair<unsigned long, C3DHelperPoint> (Ego_r.pdb C3DHelperPoint = C3DVector Position + long BoneIndex; C3DVector
//   has a user copy constructor, the landed 0x00A32440 / 0x00A32C20 model), so every copy is memberwise dword moves.
// Shape: STLport `for (;;) { while (comp(*first, pivot)) ++first; --last; while (comp(pivot, *last)) --last;
//   if (!(first < last)) return first; iter_swap(first, last); ++first; }` -- the pivot key kept in ecx (unsigned
//   `jae`/`jb`), __iter_swap's `T tmp = *a` with its key in esi and its second homed in the pivot's own (dead) second
//   slots, the two assignments implicit five-dword copies.
// Form (link names): explicit instantiation of the shared STLport 4.6 header body on the element and comparator of the PDB; the comments above describe the local models it replaced.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DHELPERPOINT_LAYOUT_PASS27
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C3DHelperPoint.h"
#include "engine/CVectorMap.h"
typedef std::pair<unsigned long, C3DHelperPoint> TElem;
typedef CKeyPairCompareLess<unsigned long, C3DHelperPoint> TLess;
template TElem* __fastcall std::__unguarded_partition(TElem*, TElem*, TElem, TLess);
