// _global::__pop_heap(SKeyedHelperPoint* first, SKeyedHelperPoint* last, SKeyedHelperPoint* result, SKeyedHelperPoint value, CKeyPairCompareLess comp, long*) -- SGI pop_heap core for a heap of (unsigned long, C3DHelperPoint) pairs: *result = *first, then sift `value` down from the root
// Leaf: ??$__pop_heap@PAU?$pair@KVC3DHelperPoint@@@std@@U12@V?$CKeyPairCompareLess@KVC3DHelperPoint@@@@H@std@@YIXPAU?$pair@KVC3DHelperPoint@@@0@00U10@V?$CKeyPairCompareLess@KVC3DHelperPoint@@@@PAH@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A32B50, length 112 bytes, `ret 20h` (result, the 20-byte value, the comparator
//   and the distance pointer on the stack; first/last in ecx/edx -- the SGI algorithm TUs are /Gr).
// Label correction: the row's `_Pop_heap<pair<unsigned long,CSoundPair>*,...>` is propagated; the callee 0x00A32440 carries
//   `_Adjust_heap<pair<unsigned long,C3DHelperPoint>*,int,...,CKeyPairCompareLess<unsigned long,C3DHelperPoint>>` and the
//   element is 20 bytes (`imul 66666667h ; sar edx,3`): pair<unsigned long, C3DHelperPoint> (Ego_r.pdb C3DHelperPoint:
//   C3DVector Position +0, long BoneIndex +0xc). Callers: 0x00A32D8E, 0x00A3334E, 0x00A3433D.
// Callee: __adjust_heap @ 0x00A32440.
// Shape: `*result = *first` is the pair's implicit (trivial) assignment, five dwords through edi (C3DVector has no user
//   operator=); the by-value copy is built in the argument area word by word through esi by STLport's explicit pair copy
//   constructor and the helper point's implicit memberwise copy (C3DVector has a memberwise user copy constructor).
// Form (link names): explicit instantiation of the shared STLport 4.6 header body on the element and comparator of the PDB; the comments above describe the local models it replaced.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DHELPERPOINT_LAYOUT_PASS27
#define FABLE_RETAIL_STLP_HEAP
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C3DHelperPoint.h"
#include "engine/CVectorMap.h"
typedef std::pair<unsigned long, C3DHelperPoint> TElem;
typedef CKeyPairCompareLess<unsigned long, C3DHelperPoint> TLess;
template void __fastcall std::__pop_heap(TElem*, TElem*, TElem*, TElem, TLess, int*);
