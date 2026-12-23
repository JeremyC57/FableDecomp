// std::_Sort_heap(SKeyedHelper* first, SKeyedHelper* last, CKeyPairCompareLess pred) -- Dinkumware _Sort_heap over 20-byte (CRC key, C3DHelperPoint) pairs: pop the root to the back until one element remains
// Leaf: ??$sort_heap@PAU?$pair@KVC3DHelperPoint@@@std@@V?$CKeyPairCompareLess@KVC3DHelperPoint@@@@@std@@YIXPAU?$pair@KVC3DHelperPoint@@@0@0V?$CKeyPairCompareLess@KVC3DHelperPoint@@@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A338C0, length 217 bytes (+ int3 padding), `ret 4`.
// Identity: catalog `_Sort_heap<pair<unsigned long,C3DHelperPoint>*,CKeyPairCompareLess<...>>`, consistent with the
// bytes: stride 0x14 (0x66666667 / sar 3), and the only callee is the landed `_Adjust_heap` @ 0x00A32440 of
// pair<unsigned long, C3DHelperPoint> (Ego_r.pdb C3DHelperPoint = C3DVector Position + long BoneIndex). Element
// model copied from that source.
// Callees: _Adjust_heap @ 0x00A32440 (out of line, __fastcall: first in ecx, hole 0 in edx, `ret 1Ch`).
// Shape: /Gr Dinkumware TU with _Pop_heap_0 / _Pop_heap inline and the loop calling _Pop_heap_0 directly. The
// `_Ty(*(_Last - 1))` temporary is enregistered (key in ecx, X and Y on the x87 stack, Z spilled to the frame,
// BoneIndex in edx) because the pair and C3DVector copy member by member (user copy constructors);
// `*_Dest = *_First` is the implicit assignment (five dword moves through ebp), and the value argument is
// stored field by field from the temporary (`fstp` for X/Y). _Pop_heap and _Pop_heap_0 are __forceinline: with
// plain `inline` VC7.1 keeps _Pop_heap out of line here (a local cdecl call, 133 v 217 bytes) -- its inliner
// declines it (the 0x0076AF10 sibling, whose pair has no implicit-copy member, inlines with plain `inline`).
// Form (link names): explicit instantiation of the shared STLport 4.6 header body on the element and comparator of the PDB; the comments above describe the local models it replaced.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DHELPERPOINT_LAYOUT_PASS27
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_SORT_HEAP_BODY
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C3DHelperPoint.h"
#include "engine/CVectorMap.h"
typedef std::pair<unsigned long, C3DHelperPoint> TElem;
typedef CKeyPairCompareLess<unsigned long, C3DHelperPoint> TLess;
template void __fastcall std::sort_heap(TElem*, TElem*, TLess);
