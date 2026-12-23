// std::_Sort_heap(SDummyObjectPair* first, SDummyObjectPair* last, CKeyPairCompareLess pred) -- Dinkumware _Sort_heap over a (unsigned long, C3DDummyObject) vector: pop the root to the back until one element remains
// Leaf: ??$sort_heap@PAU?$pair@KVC3DDummyObject@@@std@@V?$CKeyPairCompareLess@KVC3DDummyObject@@@@@std@@YIXPAU?$pair@KVC3DDummyObject@@@0@0V?$CKeyPairCompareLess@KVC3DDummyObject@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A339A0, length 205 bytes (+ int3 padding), `ret 4`.
// Identity: catalog `_Sort_heap<pair<unsigned long,C3DDummyObject>*,...>`. Consistent with the bytes: stride 0x38
// (the 0x92492493 / add / sar 5 divide by 56) = a dword key + Ego_r.pdb C3DDummyObject (52 bytes: CMatrix3x4
// Transform, long BoneIndex), and the callee 0x00A32500 (manifest `_Adjust_heap<CDebugBox*,int,CDebugBox>`,
// propagated) sifts with an UNSIGNED compare (`jae`) of the key.
// Callees: _Adjust_heap @ 0x00A32500 (out of line, __fastcall: first in ecx, hole 0 in edx, `ret 40h`).
// Shape: /Gr Dinkumware TU, the 0x007590C0 shape with a 13-dword payload: `_Ty(*(_Last - 1))` is a frame
// temporary built by the pair's memberwise user copy constructor (key, then `rep movsd` x13 for the trivially
// copyable C3DDummyObject), `*_Dest = *_First` the trivial assignment (`rep movsd` x14), the value argument
// copied from the temporary the same split way; the loop calls _Pop_heap_0 directly.
// Form (link names): explicit instantiation of the shared STLport 4.6 header body on the element and comparator of the PDB; the comments above describe the local models it replaced.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_SORT_HEAP_BODY
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C3DDummyObject.h"
#include "engine/CVectorMap.h"
typedef std::pair<unsigned long, C3DDummyObject> TElem;
typedef CKeyPairCompareLess<unsigned long, C3DDummyObject> TLess;
template void __fastcall std::sort_heap(TElem*, TElem*, TLess);
