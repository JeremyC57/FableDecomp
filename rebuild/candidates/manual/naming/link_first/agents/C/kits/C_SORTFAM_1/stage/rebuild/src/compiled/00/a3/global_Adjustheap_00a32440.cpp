// _global::_Adjust_heap(std::pair<unsigned long,C3DHelperPoint>*, long, long, std::pair<unsigned long,C3DHelperPoint>, CKeyPairCompareLess) -- Dinkumware heap sift-down for 20-byte (CRC key, helper point) pairs ordered by the unsigned key, then _Push_heap @ 0x00A31380
// Leaf: ??$__adjust_heap@PAU?$pair@KVC3DHelperPoint@@@std@@HU12@V?$CKeyPairCompareLess@KVC3DHelperPoint@@@@@std@@YIXPAU?$pair@KVC3DHelperPoint@@@0@HHU10@V?$CKeyPairCompareLess@KVC3DHelperPoint@@@@@Z
// Flags: /Gr
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00a32440, 187 bytes (+ int3 padding).
// Callee: 0x00A31380 _Push_heap (same instantiation).  first in ecx, hole in edx (link-time
// __fastcall); bottom, the 20-byte pair by value (built in its argument slot: `sub esp,14h ;
// mov eax,esp` then five dword stores) and the empty comparator follow (`ret 1Ch`).
// Element: Ego_r.pdb C3DHelperPoint (0x10 bytes) = C3DVector Position +0, long BoneIndex +0x0C,
// so pair<unsigned long, C3DHelperPoint> is 20 bytes (`lea esi,[eax+eax*4]` stride), as labelled.
// Shape: VC7.1 <algorithm> `_Adjust_heap`; implicit element assignment = five dword moves; the
// key test is an UNSIGNED `jae`.  The argument copy stores the five dwords straight off eax, so
// the pair, C3DHelperPoint and C3DVector all copy member by member (user copy constructors).
// Form (link names): explicit instantiation of the shared STLport 4.6 header body on the element and comparator of the PDB; the comments above describe the local models it replaced.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DHELPERPOINT_LAYOUT_PASS27
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_ADJUST_HEAP_BODY
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C3DHelperPoint.h"
#include "engine/CVectorMap.h"
typedef std::pair<unsigned long, C3DHelperPoint> TElem;
typedef CKeyPairCompareLess<unsigned long, C3DHelperPoint> TLess;
template void __fastcall std::__adjust_heap(TElem*, int, int, TElem, TLess);
