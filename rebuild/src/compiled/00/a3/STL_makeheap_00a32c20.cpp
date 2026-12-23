// std::__make_heap(pair<unsigned long, C3DHelperPoint>* first, pair<unsigned long, C3DHelperPoint>* last, CKeyPairCompareLess<unsigned long, C3DHelperPoint> comp, pair<unsigned long, C3DHelperPoint>*, int*) -- SGI make_heap of the keyed helper points: sift every parent down from (len-2)/2 to the root with __adjust_heap, each fed a by-value copy of the parent
// Leaf: ??$__make_heap@PAU?$pair@KVC3DHelperPoint@@@std@@V?$CKeyPairCompareLess@KVC3DHelperPoint@@@@U12@H@std@@YIXPAU?$pair@KVC3DHelperPoint@@@0@0V?$CKeyPairCompareLess@KVC3DHelperPoint@@@@0PAH@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A32C20, 113 bytes, `ret 0Ch` (__fastcall: first in ecx, last in edx, the
// empty comparator's slot, the value-type pointer and the Distance* on the stack -- the SGI/STLport algorithm TUs are /Gr).
// Callee: std::__adjust_heap(first, holeIndex, len, T value, comp) @ 0x00A32440 (manifest `_Adjust_heap<pair<unsigned
// long,C3DHelperPoint>*, ...>`; /Gr: first in ecx, holeIndex in edx, then len, the 20-byte value and the comparator slot).
// Types (Ego_r.pdb): C3DHelperPoint (16 bytes) = C3DVector Position +0, long BoneIndex +0xc; the pair is 20 bytes with the
// key at +0. The comparator is empty.
// Shape: `if (last - first < 2) return; len = last - first; parent = (len - 2) / 2; for (;;) { __adjust_heap(first,
// parent, len, T(*(first + parent)), comp); if (parent == 0) return; parent--; }` -- the count divides by 20 (reciprocal
// 0x66666667, `sar edx,3`); the pair's implicit copy is memberwise (C3DVector has a user copy constructor), built straight
// into the argument area (`sub esp,14h ; mov eax,esp`) from a strength-reduced `first + parent*20 + 0Ch` pointer.
// Form (link names): explicit instantiation of the shared STLport 4.6 header body on the element and comparator of the PDB; the comments above describe the local models it replaced.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DHELPERPOINT_LAYOUT_PASS27
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_MAKE_HEAP_BODY
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C3DHelperPoint.h"
#include "engine/CVectorMap.h"
typedef std::pair<unsigned long, C3DHelperPoint> TElem;
typedef CKeyPairCompareLess<unsigned long, C3DHelperPoint> TLess;
template void __fastcall std::__make_heap(TElem*, TElem*, TLess, TElem*, int*);
